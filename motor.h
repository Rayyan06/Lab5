#ifndef MOTOR_H
#define MOTOR_H

#include "encoder.h" // for encoder


typedef struct {
    // No need for GPIOA/GPIOB
    // All motors are GPIOB
    int ena_pin;
    int dir_pin; 
    float ccr_val;
    const uint8_t timer_ccr;

    float des_speed;
    float k_I; // for shutting off
    float error_sum;

    Encoder* encoder;
} Motor;

void constrainMotorSpeed(float* compare_value);
void updateMotorSpeed(Motor* motor);

void initMotorGPIO(Motor* motor);
void initMotorTimer();
void setMotorDirection(Motor* motor, bool is_forward);
void commandMotorWithControl(Motor* motor);

#endif
