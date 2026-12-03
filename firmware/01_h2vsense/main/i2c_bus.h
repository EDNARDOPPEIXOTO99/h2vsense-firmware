#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "esp_err.h"

esp_err_t i2c_bus_init(void);
esp_err_t i2c_bus_write(uint8_t addr, const uint8_t *data, size_t len);
esp_err_t i2c_bus_read(uint8_t addr, uint8_t *data, size_t len);
esp_err_t i2c_bus_write_read(uint8_t addr, const uint8_t *w, size_t wlen, uint8_t *r, size_t rlen);
bool i2c_bus_probe(uint8_t addr);
