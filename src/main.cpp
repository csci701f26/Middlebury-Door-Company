#include <Arduino.h>
#include "accelerometer.h"
#include "motorController.h"

#define ACCEL_X_THRESHOLD 2.0f
#define LED_PIN 13

static bool spinning = false;

void setup()
{
  Serial.begin(115200);
  // pinMode(LED_PIN, OUTPUT);
  if (!init_ACC())
  {
    Serial.println("LIS3DH not found, check wiring");
    delay(10);
  }

  if (!init_motor())
  {
    Serial.println("Motor setup failed");
    delay(10);
  }

  motorEnable(true);
}

void loop()
{

  /*
      check for commands about state:
      idle -> nothing
      unlocking -> run motor for x time, move to open
      open -> wait for time, also check acc?
      locking -> run motor for x time, move to idle
  */

  // test accelerometer
  float x, y, z;
  read_ACC(x, y, z);
  Serial.printf("x=%.2f y=%.2f z=%.2f\n", x, y, z);

  // run motor for 5 seconds
  Serial.print("running motor");
  motorRunForward();
  delay(5000);

  // move motor home, wait, move it elsewhere
  motorMoveTo(0);
  delay(1000);
  motorMoveTo(1000);
  delay(1000);

  read_ACC(x, y, z);
  while (x < 2.0f)
  {
    read_ACC(x, y, z);
    Serial.printf("x=%.2f y=%.2f z=%.2f\n", x, y, z);
    delay(100);
  }
  motorRunForward();
}