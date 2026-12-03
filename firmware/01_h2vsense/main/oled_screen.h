#pragma once
// Layout da tela de dados (128x64). Código puro: testável no PC.
#include <stdbool.h>
#include "gfx.h"
#include "sensor_data.h"

void oled_screen_draw(gfx_t *g, const telemetry_t *t, bool net_ok);
void oled_screen_boot(gfx_t *g, const char *l2);
