#include "aht10.h"
#include "i2c_bus.h"
#include "sensor_math.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define AHT_ADDR 0x38
#ifdef CONFIG_H2V_SENSOR_AHT20
#define AHT_INIT_CMD 0xBE
#else
#define AHT_INIT_CMD 0xE1
#endif

bool aht_init(void)
{
    uint8_t rst = 0xBA;
    if (i2c_bus_write(AHT_ADDR, &rst, 1) != ESP_OK) return false;
    vTaskDelay(pdMS_TO_TICKS(25));
    uint8_t cmd[3] = { AHT_INIT_CMD, 0x08, 0x00 };
    bool ok = i2c_bus_write(AHT_ADDR, cmd, 3) == ESP_OK;
    vTaskDelay(pdMS_TO_TICKS(15));
    return ok;
}

bool aht_read(float *temp_c, float *hum_pct)
{
    uint8_t cmd[3] = { 0xAC, 0x33, 0x00 };
    if (i2c_bus_write(AHT_ADDR, cmd, 3) != ESP_OK) return false;
    vTaskDelay(pdMS_TO_TICKS(85));
    uint8_t raw[6];
    if (i2c_bus_read(AHT_ADDR, raw, 6) != ESP_OK) return false;
    if (raw[0] & 0x80) return false;  // ainda ocupado
    aht_convert(raw, temp_c, hum_pct);
    return true;
}
