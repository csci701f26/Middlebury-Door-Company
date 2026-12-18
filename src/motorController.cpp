#include "motorController.h"
#include <FastAccelStepper.h>

static FastAccelStepperEngine engine;
static FastAccelStepper *stepper = nullptr;

bool init_motor()
{
    engine.init();
    stepper = engine.stepperConnectToPin(MOTOR_PIN_STEP);
    if (!stepper)
    {
        return false;
    }
    stepper->setDirectionPin(MOTOR_PIN_DIR, false); // if it spins the wrong way, false
    stepper->setEnablePin(MOTOR_PIN_EN);            // active LOW by default
    stepper->setAutoEnable(false);                  // we control enable ourselves
    stepper->setSpeedInHz(MOTOR_SPEED_SPS);
    stepper->setAcceleration(MOTOR_ACCEL_SPS2);
    stepper->setCurrentPosition(0);
    stepper->disableOutputs(); // start with the motor off
    return true;
}

void motorEnable(bool on)
{
    if (!stepper)
        return;
    if (on)
        stepper->enableOutputs();
    else
        stepper->disableOutputs();
}

void motorMoveTo(int32_t steps)
{
    if (!stepper)
        return;
    stepper->moveTo(steps);
}

void motorRunForward()
{
    if (!stepper)
        return;
    stepper->runForward();
}

void motorRunBackward()
{
    if (!stepper)
        return;
    stepper->runBackward();
}

void motorStop()
{
    if (!stepper)
        return;
    stepper->stopMove();
}

bool motorIsMoving()
{
    return stepper && stepper->isRunning();
}

int motorPosition()
{
    return stepper ? stepper->getCurrentPosition() : 0;
}

void setMotorSpeed(int32_t speed)
{
    if (!stepper)
        return;
    stepper->setSpeedInHz(speed);
}