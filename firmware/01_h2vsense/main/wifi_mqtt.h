#pragma once
#include <stdbool.h>
// Com CONFIG_H2V_ENABLE_WIFI_MQTT desligado, estas funções não fazem nada.
void net_start(void);
bool net_mqtt_connected(void);
int net_mqtt_publish(const char *topic, const char *payload, int qos, int retain);
