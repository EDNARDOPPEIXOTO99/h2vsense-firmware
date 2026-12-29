#pragma once
// Mapa de pinos: ver hardware/MAPA_DE_PINOS.md. Evitar GPIO 26–37, 19, 20, 0, 3, 45 e 46.
#define PIN_I2C_SDA   8
#define PIN_I2C_SCL   9
#define PIN_RELE      4
#define PIN_BUZZER    5
#define PIN_LED_R     6
#define PIN_LED_G     7
#define PIN_LED_B     15
#define PIN_BTN_ALARM 16   // silenciar / reativar o alarme
#define PIN_BTN_MANUAL 18  // alarme manual liga/desliga

// Nível lógico do botão pressionado. Os módulos de botão da bancada (VCC/OUT/GND) têm
// resistor de pull-down e vão a 1 ao pressionar (teste de 28/12/2026). Para botão simples
// ligado ao GND, use 0.
#define BTN_ACTIVE_LEVEL 1
