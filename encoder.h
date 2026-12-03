#ifndef ENCODER_H
#define ENCODER_H


typedef struct {
    int32_t total_events; // must be int32_t to track negative events
    int32_t counts_track;
    int32_t counts;
    uint8_t flag;
    uint32_t counts_sum; // Use to sum for averaging
    uint8_t events_sum; // Used to track averaging
    uint32_t counts_avg; // enc_counts average over 6 iterations

} Encoder;

void initEncoderTimer();
void resetEncoderCount(Encoder* encoder);
void updateEncoder(Encoder* encoder, uint16_t ccr_val);

#endif
