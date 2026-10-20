// using this library: https://github.com/gin66/FastAccelStepper

#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>

#define MOTOR_PIN_STEP 14
#define MOTOR_PIN_DIR 32
#define MOTOR_PIN_EN 33

#define MOTOR_SPEED_SPS 400 // steps per second, can go up when i have full power not 5v
#define MOTOR_ACCEL_SPS2 800

bool init_motor();

void motorEnable(bool on);

void motorMoveTo(int32_t steps);

// spin continuously (position keeps counting up) until motorStop() is called
void motorRunForward();

// slow down and stop wherever it is
void motorStop();

bool motorIsMoving();
int32_t motorPosition();

#endif