#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint16_t T1; int16_t T2, T3;
    uint16_t P1; int16_t P2, P3, P4, P5, P6, P7, P8, P9;
} bmp280_calib_t;

// Compensação do datasheet Bosch (ponto flutuante). Retorna false se inválido.
bool bmp280_compensate(const bmp280_calib_t *c, int32_t adc_T, int32_t adc_P, double *t_c, double *p_pa);
// AHT10/AHT20: 6 bytes brutos -> °C e %UR
void aht_convert(const uint8_t raw[6], float *t_c, float *h_pct);
// ADS1115 com ganho ±4,096 V (125 µV por bit)
float ads1115_raw_to_volts(int16_t raw);
// MQ-8: Rs em kΩ a partir da tensão na saída do módulo. Retorna -1 se saturado.
float mq8_rs_kohm(float v_out_v, float vc_v, float rl_kohm);
// PLACEHOLDER: curva genérica. Substituir pela curva calibrada com gás de referência.
float mq8_ppm_placeholder(float ratio_rs_r0);
// Baseline de risco (soma ponderada). NÃO é modelo treinado.
float tinyml_baseline(float h2_ppm, float temp_c, float press_hpa, float hum_pct);
float altitude_from_hpa(float hpa);
