# AI Vision Pan Tracker
IT 254 – Fall 2026 | Individual Project Documentation

## Project Overview

The AI Vision Pan Tracker is an automated camera tracking system that uses AI to detect and follow a person. The goal of the project is to keep a person centered within the camera's view without requiring manual camera adjustments.

The system uses a Raspberry Pi to capture and process images, YOLOv8-nano to detect people, and an Arduino to control a servo that rotates the camera horizontally (pan). There is no tilt axis. The system processes information locally without requiring an internet connection during operation.

## Project Objectives
- Detect and automatically track a person.
- Integrate AI with physical hardware.
- Reduce latency between image capture and servo movement.
- Apply operating system concepts such as multithreading, memory management, and synchronization.
- Provide a user interface for automatic tracking and manual control.

## Individual documentation
My individual contribution focused on reviewing and documenting the technical implementation of our group project. The original implementation was primarily completed by another team member. My analysis is based on the shared project code and documentation. The hardware testing was conducted as a group. 


## Hardware Requirements

- Raspberry Pi 5 - Runs the main application and AI model
- USB Webcam - Captures images for person detection
- Arduino - Receives commands and controls the servo
- Servo Motor - Rotates the camera horizontally
- External 5–6V Power Supply - Powers the servo motor
- USB Cable - Connects the Raspberry Pi and Arduino for serial communication


## Software Requirements

- Raspberry Pi OS - Operating system
- Python - Main application programming language
- C++ - Arduino programming language
- Arduino IDE - Uploads firmware to the Arduino
- YOLOv8-nano - AI model used for person detection
- ONNX Runtime - Runs the AI model locally
- OpenCV - Captures and processes images
- NumPy - Stores and manipulates image data in memory
- PyQt6 - Creates the graphical user interface (GUI)
- PySerial - Handles serial communication
- Threading - Allows tasks to run concurrently

## Project Files
- Pi App.py - Main application, AI processing, tracking logic, and GUI
- camera_sources.py - Camera detection and configuration
- 254ProjectServo.ino - Arduino firmware for servo control
- yolov8n.onnx - Pretrained AI model

## System Architecture
Webcam -> Raspberry Pi -> AI Person Detection -> Pan Error Calculation -> Arduino -> Servo Motor

The webcam captures images, and the Raspberry Pi processes them using YOLOv8-nano. The application calculates the person's position relative to the center of the frame and sends commands to the Arduino. The servo adjusts the camera position. This process repeats continuously using closed-loop feedback.

## Operating System Concepts
| Concept | Application |
|---|---|
| Memory Management | Images are temporarily stored in RAM as NumPy arrays. |
| Multithreading | Camera capture and AI processing run on separate threads. |
| Synchronization | Locks and mutexes protect shared resources. |
| Buffer Management | Older images are replaced with the latest image. |
| CPU Management | Inference threads are limited to reduce competition for CPU resources. |
| Latency | Processing the newest image reduces tracking delays. |
| I/O Communication | USB serial communication transfers commands to the Arduino. |

## Deployment Instructions

### Hardware Setup
1. Connect the USB webcam to the Raspberry Pi.
2. Connect the Arduino to the Raspberry Pi using USB.
3. Connect the servo signal wire to Arduino pin D9.
4. Connect the servo to a compatible external 5–6V power supply with a common ground to the Arduino.
5. Open 254ProjectServo.ino in Arduino IDE and upload it to the Arduino.

### Software Setup

### Application Operation

1. Scan for and select the camera.
2. Refresh the serial ports and select the Arduino.
3. Connect Serial.
4. Start Camera Feed.
5. Enable Auto-Tracking.

The user can adjust gain, maximum speed, and deadzone through the GUI.

## Performance Results

The following results were obtained from the shared project documentation.

| Measurement | Result |
|---|---|
| Requested Camera Resolution | 640 x 480 |
| AI Input Resolution | 320 x 320 |
| Requested Camera FPS | 30 FPS |
| Simulated Camera Performance | 29.5 FPS |
| Simulated Inference Performance | 10.5 FPS |
| Desktop Inference Latency (3 threads) | 12.1 ms |
| Desktop Inference Latency (4 threads) | 11.2 ms |
| Stale Frames Discarded During Simulation | 161 over 9 seconds |
| Serial Baud Rate | 115200 |

The documented performance tests were conducted on Windows, including simulated Raspberry Pi processing speeds. These results are not direct Raspberry Pi performance measurements.

### Latency Optimization

Latency was reduced by separating camera capture from AI processing, keeping only the newest image, reducing the AI input resolution, and using a lightweight AI model.

## Troubleshooting

| Problem | Possible Solution |
|---|---|
| Camera not detected | Check the USB connection and scan again. |
| Arduino not detected | Check the USB connection and refresh serial ports. |
| AI model error | Verify that the ONNX model is in the correct directory. |
| Slow tracking | Check inference FPS and adjust gain and maximum speed. |
| Excessive servo movement | Reduce gain or increase the deadzone. |

## Security and Safety

- Images are processed locally and are not permanently stored during normal operation.
- Automatic tracking can be disabled by the user.
- Manual servo control is available.
- Servo movement is limited by firmware settings.

## Limitations and Future Improvements

- Tracking is limited to horizontal movement.
- Performance depends on lighting and available computing resources.
- The system detects people but does not identify specific individuals.
- Future improvements could include vertical tracking and faster AI processing.

## Conclusion

This project demonstrates how artificial intelligence, operating system concepts, and hardware communication can work together to automate camera tracking. Reviewing the project helped me better understand multithreading, memory management, synchronization, and latency optimization.

## Credits and References

- IT 254 SecurityTeam group project.
- Shared project documentation and README.
- Pi App.py and camera_sources.py.
- Arduino servo firmware.
- YOLOv8, OpenCV, ONNX Runtime, and PyQt6 documentation.

The deployment instructions and performance results are based on shared group documentation. Additional independent hardware testing was not performed.










