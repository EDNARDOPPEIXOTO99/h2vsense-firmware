#include "wifi_mqtt.h"
#include "sdkconfig.h"

#ifdef CONFIG_H2V_ENABLE_WIFI_MQTT
#include <string.h>
#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "mqtt_client.h"

static const char *TAG = "net";
static esp_mqtt_client_handle_t s_mqtt;
static volatile bool s_mqtt_ok;

static void on_wifi(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg; (void)data;
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "Wi-Fi desconectado, tentando de novo");
        esp_wifi_connect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ESP_LOGI(TAG, "Wi-Fi conectado, IP obtido");
        if (s_mqtt) esp_mqtt_client_start(s_mqtt);
    }
}

static void on_mqtt(void *args, esp_event_base_t base, int32_t id, void *data)
{
    (void)args; (void)base;
    esp_mqtt_event_handle_t ev = (esp_mqtt_event_handle_t)data;
    switch ((esp_mqtt_event_id_t)id) {
    case MQTT_EVENT_CONNECTED:
        s_mqtt_ok = true;
        ESP_LOGI(TAG, "MQTT conectado");
        esp_mqtt_client_subscribe(ev->client, "h2v/cmd", 0);
        break;
    case MQTT_EVENT_DISCONNECTED:
        s_mqtt_ok = false;
        ESP_LOGW(TAG, "MQTT desconectado");
        break;
    default:
        break;
    }
}

void net_start(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t wcfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&wcfg));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi, NULL));

    esp_mqtt_client_config_t mcfg = {
        .broker.address.uri = CONFIG_H2V_MQTT_URI,
        .credentials.client_id = CONFIG_H2V_MQTT_CLIENT_ID,
    };
    if (strlen(CONFIG_H2V_MQTT_USER) > 0) {
        mcfg.credentials.username = CONFIG_H2V_MQTT_USER;
        mcfg.credentials.authentication.password = CONFIG_H2V_MQTT_PASSWORD;
    }
    s_mqtt = esp_mqtt_client_init(&mcfg);
    esp_mqtt_client_register_event(s_mqtt, ESP_EVENT_ANY_ID, on_mqtt, NULL);

    wifi_config_t wc = { 0 };
    strncpy((char *)wc.sta.ssid, CONFIG_H2V_WIFI_SSID, sizeof(wc.sta.ssid) - 1);
    strncpy((char *)wc.sta.password, CONFIG_H2V_WIFI_PASSWORD, sizeof(wc.sta.password) - 1);
    wc.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wc));
    ESP_ERROR_CHECK(esp_wifi_start());
}

bool net_mqtt_connected(void) { return s_mqtt_ok; }

int net_mqtt_publish(const char *topic, const char *payload, int qos, int retain)
{
    if (!s_mqtt || !s_mqtt_ok) return -1;
    return esp_mqtt_client_publish(s_mqtt, topic, payload, 0, qos, retain);
}
#else
void net_start(void) {}
bool net_mqtt_connected(void) { return false; }
int net_mqtt_publish(const char *topic, const char *payload, int qos, int retain)
{
    (void)topic; (void)payload; (void)qos; (void)retain;
    return -1;
}
#endif
