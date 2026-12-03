#include "sensor_math.h"
#include <math.h>

bool bmp280_compensate(const bmp280_calib_t *c, int32_t adc_T, int32_t adc_P, double *t_c, double *p_pa)
{
    double v1 = (((double)adc_T) / 16384.0 - ((double)c->T1) / 1024.0) * ((double)c->T2);
    double v2 = ((((double)adc_T) / 131072.0 - ((double)c->T1) / 8192.0) *
                 (((double)adc_T) / 131072.0 - ((double)c->T1) / 8192.0)) * ((double)c->T3);
    double t_fine = (double)((int32_t)(v1 + v2));
    *t_c = (v1 + v2) / 5120.0;

    v1 = (t_fine / 2.0) - 64000.0;
    v2 = v1 * v1 * ((double)c->P6) / 32768.0;
    v2 = v2 + v1 * ((double)c->P5) * 2.0;
    v2 = (v2 / 4.0) + (((double)c->P4) * 65536.0);
    v1 = (((double)c->P3) * v1 * v1 / 524288.0 + ((double)c->P2) * v1) / 524288.0;
    v1 = (1.0 + v1 / 32768.0) * ((double)c->P1);
    if (v1 == 0.0) { *p_pa = 0.0; return false; }
    double p = 1048576.0 - (double)adc_P;
    p = (p - (v2 / 4096.0)) * 6250.0 / v1;
    v1 = ((double)c->P9) * p * p / 2147483648.0;
    v2 = p * ((double)c->P8) / 32768.0;
    p = p + (v1 + v2 + ((double)c->P7)) / 16.0;
    *p_pa = p;
    return true;
}

void aht_convert(const uint8_t raw[6], float *t_c, float *h_pct)
{
    uint32_t rh = ((uint32_t)raw[1] << 12) | ((uint32_t)raw[2] << 4) | (raw[3] >> 4);
    uint32_t rt = ((uint32_t)(raw[3] & 0x0F) << 16) | ((uint32_t)raw[4] << 8) | raw[5];
    *h_pct = (rh * 100.0f) / 1048576.0f;
    *t_c = ((rt * 200.0f) / 1048576.0f) - 50.0f;
}

float ads1115_raw_to_volts(int16_t raw) { return (float)raw * 0.000125f; }

float mq8_rs_kohm(float v_out_v, float vc_v, float rl_kohm)
{
    if (v_out_v < 0.02f || v_out_v > (vc_v - 0.02f)) return -1.0f;
    return ((vc_v - v_out_v) / v_out_v) * rl_kohm;
}

static float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }

float mq8_ppm_placeholder(float ratio)
{
    if (ratio <= 0.01f) return 0.0f;
    float ppm = powf(10.0f, -1.5f * log10f(ratio) + 2.0f);
    return clampf(ppm, 0.0f, 10000.0f);
}

float tinyml_baseline(float h2_ppm, float temp_c, float press_hpa, float hum_pct)
{
    float h2 = clampf(h2_ppm / 2000.0f, 0.0f, 1.0f);
    float t  = clampf((temp_c - 20.0f) / 20.0f, 0.0f, 1.0f);
    float h  = clampf(hum_pct / 100.0f, 0.0f, 1.0f);
    float p  = clampf((press_hpa - 900.0f) / 200.0f, 0.0f, 1.0f);
    return clampf(0.70f * h2 + 0.10f * t + 0.10f * h + 0.10f * p, 0.0f, 1.0f);
}

float altitude_from_hpa(float hpa)
{
    return 44330.0f * (1.0f - powf(hpa / 1013.25f, 0.1903f));
}
