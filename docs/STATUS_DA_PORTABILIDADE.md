
# Status da portabilidade (RP2040 BitDogLab para ESP32-S3)

Base: repositório de origem https://github.com/EDNARDOPPEIXOTO99/H2VSENSE (commit "ajustes finais v2").
Firmware novo: `firmware/01_h2vsense/`. Não foi compilado contra o ESP-IDF no ambiente de desenvolvimento do assistente. Os cálculos (BMP280, AHT, ADS1115, MQ-8) e o desenho da tela do OLED foram testados no computador (com AddressSanitizer), usando os vetores do datasheet Bosch: `bash firmware/01_h2vsense/test_host/run.sh`.

| Módulo | Origem (RP2040) | Novo (ESP32-S3) | Estado |
|---|---|---|---|
| AHT10/AHT20 | `aht10.c` | `aht10.c` + `sensor_math.c` | Portado (cálculo testado) |
| BMP280 | `bmp280.c` | `bmp280.c` + `sensor_math.c` | Reescrito pela compensação oficial Bosch (testado) |
| MQ-8 | `mq8.c` (ADC do RP2040) | `mq8.c` + `ads1115.c` | Portado: leitura agora pelo ADS1115 e divisor de tensão |
| Atuadores e alarme | `H2VSENSE.c` | `main.c` | Portado (LED RGB, buzzer, 2 botões com interrupção, relé opcional) |
| FreeRTOS | 4 tasks | 5 tasks (sensores, atuadores, eventos, MQTT, display) | Portado (pilhas em bytes no ESP-IDF) |
| Wi-Fi e MQTT | lwIP/cyw43 | `wifi_mqtt.c` (esp-mqtt) | Portado, sem TLS. Desligado por padrão no menuconfig |
| HMAC-SHA256 | `hmac_utils.c` | `hmac_utils.c` | Portado e melhorado: assinatura dentro da mensagem, com `seq`; chave via menuconfig |
| OLED SSD1306 128x64 | `ssd1306.c` (pico-ssd1306, MIT) | `ssd1306.c` + `gfx.c` + `oled_screen.c` | Portado (etapa 1b): driver próprio sobre o `i2c_bus`, fonte 5x7 do protótipo, task `display` a cada 500 ms. Layout e framebuffer testados no PC. **Falta testar no hardware** |
| TinyML | `tinyml_model.c` | `sensor_math.c` | Portado como baseline (soma ponderada). **Não é modelo treinado**: o treino é o Mês 2 |
| Potenciômetro | `potentiometer.c` | removido | Era simulação de gás; agora o MQ-8 é lido de verdade |
| MQTT/TLS e OTA | não existia | pendente | Mês 2 |

## O que ainda é estimativa

- O **ppm de H2 é uma curva genérica** (`mq8_ppm_placeholder`), igual ao protótipo original. A telemetria envia `"cal":0`. Para a meta de precisão do plano (Mês 5), é preciso calibrar com gás de referência (combinar com o IFCE H2Lab).
- O **R0 do MQ-8** é calibrado no boot em "ar limpo". Só vale com o sensor pré-aquecido (~24 h) e em ar limpo.
- Os **limites de alerta** (500, 1000 e 2000 ppm) vieram do protótipo. Defina-os com critério de segurança antes do piloto.
- O **modelo TinyML** do protótipo era uma soma ponderada à mão. O Mês 2 precisa de um modelo treinado com dados reais.

## Tela do OLED

```
H2VSENSE        NORMAL     (faixa invertida + ALARME quando em alarme; SILENC. quando silenciado)
T:25.1C UR:50%
P:1006hPa Alt:52m
H2:123ppm                  (fonte grande)
EST R:0.98 ML:0.12      M  (EST = ppm estimado; CAL = calibrado; M = MQTT conectado)
```

- Sensor sem leitura válida mostra `--` no lugar do número.
- Se o OLED não responder no endereço configurado (`menuconfig` > H2VSENSE > OLED), o firmware segue sem tela.
- Na BitDogLab o OLED ficava num barramento I2C próprio (GPIO 14/15). No ESP32-S3 ele divide o barramento I2C dos sensores (GPIO 8/9), com endereço 0x3C, sem conflito.
- Ao rodar `bash firmware/01_h2vsense/test_host/run.sh -v` você vê a tela desenhada em ASCII no terminal.
