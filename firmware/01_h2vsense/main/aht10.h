#pragma once
#include <stdbool.h>
bool aht_init(void);
bool aht_read(float *temp_c, float *hum_pct);
