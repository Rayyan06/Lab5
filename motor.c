#include "engr2350_mspm0.h"
#include "motor.h"

#include "constants.h" // for v_d
#include "utility.h" // for calculateMeasuredSpeedDC

Timers_TimerConfig t8cfg; // PWM Timer
Timers_CompareConfig t8c1cfg; // PWM Outputs

// Updates motor speed to speed stored in register.
// Note: Currently hardcodes TIMG8
void updateMotorSpeed(Motor* motor) {
    printf("Motor CCR value: %.2f\r\n", motor->ccr_val);
    Timers_setCCRValue(TIMG8, motor->timer_ccr, motor->ccr_val);
}

// Calculates the CCR value to apply to the motor based on 
// the desired speed of the motor,the PID control variables, 
//
void commandMotorWithControl(Motor* motor) {
    bool is_forward = motor->des_speed > 0;
    setMotorDirection(motor, is_forward);

    printf("Desired motor speed %.2f\r\n", motor->des_speed);

    if (!is_forward) {
        motor->des_speed *= -1.0;
    }

    bool is_below_minimum = motor->des_speed < vd_min;

    if (is_below_minimum) {
        printf("Below min\r\n");
        motor->ccr_val = 0;
        // That's it, we're done here
    } else {
        float measured_speed = calculateMeasuredSpeedDC(motor->encoder->counts);

        // Limit maximum speed
        if (motor->des_speed > vd_max) {
            motor->des_speed = vd_max;
        }

        // Shutoff k_I in certain range
        if (motor->des_speed < shutoff_ki) {
            motor->k_I = 0;
            motor->error_sum = 0;
        } else {
            motor->k_I = k_I_value; // restore k_I
            float error = motor->des_speed - measured_speed;
            motor->error_sum += error;
        }   

        float commanded_speed = motor->des_speed + motor->k_I * motor->error_sum;

        printf("Commanded speed: %.2f\r\n", commanded_speed);

        motor->ccr_val = convertDutyCycleToCompareValue(commanded_speed);
        constrainMotorSpeed(motor);
    }

    updateMotorSpeed(motor);
}

void constrainMotorSpeed(Motor* motor) {
    constrain(&motor->ccr_val, MIN_COMPARE_VALUE, MAX_COMPARE_VALUE);
}

void setMotorDirection(Motor* motor, bool forward) {
    if (forward) {
        GPIO_clearPins(GPIOB, motor->dir_pin);
    } else {
        GPIO_setPins(GPIOB, motor->dir_pin);
    }
}

void initMotorGPIO(Motor* motor) {
    printf("Initializing motor\r\n");
    GPIO_initDigitalOutput(GPIOB, motor->dir_pin | motor->ena_pin);
    GPIO_setPins(GPIOB, motor->ena_pin); // Enable
    GPIO_clearPins(GPIOB, motor->dir_pin); // Start forward
}

void initMotorTimer() {
    t8cfg.mode = TIMER_MODE_PERIODIC_UP; // UP or DOWN
    t8cfg.clksrc = TIMER_CLOCK_BUSCLK;
    t8cfg.clkdivratio = TIMER_CLOCK_DIVIDE_1;
    t8cfg.clkprescale = 0;
    t8cfg.period = MOTOR_PERIOD; //  -1 here is to be 100% correct, can omit and will work just fine
    Timers_initTimer(TIMG8,&t8cfg); 

    t8c1cfg.ccrn = TIMER_CCR_CCR0 | TIMER_CCR_CCR1;
    t8c1cfg.action = TIMER_CCR_ACTION_ZERO_SET | TIMER_CCR_ACTION_UPCOMPARE_CLEAR; // lots of options here. If in DOWN mode, should be _DOWNCOMPARE_
    t8c1cfg.value = 0; // Start at 0% compare value
    t8c1cfg.invertOutput = false;
    Timers_initCompare(TIMG8,&t8c1cfg);

    Timers_startTimer(TIMG8);
}
