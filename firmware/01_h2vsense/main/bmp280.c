#include "bmp280.h"
#include "i2c_bus.h"
#include "sensor_math.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define REG_ID     0xD0
#define REG_RESET  0xE0
#define REG_CTRL   0xF4
#define REG_CONFIG 0xF5
#define REG_DATA   0xF7
#define REG_CALIB  0x88
#define CHIP_ID    0x58   // BMP280 (BME280 = 0x60)

static uint8_t s_addr;
static bmp280_calib_t s_cal;

static esp_err_t rd(uint8_t reg, uint8_t *buf, size_t n) { return i2c_bus_write_read(s_addr, &reg, 1, buf, n); }
static esp_err_t wr(uint8_t reg, uint8_t val) { uint8_t b[2] = { reg, val }; return i2c_bus_write(s_addr, b, 2); }

bool bmp280_init(void)
{
    const uint8_t cand[2] = { 0x76, 0x77 };
    for (int i = 0; i < 2; i++) {
        s_addr = cand[i];
        uint8_t id = 0;
        if (rd(REG_ID, &id, 1) == ESP_OK && id == CHIP_ID) goto found;
    }
    return false;
found:;
    uint8_t c[24];
    if (rd(REG_CALIB, c, 24) != ESP_OK) return false;
    s_cal.T1 = (uint16_t)(c[1] << 8 | c[0]);  s_cal.T2 = (int16_t)(c[3] << 8 | c[2]);  s_cal.T3 = (int16_t)(c[5] << 8 | c[4]);
    s_cal.P1 = (uint16_t)(c[7] << 8 | c[6]);  s_cal.P2 = (int16_t)(c[9] << 8 | c[8]);  s_cal.P3 = (int16_t)(c[11] << 8 | c[10]);
    s_cal.P4 = (int16_t)(c[13] << 8 | c[12]); s_cal.P5 = (int16_t)(c[15] << 8 | c[14]); s_cal.P6 = (int16_t)(c[17] << 8 | c[16]);
    s_cal.P7 = (int16_t)(c[19] << 8 | c[18]); s_cal.P8 = (int16_t)(c[21] << 8 | c[20]); s_cal.P9 = (int16_t)(c[23] << 8 | c[22]);

    wr(REG_RESET, 0xB6);
    vTaskDelay(pdMS_TO_TICKS(10));
    // standby 250 ms (011), filtro 4x (010) -> 0x68. Temp 2x (010), pressão 16x (101), modo normal (11) -> 0x57.
    if (wr(REG_CONFIG, 0x68) != ESP_OK) return false;
    if (wr(REG_CTRL, 0x57) != ESP_OK) return false;
    vTaskDelay(pdMS_TO_TICKS(50));
    return true;
}

bool bmp280_read(float *temp_c, float *press_hpa)
{
    uint8_t d[6];
    if (rd(REG_DATA, d, 6) != ESP_OK) return false;
    int32_t adc_p = ((int32_t)d[0] << 12) | ((int32_t)d[1] << 4) | (d[2] >> 4);
    int32_t adc_t = ((int32_t)d[3] << 12) | ((int32_t)d[4] << 4) | (d[5] >> 4);
    double t, p;
    if (!bmp280_compensate(&s_cal, adc_t, adc_p, &t, &p)) return false;
    *temp_c = (float)t;
    *press_hpa = (float)(p / 100.0);
    return true;
}
