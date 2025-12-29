// Definitions.h
// Header file for robot definitions and constants

#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <Servo.h>

// Motor Driver Pin Definitions
#define ENA 9  // Speed control for left motors
#define ENB 10 // Speed control for right motors
#define IN1 4  // Left motor forward
#define IN2 5  // Left motor backward
#define IN3 6  // Right motor forward
#define IN4 7  // Right motor backward
#define PUMP_PIN A5 // Water pump pin

// Sensor pin
#define SENSOR_PIN 2

// Speed Variable (0-255)
const int MOTOR_SPEED = 255;

// Angle constants for sectors
#define LEFT_START 0
#define LEFT_END 60
#define CENTER_START 61
#define CENTER_END 120
#define RIGHT_START 121
#define RIGHT_END 180

// Extinguish limits
const int MAX_EXTINGUISH = 5;

#endif