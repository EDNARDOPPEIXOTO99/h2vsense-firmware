#include "ssd1306.h"
#include "i2c_bus.h"
#include "gfx.h"
#include "esp_log.h"

#define TAG "ssd1306"

static uint8_t s_addr;

static esp_err_t cmds(const uint8_t *c, size_t n)
{
    uint8_t buf[40];
    if (n > sizeof(buf) - 1) return ESP_ERR_INVALID_SIZE;
    buf[0] = 0x00;                       // Co=0, D/C#=0: tudo que segue é comando
    for (size_t i = 0; i < n; i++) buf[i + 1] = c[i];
    return i2c_bus_write(s_addr, buf, n + 1);
}

bool ssd1306_init(uint8_t addr)
{
    s_addr = addr;
    if (!i2c_bus_probe(addr)) {
        ESP_LOGW(TAG, "OLED nao encontrado em 0x%02X (seguindo sem tela)", addr);
        return false;
    }
    // Mesma configuração do protótipo (pico-ssd1306), para 128x64 com charge pump interno.
    static const uint8_t init[] = {
        0xAE,             // display off
        0xD5, 0x80,       // clock
        0xA8, 0x3F,       // multiplex 64
        0xD3, 0x00,       // offset
        0x40,             // start line
        0x8D, 0x14,       // charge pump on
        0xA1,             // segment remap (coluna 127 = SEG0)
        0xC8,             // varredura COM invertida
        0xDA, 0x12,       // COM pins
        0x81, 0xCF,       // contraste
        0xD9, 0xF1,       // pre-charge
        0xDB, 0x30,       // VCOMH
        0xA4,             // segue a RAM
        0xA6,             // normal (nao invertido)
        0x20, 0x00,       // endereçamento horizontal
        0xAF,             // display on
    };
    if (cmds(init, sizeof(init)) != ESP_OK) {
        ESP_LOGW(TAG, "falha no init do OLED");
        return false;
    }
    ESP_LOGI(TAG, "OLED OK em 0x%02X", addr);
    return true;
}

esp_err_t ssd1306_flush(const uint8_t *fb)
{
    static const uint8_t win[] = { 0x21, 0, GFX_W - 1, 0x22, 0, GFX_H / 8 - 1 };   // colunas 0..127, páginas 0..7
    esp_err_t e = cmds(win, sizeof(win));
    if (e != ESP_OK) return e;
    uint8_t buf[1 + GFX_W];
    buf[0] = 0x40;                       // Co=0, D/C#=1: dados
    for (int page = 0; page < GFX_H / 8; page++) {   // 8 blocos de 128 bytes (modo horizontal faz o wrap sozinho)
        for (int i = 0; i < GFX_W; i++) buf[1 + i] = fb[page * GFX_W + i];
        e = i2c_bus_write(s_addr, buf, sizeof(buf));
        if (e != ESP_OK) return e;
    }
    return ESP_OK;
}
