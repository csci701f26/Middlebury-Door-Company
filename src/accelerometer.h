#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

// Starts the sensor
bool init_ACC();

// Reads the current acceleration in m/s^2
void read_ACC(float &x, float &y, float &z);

#endif