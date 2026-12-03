
#include "engr2350_mspm0.h"
#include "encoder.h"

Timers_TimerConfig t6cfg; // Encoder Timer
Timers_CaptureConfig t6c1cfg; // Encoder Inputs

void resetEncoderCount(Encoder* encoder) {
    encoder->counts_track += 65536;

    if(encoder->counts_track >= 2e6){
        encoder->counts_track = 2e6;
        encoder->counts = 2e6;
    }
}

void initEncoderTimer() {
    t6cfg.mode = TIMER_MODE_PERIODIC_UP; // UP or DOWN
    t6cfg.clksrc = TIMER_CLOCK_BUSCLK;
    t6cfg.clkdivratio = TIMER_CLOCK_DIVIDE_1;
    t6cfg.clkprescale = 0;
    t6cfg.period = 65535;
    Timers_initTimer(TIMG6,&t6cfg); 

    t6c1cfg.ccrn = TIMER_CCR_CCR0 | TIMER_CCR_CCR1;
    t6c1cfg.edge = TIMER_CCR_EDGE_FALL; // fall or rise
    t6c1cfg.inputSel = TIMER_CCR_INPUT_CCPn;
    t6c1cfg.invertInput = false;

    Timers_initCapture(TIMG6,&t6c1cfg);
    Timers_enableInterrupt(TIMG6,TIMER_INTSRC_ZERO|TIMER_INTSRC_CCR0_UP|TIMER_INTSRC_CCR1_UP);

    NVIC_EnableIRQ(TIMG6_INT_IRQn);
    Timers_startTimer(TIMG6);

}

// Updates encoder position upon every ccr reset.
// Increment: Add to the total, if false, subtract
void updateEncoder(Encoder* encoder, uint16_t ccr_val, bool increment) {
    encoder->total_events++;

    // Rest of it can remain the same

    encoder->counts = encoder->counts_track + ccr_val;
    encoder->counts_track = -ccr_val;

    encoder->flag = 1;
    
    if (increment) encoder->counts_sum += encoder->counts;
    else encoder->counts_sum -= encoder->counts;

    encoder->events_sum++;

    if(encoder->events_sum == 6) {
        encoder->counts_avg = encoder->counts_sum/6;
        encoder->events_sum = 0;
        encoder->counts_sum = 0;
    }
}