#pragma once
#include <stdbool.h>

typedef struct {
    float vc_v, rl_kohm, div_ratio, r0_kohm;
    bool r0_ok;
} mq8_t;

typedef struct {
    bool valid;
    float vout_v, rs_kohm, ratio, h2_ppm;
} mq8_reading_t;

void mq8_init(mq8_t *d);
mq8_reading_t mq8_read_avg(const mq8_t *d, int samples, int delay_ms);
// Define R0 como a média de Rs em ar limpo. Só use após o pré-aquecimento (~24 h) e em ar limpo.
bool mq8_calibrate_r0(mq8_t *d, int samples, int delay_ms);
