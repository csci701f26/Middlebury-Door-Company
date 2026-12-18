// using this library: https://github.com/gin66/FastAccelStepper

#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>

#define MOTOR_PIN_STEP 32
#define MOTOR_PIN_DIR 14
#define MOTOR_PIN_EN 33

#define MOTOR_SPEED_SPS 50
#define MOTOR_ACCEL_SPS2 50

bool init_motor();

void motorEnable(bool on);

void motorMoveTo(int32_t steps);

// spin continuously (position keeps counting up) until motorStop() is called
void motorRunForward();

void motorRunBackward();

// slow down and stop wherever it is
void motorStop();

bool motorIsMoving();
int32_t motorPosition();
void setMotorSpeed(int32_t speed);

#endif