// Testes no computador (sem ESP-IDF). Vetores do datasheet Bosch BMP280.
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "../main/sensor_math.h"

int main(void)
{
    bmp280_calib_t c = { .T1 = 27504, .T2 = 26435, .T3 = -1000, .P1 = 36477, .P2 = -10685,
                         .P3 = 3024, .P4 = 2855, .P5 = 140, .P6 = -7, .P7 = 15500, .P8 = -14600, .P9 = 6000 };
    double t, p;
    assert(bmp280_compensate(&c, 519888, 415148, &t, &p));
    printf("BMP280: T=%.2f C, P=%.2f Pa\n", t, p);
    assert(fabs(t - 25.08) < 0.01);
    assert(fabs(p - 100653.27) < 1.0);

    // AHT: umidade 50% e temperatura 25 C
    uint32_t rh = (uint32_t)(0.50 * 1048576.0);
    uint32_t rt = (uint32_t)((25.0 + 50.0) / 200.0 * 1048576.0);
    uint8_t raw[6] = { 0x1C, (uint8_t)(rh >> 12), (uint8_t)(rh >> 4), (uint8_t)(((rh & 0x0F) << 4) | ((rt >> 16) & 0x0F)),
                       (uint8_t)(rt >> 8), (uint8_t)rt };
    float tc, hp;
    aht_convert(raw, &tc, &hp);
    printf("AHT: T=%.2f C, UR=%.2f %%\n", tc, hp);
    assert(fabsf(tc - 25.0f) < 0.05f && fabsf(hp - 50.0f) < 0.05f);

    assert(fabsf(ads1115_raw_to_volts(32767) - 4.0959f) < 0.001f);
    assert(fabsf(ads1115_raw_to_volts(16000) - 2.0f) < 0.001f);

    float rs = mq8_rs_kohm(2.5f, 5.0f, 5.0f);
    printf("MQ-8: Rs=%.2f kohm (esperado 5.00)\n", rs);
    assert(fabsf(rs - 5.0f) < 0.001f);
    assert(mq8_rs_kohm(0.0f, 5.0f, 5.0f) < 0.0f);
    assert(mq8_rs_kohm(5.0f, 5.0f, 5.0f) < 0.0f);

    assert(mq8_ppm_placeholder(1.0f) > 99.0f && mq8_ppm_placeholder(1.0f) < 101.0f);
    assert(tinyml_baseline(2000, 40, 1100, 100) > 0.99f);
    assert(tinyml_baseline(0, 20, 900, 0) < 0.001f);
    printf("altitude(1013.25)=%.1f m\n", altitude_from_hpa(1013.25f));
    assert(fabsf(altitude_from_hpa(1013.25f)) < 0.5f);

    printf("TODOS OS TESTES PASSARAM\n");
    return 0;
}
