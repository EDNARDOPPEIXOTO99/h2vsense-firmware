idf_component_register(
    SRCS "main.c" "i2c_bus.c" "aht10.c" "bmp280.c" "ads1115.c" "mq8.c"
         "sensor_math.c" "hmac_utils.c" "wifi_mqtt.c"
         "gfx.c" "ssd1306.c" "oled_screen.c"
    INCLUDE_DIRS "."
    REQUIRES driver esp_timer esp_wifi esp_event esp_netif nvs_flash mqtt mbedtls
)
