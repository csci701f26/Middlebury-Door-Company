#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_LIS3DH.h>
#include <Adafruit_Sensor.h>
#include "accelerometer.h"

#define LIS3DH_ADDR 0x18 // should be the correct address, will check when
//                          we get the accelerometer

static Adafruit_LIS3DH lis;

bool init_ACC()
{
    Wire.begin();
    if (!lis.begin(LIS3DH_ADDR))
    {
        return false;
    }
    lis.setRange(LIS3DH_RANGE_4_G);
    return true;
}

void read_ACC(float &x, float &y, float &z)
{
    sensors_event_t event;
    lis.getEvent(&event);
    x = event.acceleration.x;
    y = event.acceleration.y;
    z = event.acceleration.z;
}
