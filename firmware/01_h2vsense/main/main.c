// H2VSENSE: ESP32-S3 + FreeRTOS. Porte do protótipo RP2040 (EmbarcaTech).
// Etapa 1 (M1): sensores, atuadores, alarme, telemetria serial e MQTT em texto simples.
// OLED SSD1306 (mesma tela da BitDogLab) mostra os dados dos sensores.
// Pendente (M2): TinyML treinado, MQTT/TLS, OTA.
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "sdkconfig.h"

#include "pins.h"
#include "sensor_data.h"
#include "sensor_math.h"
#include "i2c_bus.h"
#include "aht10.h"
#include "bmp280.h"
#include "ads1115.h"
#include "mq8.h"
#include "hmac_utils.h"
#include "wifi_mqtt.h"
#include "ssd1306.h"
#include "oled_screen.h"

#define TAG "h2vsense"
#define LIM_ALERTA   ((float)CONFIG_H2V_LIM_ALERTA_PPM)
#define LIM_PERIGO   ((float)CONFIG_H2V_LIM_PERIGO_PPM)
#define LIM_CRITICO  ((float)CONFIG_H2V_LIM_CRITICO_PPM)
#define SILENCIO_TIMEOUT_MS (5u * 60u * 1000u)

static QueueHandle_t q_telem;   // última telemetria (1 posição, sobrescrita)
static QueueHandle_t q_pub;     // cópia para o MQTT
static QueueHandle_t q_events;  // botões

static mq8_t s_mq8;
static bool s_aht_ok, s_bmp_ok, s_ads_ok, s_oled_ok;
static gfx_t s_fb;   // framebuffer do OLED (estatico: nao pesa na pilha da task)

static volatile bool alarme_ativo, alarme_manual, silenciado;
static volatile uint32_t silencio_inicio_ms;
static volatile float gas_atual_ppm;
static volatile bool prev_alerta;

static inline uint32_t now_ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }

// ---------------- GPIO ----------------
static void gpio_init_all(void)
{
    gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_num_t outs[] = { PIN_RELE, PIN_BUZZER, PIN_LED_R, PIN_LED_G, PIN_LED_B };
    for (size_t i = 0; i < sizeof(outs) / sizeof(outs[0]); i++) out.pin_bit_mask |= 1ULL << outs[i];
    ESP_ERROR_CHECK(gpio_config(&out));
    for (size_t i = 0; i < sizeof(outs) / sizeof(outs[0]); i++) gpio_set_level(outs[i], 0);

    gpio_config_t in = {
        .pin_bit_mask = (1ULL << PIN_BTN_ALARM) | (1ULL << PIN_BTN_MANUAL),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = BTN_ACTIVE_LEVEL ? GPIO_PULLUP_DISABLE : GPIO_PULLUP_ENABLE,
        .pull_down_en = BTN_ACTIVE_LEVEL ? GPIO_PULLDOWN_ENABLE : GPIO_PULLDOWN_DISABLE,
        .intr_type = BTN_ACTIVE_LEVEL ? GPIO_INTR_POSEDGE : GPIO_INTR_NEGEDGE,
    };
    ESP_ERROR_CHECK(gpio_config(&in));
}

static void IRAM_ATTR btn_isr(void *arg)
{
    BaseType_t hpw = pdFALSE;
    event_t ev = { .ts_ms = (uint32_t)(esp_timer_get_time() / 1000),
                   .type = ((int)(intptr_t)arg == PIN_BTN_ALARM) ? EVT_BTN_ALARM : EVT_BTN_MANUAL };
    xQueueSendFromISR(q_events, &ev, &hpw);
    if (hpw) portYIELD_FROM_ISR();
}

// ---------------- Tasks ----------------
static void task_events(void *p)
{
    (void)p;
    event_t ev;
    uint32_t last_alarm = 0, last_manual = 0;
    for (;;) {
        if (xQueueReceive(q_events, &ev, portMAX_DELAY) != pdTRUE) continue;

        if (ev.type == EVT_BTN_ALARM) {
            if (ev.ts_ms - last_alarm < 250) continue;   // debounce por tempo
            last_alarm = ev.ts_ms;
            if (alarme_ativo) {
                silenciado = !silenciado;
                if (silenciado) silencio_inicio_ms = ev.ts_ms;
                ESP_LOGI(TAG, "silenciar=%d", silenciado);
            }
        } else if (ev.type == EVT_BTN_MANUAL) {
            if (ev.ts_ms - last_manual < 250) continue;
            last_manual = ev.ts_ms;
            if (alarme_ativo && alarme_manual) {
                alarme_ativo = false; alarme_manual = false; silenciado = false; gas_atual_ppm = 0;
                ESP_LOGI(TAG, "alarme manual DESLIGADO");
            } else {
                alarme_ativo = true; alarme_manual = true; silenciado = false; gas_atual_ppm = LIM_PERIGO;
                ESP_LOGI(TAG, "alarme manual LIGADO");
            }
        }
    }
}

static void task_sensors(void *p)
{
    (void)p;
    uint32_t seq = 0;
    for (;;) {
        telemetry_t t = { 0 };
        t.seq = seq++;
        t.ts_ms = now_ms();

        if (s_aht_ok && aht_read(&t.temp_c, &t.hum_pct)) t.ok_mask |= 1;
        if (s_bmp_ok) {
            float tb;
            if (bmp280_read(&tb, &t.press_hpa)) { t.alt_m = altitude_from_hpa(t.press_hpa); t.ok_mask |= 2; }
        }
        if (s_ads_ok) {
            mq8_reading_t mq = mq8_read_avg(&s_mq8, 5, 10);
            if (mq.valid) { t.mq8_ratio = mq.ratio; t.h2_ppm = mq.h2_ppm; t.ok_mask |= 4; }
        }
        t.h2_calibrated = 0;   // vira 1 só após calibrar com gás de referência (Mês 1/2)

        t.ml_score = tinyml_baseline(t.h2_ppm, t.temp_c, t.press_hpa, t.hum_pct);
        t.ml_alert = (t.ml_score >= 0.80f);

        if (!alarme_manual && (t.ok_mask & 4)) {
            bool alerta = (t.h2_ppm >= LIM_ALERTA);
            if (alerta) {
                if (!silenciado) alarme_ativo = true;
                gas_atual_ppm = t.h2_ppm;
                if (!prev_alerta) { prev_alerta = true; ESP_LOGW(TAG, "ALERTA H2 %.0f ppm (estimado)", t.h2_ppm); }
            } else if (prev_alerta) {
                prev_alerta = false; alarme_ativo = false; silenciado = false; gas_atual_ppm = 0;
            }
        }
        t.alarm = alarme_ativo ? 1 : 0;
        t.silenced = silenciado ? 1 : 0;
        t.btn = (gpio_get_level(PIN_BTN_ALARM) == BTN_ACTIVE_LEVEL);

        xQueueOverwrite(q_telem, &t);
        xQueueOverwrite(q_pub, &t);
        ESP_LOGI(TAG, "T=%.1fC UR=%.0f%% P=%.1fhPa Rs/R0=%.3f H2~%.0fppm(est) ML=%.2f alarme=%d ok=0x%X",
                 t.temp_c, t.hum_pct, t.press_hpa, t.mq8_ratio, t.h2_ppm, t.ml_score, t.alarm, t.ok_mask);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void task_display(void *p)
{
    (void)p;
    telemetry_t t;
    for (;;) {
        if (xQueuePeek(q_telem, &t, 0) == pdTRUE) {
            // o estado do alarme muda mais rapido que a leitura (botoes): usa o valor atual
            t.alarm = alarme_ativo ? 1 : 0;
            t.silenced = silenciado ? 1 : 0;
            oled_screen_draw(&s_fb, &t, net_mqtt_connected());
            esp_err_t e = ssd1306_flush(s_fb.buf);
            if (e != ESP_OK) ESP_LOGW(TAG, "OLED flush: %s", esp_err_to_name(e));
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void atuadores_set(int r, int g, int b, int buz)
{
    gpio_set_level(PIN_LED_R, r); gpio_set_level(PIN_LED_G, g); gpio_set_level(PIN_LED_B, b);
    gpio_set_level(PIN_BUZZER, buz);
#ifdef CONFIG_H2V_RELAY_ON_ALARM
    gpio_set_level(PIN_RELE, r);   // relé acompanha o vermelho: só bancada, nunca em área classificada
#endif
}

static void task_actuators(void *p)
{
    (void)p;
    bool blink = false;
    uint32_t last = 0;
    for (;;) {
        uint32_t ms = now_ms();
        if (silenciado && (ms - silencio_inicio_ms > SILENCIO_TIMEOUT_MS)) silenciado = false;

        if (alarme_ativo && !silenciado) {
            uint32_t period = (gas_atual_ppm >= LIM_CRITICO) ? 100 : (gas_atual_ppm >= LIM_PERIGO) ? 250 : 500;
            if (ms - last > period) { blink = !blink; last = ms; }
            atuadores_set(blink, 0, 0, blink);
        } else if (alarme_ativo && silenciado) {
            if (ms - last > 1000) { blink = !blink; last = ms; }
            atuadores_set(0, blink, 0, 0);
        } else {
            atuadores_set(0, 1, 0, 0);   // normal: verde
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

// Mensagem: JSON + campo "hmac" (HMAC-SHA256 do JSON sem o campo hmac). O "seq" evita repetição de mensagens.
static void build_payload(const telemetry_t *t, char *out, size_t n)
{
    char body[400];
    snprintf(body, sizeof(body),
        "{\"seq\":%lu,\"ts\":%lu,\"h2_ppm\":%.0f,\"cal\":%d,\"temp_c\":%.2f,\"hum_pct\":%.2f,"
        "\"press_hpa\":%.2f,\"alt_m\":%.1f,\"mq8_ratio\":%.3f,\"ml\":%.2f,\"ml_alert\":%d,"
        "\"alarm\":%d,\"btn\":%d,\"ok\":%d}",
        (unsigned long)t->seq, (unsigned long)t->ts_ms, t->h2_ppm, t->h2_calibrated, t->temp_c, t->hum_pct,
        t->press_hpa, t->alt_m, t->mq8_ratio, t->ml_score, t->ml_alert, t->alarm, t->btn, t->ok_mask);

#ifdef CONFIG_H2V_HMAC_KEY
    const char *key = CONFIG_H2V_HMAC_KEY;
#else
    const char *key = "";
#endif
    if (strlen(key) == 0) { snprintf(out, n, "%s", body); return; }

    uint8_t mac[32];
    char hex[65];
    if (hmac_sha256((const uint8_t *)key, strlen(key), (const uint8_t *)body, strlen(body), mac) != 0) {
        snprintf(out, n, "%s", body);
        return;
    }
    bytes_to_hex(mac, 32, hex, sizeof(hex));
    size_t len = strlen(body);
    body[len - 1] = '\0';   // remove a chave final '}'
    snprintf(out, n, "%s,\"hmac\":\"%s\"}", body, hex);
}

static void task_mqtt(void *p)
{
    (void)p;
    telemetry_t t;
    char payload[560];
    for (;;) {
        if (xQueueReceive(q_pub, &t, pdMS_TO_TICKS(2000)) == pdTRUE && net_mqtt_connected()) {
            build_payload(&t, payload, sizeof(payload));
            net_mqtt_publish("h2v/telemetry", payload, 0, 0);
        }
    }
}

// ---------------- app_main ----------------
void app_main(void)
{
    ESP_LOGI(TAG, "=== H2VSENSE (ESP32-S3) ===");

    esp_err_t nv = nvs_flash_init();
    if (nv == ESP_ERR_NVS_NO_FREE_PAGES || nv == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

    gpio_init_all();
    ESP_ERROR_CHECK(i2c_bus_init());

    s_aht_ok = aht_init();
    s_bmp_ok = bmp280_init();
    s_ads_ok = ads1115_present();
    ESP_LOGI(TAG, "AHT:%s BMP280:%s ADS1115:%s", s_aht_ok ? "OK" : "FALHA", s_bmp_ok ? "OK" : "FALHA", s_ads_ok ? "OK" : "FALHA");

#ifdef CONFIG_H2V_OLED_ENABLE
    s_oled_ok = ssd1306_init(CONFIG_H2V_OLED_ADDR);
    if (s_oled_ok) {
        oled_screen_boot(&s_fb, "iniciando...");
        ssd1306_flush(s_fb.buf);
    }
#endif

    mq8_init(&s_mq8);
    if (s_ads_ok && !s_mq8.r0_ok) {
        // Atenção: só vale em ar limpo e com o sensor pré-aquecido (~24 h).
        if (s_oled_ok) {
            oled_screen_boot(&s_fb, "calibrando MQ-8...");
            ssd1306_flush(s_fb.buf);
        }
        bool ok = mq8_calibrate_r0(&s_mq8, 20, 50);
        ESP_LOGW(TAG, "R0 do MQ-8 %s: %.2f kohm. ppm continua sendo ESTIMATIVA ate calibrar com gas de referencia.",
                 ok ? "calibrado no boot" : "NAO calibrado (padrao)", s_mq8.r0_kohm);
    }

    q_telem = xQueueCreate(1, sizeof(telemetry_t));
    q_pub = xQueueCreate(1, sizeof(telemetry_t));
    q_events = xQueueCreate(10, sizeof(event_t));
    configASSERT(q_telem && q_pub && q_events);

    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_BTN_ALARM, btn_isr, (void *)(intptr_t)PIN_BTN_ALARM));
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_BTN_MANUAL, btn_isr, (void *)(intptr_t)PIN_BTN_MANUAL));

    net_start();   // não faz nada se Wi-Fi/MQTT estiver desabilitado no menuconfig

    xTaskCreate(task_sensors,   "sensors", 4096, NULL, 2, NULL);
    xTaskCreate(task_actuators, "act",     2048, NULL, 4, NULL);
    xTaskCreate(task_events,    "events",  2048, NULL, 3, NULL);
    xTaskCreate(task_mqtt,      "mqtt",    6144, NULL, 1, NULL);
    if (s_oled_ok) xTaskCreate(task_display, "display", 3072, NULL, 1, NULL);
}
