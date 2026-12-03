#include "mq8.h"
#include "ads1115.h"
#include "sensor_math.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void mq8_init(mq8_t *d)
{
    d->vc_v = CONFIG_H2V_MQ8_VC_MV / 1000.0f;
    d->rl_kohm = CONFIG_H2V_MQ8_RL_OHM / 1000.0f;
    d->div_ratio = (float)(CONFIG_H2V_ADC_DIV_TOP_OHM + CONFIG_H2V_ADC_DIV_BOTTOM_OHM) / (float)CONFIG_H2V_ADC_DIV_BOTTOM_OHM;
    d->r0_kohm = 20.0f;
    d->r0_ok = false;
    if (CONFIG_H2V_MQ8_R0_OHM > 0) {
        d->r0_kohm = CONFIG_H2V_MQ8_R0_OHM / 1000.0f;
        d->r0_ok = true;
    }
}

static mq8_reading_t read_once(const mq8_t *d)
{
    mq8_reading_t r = { 0 };
    float v_adc;
    if (!ads1115_read_volts(0, &v_adc)) return r;
    r.vout_v = v_adc * d->div_ratio;   // desfaz o divisor de tensão
    r.rs_kohm = mq8_rs_kohm(r.vout_v, d->vc_v, d->rl_kohm);
    if (r.rs_kohm < 0.0f) { r.rs_kohm = 0.0f; return r; }
    r.ratio = r.rs_kohm / d->r0_kohm;
    r.h2_ppm = mq8_ppm_placeholder(r.ratio);
    r.valid = true;
    return r;
}

mq8_reading_t mq8_read_avg(const mq8_t *d, int samples, int delay_ms)
{
    mq8_reading_t acc = { 0 };
    int n = 0;
    for (int i = 0; i < samples; i++) {
        mq8_reading_t r = read_once(d);
        if (r.valid) {
            acc.vout_v += r.vout_v; acc.rs_kohm += r.rs_kohm; acc.ratio += r.ratio; acc.h2_ppm += r.h2_ppm;
            n++;
        }
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
    if (n == 0) return (mq8_reading_t){ 0 };
    acc.vout_v /= n; acc.rs_kohm /= n; acc.ratio /= n; acc.h2_ppm /= n;
    acc.valid = true;
    return acc;
}

bool mq8_calibrate_r0(mq8_t *d, int samples, int delay_ms)
{
    mq8_reading_t r = mq8_read_avg(d, samples, delay_ms);
    if (!r.valid || r.rs_kohm < 1.0f || r.rs_kohm > 200.0f) return false;
    d->r0_kohm = r.rs_kohm;
    d->r0_ok = true;
    return true;
}
