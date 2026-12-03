#pragma once
#include <stdbool.h>
bool ads1115_present(void);
// Leitura single-shot do canal 0..3 contra GND, ganho ±4,096 V. Retorna volts na entrada do ADS.
bool ads1115_read_volts(int channel, float *volts);
