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
    // Reset por software. Alguns módulos vendidos como AHT10 são AHT20/AHT21 e não
    // respondem a todos os comandos, por isso o resultado do reset é ignorado.
    uint8_t rst = 0xBA;
    (void)i2c_bus_write(AHT_ADDR, &rst, 1);
    vTaskDelay(pdMS_TO_TICKS(40));

    // Tenta o comando de inicialização do modelo configurado e, se falhar, o do outro modelo.
    const uint8_t cmds[2] = { AHT_INIT_CMD, (AHT_INIT_CMD == 0xE1) ? 0xBE : 0xE1 };
    for (int i = 0; i < 2; i++) {
        uint8_t cmd[3] = { cmds[i], 0x08, 0x00 };
        if (i2c_bus_write(AHT_ADDR, cmd, 3) == ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(15));
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(15));
    }

    // AHT20/AHT21 já calibrados de fábrica dispensam a inicialização: basta responder à leitura.
    uint8_t status = 0;
    return i2c_bus_read(AHT_ADDR, &status, 1) == ESP_OK;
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
