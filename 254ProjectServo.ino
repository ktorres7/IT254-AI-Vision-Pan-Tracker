#include <Servo.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

Servo panServo;

// Pulse width in microseconds (1500us = 90 deg center)
float panMicros = 1500.0;
const float PAN_MIN_US = 500.0;
const float PAN_MAX_US = 2500.0;

// Servo::attach() is given these limits explicitly. The library's own defaults
// are 544-2400us (MIN_PULSE_WIDTH/MAX_PULSE_WIDTH), and writeMicroseconds()
// clamps to them, so without passing the range here the ends of PAN_MIN_US and
// PAN_MAX_US would be silently trimmed. The full 2000us span over 180 degrees
// is also what makes the jog conversion below come out at 11.1us per degree.
const int ATTACH_MIN_US = 500;
const int ATTACH_MAX_US = 2500;

const float SMOOTHING = 0.35; // Lower lag
float filteredErrorX = 0.0;

// Set by setServoPosition() when the commanded position had to be clamped:
// -1 at the minimum, +1 at the maximum, 0 in range. Reported back on request
// so the host can tell "the firmware is refusing to go further" apart from
// "the servo is at its own mechanical stop".
int8_t atLimit = 0;

// Command framing: "<PAYLOAD>" followed by '\n', sent by Pi App.py at up to
// 50 Hz while auto-tracking. err_x arrives in the pixels of a 640-wide
// reference frame (REFERENCE_WIDTH in Pi App.py), so the Kp and deadzone
// values mean the same thing no matter what resolution the camera runs.
const uint8_t CMD_MAX = 48;
char cmdBuf[CMD_MAX];
uint8_t cmdLen = 0;
bool inCommand = false;

void setServoPosition() {
  if (panMicros <= PAN_MIN_US) {
    panMicros = PAN_MIN_US;
    atLimit = -1;
  } else if (panMicros >= PAN_MAX_US) {
    panMicros = PAN_MAX_US;
    atLimit = 1;
  } else {
    atLimit = 0;
  }
  panServo.writeMicroseconds((int)round(panMicros));
}

// <PING> - reply with the current pulse width and clamp state.
//
// Only ever sent in reply to a request. Unsolicited output would be a hazard:
// the 64-byte TX buffer blocks Serial.write() once full, so a host that was
// not reading would stall this loop.
void reportPosition() {
  Serial.print("<P:");
  Serial.print((int)round(panMicros));
  Serial.print(',');
  Serial.print(atLimit);
  Serial.println('>');
}

// <HOME> - recentre and clear the error filter
void handleHome() {
  panMicros = 1500.0;
  filteredErrorX = 0.0;
  setServoPosition();
}

// <J:degrees> - manual jog, signed
void handleJog(const char *args) {
  panMicros += atof(args) * 11.1; // ~11.1 us per deg
  setServoPosition();
}

// <T:err_x,Kp,deadzone,max_step> - tracking update
void handleTracking(const char *args) {
  const char *c1 = strchr(args, ',');
  if (c1 == NULL) return;
  const char *c2 = strchr(c1 + 1, ',');
  if (c2 == NULL) return;
  const char *c3 = strchr(c2 + 1, ',');
  if (c3 == NULL) return;

  // atof/atoi stop at the following comma, so each field parses in place.
  float rawErrorX = atof(args);
  float liveKp = atof(c1 + 1);
  int liveDeadzone = atoi(c2 + 1);
  float liveMaxStep = atof(c3 + 1);

  filteredErrorX = (SMOOTHING * rawErrorX) + ((1.0 - SMOOTHING) * filteredErrorX);

  if (fabs(filteredErrorX) > (float)liveDeadzone) {
    float panStep = constrain(filteredErrorX * liveKp, -liveMaxStep, liveMaxStep);
    panMicros -= panStep; // Change -= to += if servo direction is reversed
    setServoPosition();
  }
}

void dispatch(const char *payload) {
  if (strcmp(payload, "HOME") == 0) {
    handleHome();
  } else if (strcmp(payload, "PING") == 0) {
    reportPosition();
  } else if (strncmp(payload, "J:", 2) == 0) {
    handleJog(payload + 2);
  } else if (strncmp(payload, "T:", 2) == 0) {
    handleTracking(payload + 2);
  }
}

void setup() {
  Serial.begin(115200);
  panServo.attach(9, ATTACH_MIN_US, ATTACH_MAX_US);
  setServoPosition();
}

void loop() {
  // Drain everything buffered, one character at a time.
  //
  // readStringUntil() was blocking: entered with only part of a command in the
  // buffer it waits out its 1000 ms timeout, which at 50 commands/sec is long
  // enough to overflow the 64-byte RX buffer and truncate the commands queued
  // behind it. Parsing into a fixed buffer also keeps String off the heap in a
  // loop that never stops running, and consuming every pending command per
  // iteration stops a backlog of stale pan errors building up.
  while (Serial.available() > 0) {
    char c = (char)Serial.read();

    if (c == '<') {      // start of frame - abandon any partial command
      inCommand = true;
      cmdLen = 0;
      continue;
    }

    if (!inCommand) {    // ignore '\n' and any noise between commands
      continue;
    }

    if (c == '>') {      // end of frame - act on it
      cmdBuf[cmdLen] = '\0';
      dispatch(cmdBuf);
      inCommand = false;
      cmdLen = 0;
      continue;
    }

    if (cmdLen < CMD_MAX - 1) {
      cmdBuf[cmdLen++] = c;
    } else {             // overlong payload - drop it, resync on the next '<'
      inCommand = false;
      cmdLen = 0;
    }
  }
}
