#ifndef COMPASS_H
#define COMPASS_H

#define COMPASS_RANGE 3599

#define PITCH_ANGLE_REGISTER 4
#define COMPASS_ADDR 0x60

#define ACCELEROMETER_Z_REGISTER 0x10 //Z-axis, 16 bit signed int value

void initCompassGPIO();

int8_t readCompassPitch();
int16_t readAccelerometer();



#endif