#include "i2c_bus.h"
#include "driver/i2c_master.h"
#include "pins.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#define I2C_TIMEOUT_MS 100
#define MAX_DEV 8

static i2c_master_bus_handle_t s_bus;
static struct { uint8_t addr; i2c_master_dev_handle_t h; } s_dev[MAX_DEV];
static int s_n;
static SemaphoreHandle_t s_lock;   // protege o cadastro lazy de dispositivos (varias tasks)

esp_err_t i2c_bus_init(void)
{
    i2c_master_bus_config_t cfg = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num = PIN_I2C_SCL,
        .sda_io_num = PIN_I2C_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    s_lock = xSemaphoreCreateMutex();
    if (!s_lock) return ESP_ERR_NO_MEM;
    return i2c_new_master_bus(&cfg, &s_bus);
}

static i2c_master_dev_handle_t get_dev(uint8_t addr)
{
    i2c_master_dev_handle_t h = NULL;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    for (int i = 0; i < s_n && !h; i++) {
        if (s_dev[i].addr == addr) h = s_dev[i].h;
    }
    if (!h && s_n < MAX_DEV) {
        i2c_device_config_t dc = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = addr,
            .scl_speed_hz = 100000,
        };
        if (i2c_master_bus_add_device(s_bus, &dc, &h) == ESP_OK) {
            s_dev[s_n].addr = addr;
            s_dev[s_n].h = h;
            s_n++;
        } else {
            h = NULL;
        }
    }
    xSemaphoreGive(s_lock);
    return h;
}

esp_err_t i2c_bus_write(uint8_t addr, const uint8_t *data, size_t len)
{
    i2c_master_dev_handle_t h = get_dev(addr);
    return h ? i2c_master_transmit(h, data, len, I2C_TIMEOUT_MS) : ESP_ERR_NO_MEM;
}

esp_err_t i2c_bus_read(uint8_t addr, uint8_t *data, size_t len)
{
    i2c_master_dev_handle_t h = get_dev(addr);
    return h ? i2c_master_receive(h, data, len, I2C_TIMEOUT_MS) : ESP_ERR_NO_MEM;
}

esp_err_t i2c_bus_write_read(uint8_t addr, const uint8_t *w, size_t wlen, uint8_t *r, size_t rlen)
{
    i2c_master_dev_handle_t h = get_dev(addr);
    return h ? i2c_master_transmit_receive(h, w, wlen, r, rlen, I2C_TIMEOUT_MS) : ESP_ERR_NO_MEM;
}

bool i2c_bus_probe(uint8_t addr)
{
    return i2c_master_probe(s_bus, addr, 50) == ESP_OK;
}
