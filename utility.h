#ifndef UTILITY_H
#define UTILITY_H


#include "constants.h"

#define vd_gradient MAX_DESIRED_SPEED_PERCENT / POT_RANGE
#define vd_intercept -MAX_DESIRED_SPEED_PERCENT

void constrain(float *value, float min, float max);

// ================ HELPER FUNCTIONS =================== //
float calculateDesiredSpeedDC(uint16_t adc_val);

float calculateDesiredTurningSpeedDC(uint16_t adc_val);


float calculateMeasuredSpeedDC(uint32_t enc_counts);

float convertDutyCycleToCompareValue(float duty_cycle);

#endif
