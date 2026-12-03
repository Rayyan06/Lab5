#ifndef CONSTANTS_H
#define CONSTANTS_H
#define f_BUSCLK 32000000 // 32MHz

#define PI 3.14159265f  
#define DISTANCE_FROM_WHEEL_TO_RSLK_CENTER 74.5f // mm 
#define WHEEL_RADIUS 35.0f // mm
#define WHEEL_DIAMETER 2.0*WHEEL_RADIUS
#define WHEEL_CIRCUMFERENCE 2.0 * PI * WHEEL_RADIUS
#define DISTANCE_PER_ENCODER_EVENT WHEEL_CIRCUMFERENCE / 360.0f
#define POT_RANGE 2048.0f

#define MAX_DESIRED_SPEED_PERCENT 100.0

#define MOTOR_PERIOD 999

#define MIN_COMPARE_VALUE 99
#define MAX_COMPARE_VALUE 899

// Kinematics variables
#define k_I_value 0.5

#define vd_min 10.0 
#define shutoff_ki 12.0
#define vd_max 50.0 // maximum vd for input
#define turning_min 15.0 // degrees

#define minimum_turn_radius 200.0 // mm
#define delta_v_max (vd_max * DISTANCE_FROM_WHEEL_TO_RSLK_CENTER) / minimum_turn_radius
// Duty cycle limits for motors


#endif
