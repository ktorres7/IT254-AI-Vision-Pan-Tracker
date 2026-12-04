AI Vision Pan Tracker
IT 254 – Fall 2026 | Individual Project Documentation

Project Overview

The AI Vision Pan Tracker is an automated camera tracking system that uses AI to detect and follow a person. The goal of the project is to keep a person centered within the camera's view without requiring manual camera adjustments.

The system uses a Raspberry Pi to capture and process images, YOLOv8-nano to detect people, and an Arduino to control a servo that rotates the camera horizontally (pan). There is no tilt axis. The system processes information locally without requiring an internet connection during operation.

Project Objectives
- Detect and automatically track a person.
- Integrate AI with physical hardware.
- Reduce latency between image capture and servo movement.
- Apply operating system concepts such as multithreading, memory management, and synchronization.
- Provide a user interface for automatic tracking and manual control.

Individual documentation
My individual contribution focused on reviewing and documenting the technical implementation of our group project. The original implementation was primarily completed by another team member. My analysis is based on the shared project code and documentation. The hardware testing was conducted as a group. 


Hardware Requirements

- Raspberry Pi 5 - Runs the main application and AI model
- USB Webcam - Captures images for person detection
- Arduino - Receives commands and controls the servo
- Servo Motor - Rotates the camera horizontally
- External 5–6V Power Supply - Powers the servo motor
- USB Cable - Connects the Raspberry Pi and Arduino for serial communication


Software Requirements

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

Project Files
- Pi App.py - Main application, AI processing, tracking logic, and GUI
- camera_sources.py - Camera detection and configuration
- 254ProjectServo.ino - Arduino firmware for servo control
- yolov8n.onnx - Pretrained AI model











