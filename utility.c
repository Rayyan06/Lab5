#include "constants.h"
#include "utility.h"

#include "compass.h"


void constrain(float *value, float min, float max) {
    if (*value > max) {
        *value = max;
    } else if (*value < min) {
        *value = min;
    }
}

float calculateDesiredSpeedFromCompassPitchDC(int8_t compass_pitch) {
    float v_d = 10;

    return v_d;
}
// ================ HELPER FUNCTIONS =================== //
float calculateDesiredSpeedDC(uint16_t adc_val) {
    // Convert ADC input to desired speed (duty cycle)
    float v_d = vd_gradient * adc_val + vd_intercept;

    return v_d;
}


float calculateDesiredTurningSpeedDC(uint16_t adc_val) {

    // At pot value 4095 (max), it should be delta_v_max, 
    // at pot adc value 2047 , it should be 0
    // slope is delta_v_max / POT_RANGE (2047)
    // delta_v - 0 = slope * (N_adc - POT_RANGE)
    // delta_v = (delta_v_max )
    float delta_v = (delta_v_max * adc_val / POT_RANGE) - delta_v_max;    

    // Constraints (POT RANGE IS SMALL)
    if (fabs(delta_v) < ((turning_min / 90.0) * delta_v_max)) {
      delta_v = 0;  
    } 
    return delta_v;
}


float calculateMeasuredSpeedDC(uint32_t enc_counts) {
    // f_BUSCLK is 32MHz, therefore 32000 clock ticks per ms
    if (enc_counts == 0) { // Safety: Avoid zero division
        return 0;
    }

    float speed_dc = 2000000.0f / enc_counts;
    return speed_dc;

}


float convertDutyCycleToCompareValue(float duty_cycle) {
    return (duty_cycle * (MOTOR_PERIOD)) / 100.0f;
}
