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
    while (true)
      delay(10);
  }

  if (!init_motor())
  {
    Serial.println("Motor setup failed");
    while (true)
      delay(10);
  }

  // set up/init motor pins

  // set state to IDLE

  // network stuff.
}

void loop()
{
  // Serial.println("Toggling LED...");
  // digitalWrite(LED_PIN, HIGH);
  // delay(5000);
  // digitalWrite(LED_PIN, LOW);
  // delay(5000);
  // float x, y, z;
  // read_ACC(x, y, z);
  // Serial.printf("x=%.2f y=%.2f z=%.2f\n", x, y, z);
  // delay(100);

  // check for commands about state:
  //   idle -> nothing
  //   unlocking -> run motor for x time, move to open
  //   open -> wait for time, also check acc?
  //   locking -> run motor for x time, move to idle

  float x, y, z;
  read_ACC(x, y, z);

  motorEnable(true);
}