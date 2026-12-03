#pragma once
#include <stdint.h>

typedef struct {
    uint32_t seq;
    uint32_t ts_ms;
    float temp_c, hum_pct;
    float press_hpa, alt_m;
    float h2_ppm, mq8_ratio;
    uint8_t h2_calibrated;   // 0 = ppm é estimativa de curva genérica
    float ml_score;
    uint8_t ml_alert;
    uint8_t alarm;
    uint8_t silenced;        // alarme silenciado pelo botao
    uint8_t btn;
    uint8_t ok_mask;         // bit0 AHT, bit1 BMP280, bit2 MQ-8
} telemetry_t;

typedef enum { EVT_BTN_ALARM = 1, EVT_BTN_MANUAL = 2 } event_type_t;
typedef struct { uint32_t ts_ms; event_type_t type; } event_t;
