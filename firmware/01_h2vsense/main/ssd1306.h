#pragma once
// Transporte do OLED SSD1306 128x64 (I2C) sobre o i2c_bus compartilhado.
#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

// Sonda o endereço e envia a sequência de init. Retorna false se o OLED não responder (o firmware segue sem tela).
bool ssd1306_init(uint8_t addr);
// Envia o framebuffer inteiro (1024 bytes, formato de páginas).
esp_err_t ssd1306_flush(const uint8_t *fb);
