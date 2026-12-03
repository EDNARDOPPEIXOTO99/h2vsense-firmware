# Mapa de pinos: ESP32-S3-DevKitC-1 N16R8

Lógica de 3,3 V. Carga maior passa por transistor ou módulo. GND de todas as fontes em comum.

**Evitar:** GPIO 26 a 37 (flash/PSRAM), 19 e 20 (USB), 0, 3, 45 e 46 (pinos de boot).

| Função | GPIO | Ligação | Alimentação |
|---|---|---|---|
| I2C SDA | 8 | OLED SSD1306 0x3C (compartilha o barramento; na BitDogLab era I2C1 próprio), BMP280 0x76/0x77, ADS1115 0x48, AHT 0x38 | 3,3 V |
| I2C SCL | 9 | mesmo barramento | 3,3 V |
| Relé (alarme) | 4 | módulo com optoacoplador | 5 V (bobina) |
| Buzzer ativo | 5 | GPIO, resistor 1 kΩ e transistor | 3,3 V ou 5 V |
| LED RGB vermelho | 6 | resistor 220–330 Ω | 3,3 V |
| LED RGB verde | 7 | resistor 220–330 Ω | 3,3 V |
| LED RGB azul | 15 | resistor 220–330 Ω | 3,3 V |
| Botão: silenciar alarme | 16 | pull-up interno, outro lado em GND | 3,3 V |
| Botão: alarme manual | 18 | pull-up interno, outro lado em GND | 3,3 V |
| Servo (opcional) | 17 | PWM (LEDC) | 5 V externo |
| MQ-8 | ADS1115 A0 | saída com divisor de tensão | 5 V (aquecedor ~150 mA) |

O MQ-8 precisa de cerca de 24 h de pré-aquecimento. Nunca ligar a saída de 5 V do MQ-8 direto em um GPIO do ESP32.

Conferir a numeração dos conectores na sua placa antes de ligar.
