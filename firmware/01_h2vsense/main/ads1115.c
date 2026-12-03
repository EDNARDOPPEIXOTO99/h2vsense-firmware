#include "ads1115.h"
#include "i2c_bus.h"
#include "sensor_math.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define ADS_ADDR 0x48   // pino ADDR em GND
#define REG_CONV 0x00
#define REG_CFG  0x01

bool ads1115_present(void) { return i2c_bus_probe(ADS_ADDR); }

bool ads1115_read_volts(int channel, float *volts)
{
    if (channel < 0 || channel > 3) return false;
    // OS=1 | MUX=100+canal | PGA=001 (±4,096 V) | MODE=1 (single-shot) | DR=100 (128 SPS) | comparador desligado (11)
    uint16_t cfg = 0x8000 | ((uint16_t)(4 + channel) << 12) | (1u << 9) | (1u << 8) | (4u << 5) | 0x0003;
    uint8_t w[3] = { REG_CFG, (uint8_t)(cfg >> 8), (uint8_t)(cfg & 0xFF) };
    if (i2c_bus_write(ADS_ADDR, w, 3) != ESP_OK) return false;

    // conversão em ~8 ms a 128 SPS; aguarda o bit OS ir para 1
    bool done = false;
    for (int i = 0; i < 10 && !done; i++) {
        vTaskDelay(pdMS_TO_TICKS(3));
        uint8_t reg = REG_CFG, r[2];
        if (i2c_bus_write_read(ADS_ADDR, &reg, 1, r, 2) != ESP_OK) return false;
        done = (r[0] & 0x80) != 0;
    }
    if (!done) return false;

    uint8_t reg = REG_CONV, r[2];
    if (i2c_bus_write_read(ADS_ADDR, &reg, 1, r, 2) != ESP_OK) return false;
    int16_t raw = (int16_t)((r[0] << 8) | r[1]);
    *volts = ads1115_raw_to_volts(raw);
    return true;
}
