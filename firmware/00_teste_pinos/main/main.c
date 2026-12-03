// Teste de bancada H2VSENSE: LEDs, buzzer, relé, botão e varredura I2C.
// Requer ESP-IDF 5.3 ou superior. Pinos conforme hardware/MAPA_DE_PINOS.md.
// Segurança: o relé só aciona enquanto o botão é mantido pressionado.
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

#define PIN_I2C_SDA  8
#define PIN_I2C_SCL  9
#define PIN_RELE     4
#define PIN_BUZZER   5
#define PIN_LED_R    6
#define PIN_LED_G    7
#define PIN_LED_B    15
#define PIN_BOTAO    16

static const char *TAG = "teste_pinos";
static const gpio_num_t SAIDAS[] = { PIN_RELE, PIN_BUZZER, PIN_LED_R, PIN_LED_G, PIN_LED_B };
#define N_SAIDAS (sizeof(SAIDAS) / sizeof(SAIDAS[0]))

static void saidas_init(void)
{
    gpio_config_t cfg = {
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    for (size_t i = 0; i < N_SAIDAS; i++) {
        cfg.pin_bit_mask |= 1ULL << SAIDAS[i];
    }
    ESP_ERROR_CHECK(gpio_config(&cfg));
    for (size_t i = 0; i < N_SAIDAS; i++) {
        gpio_set_level(SAIDAS[i], 0);
    }
}

static void botao_init(void)
{
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << PIN_BOTAO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&cfg));
}

static void i2c_varredura(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num = PIN_I2C_SCL,
        .sda_io_num = PIN_I2C_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    int achados = 0;
    for (uint8_t addr = 0x08; addr < 0x78; addr++) {
        if (i2c_master_probe(bus, addr, 50) == ESP_OK) {
            ESP_LOGI(TAG, "I2C: dispositivo em 0x%02X", addr);
            achados++;
        }
    }
    ESP_LOGI(TAG, "I2C: %d dispositivo(s). Esperado: OLED 0x3C, BMP280 0x76/0x77, ADS1115 0x48, AHT 0x38", achados);
    ESP_ERROR_CHECK(i2c_del_master_bus(bus));
}

static void pisca(gpio_num_t pino, int ms)
{
    gpio_set_level(pino, 1);
    vTaskDelay(pdMS_TO_TICKS(ms));
    gpio_set_level(pino, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
}

void app_main(void)
{
    saidas_init();
    botao_init();
    i2c_varredura();

    while (1) {
        pisca(PIN_LED_R, 300);
        pisca(PIN_LED_G, 300);
        pisca(PIN_LED_B, 300);
        pisca(PIN_BUZZER, 100);

        // Relé: só aciona enquanto o botão estiver pressionado (nível baixo).
        int pressionado = (gpio_get_level(PIN_BOTAO) == 0);
        ESP_LOGI(TAG, "botão: %s", pressionado ? "PRESSIONADO" : "solto");
        gpio_set_level(PIN_RELE, pressionado ? 1 : 0);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(PIN_RELE, 0);
    }
}
