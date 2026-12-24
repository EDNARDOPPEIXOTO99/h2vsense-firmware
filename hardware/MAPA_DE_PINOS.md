# Mapa de pinos: ESP32-S3-DevKitC-1 N16R8 (IPEX)

Atualizado em 12/12/2026 com os componentes comprados (NF-e 033176). Montagem por jumper e protoboard.

**Evitar GPIO 26–37 (flash/PSRAM), 19 e 20 (USB), 0, 3, 45 e 46 (boot). Lógica de 3,3 V; GND de tudo em comum.**

## Bancada principal

| Módulo | Pinos do módulo | Liga em (ESP32-S3) | Atenção |
|---|---|---|---|
| ESP32-S3 DevKitC-1 | Antena IPEX | Conector IPEX da placa | Encaixar antes de ligar o Wi-Fi. |
| ESP32-S3 DevKitC-1 | USB-C | PC ou carregador 5 V / 2 A | Alimenta a placa e o MQ-8 (pino 5V). |
| OLED SSD1306 | VCC · GND · SCL · SDA | 3V3 · GND · GPIO 9 · GPIO 8 | Endereço 0x3C. |
| BMP280 | VCC · GND · SCL · SDA | 3V3 · GND · GPIO 9 · GPIO 8 | Só 3,3 V. SDO no GND = 0x76; CSB no 3V3, se existir. |
| AHT10 | VIN · GND · SCL · SDA | 3V3 · GND · GPIO 9 · GPIO 8 | Endereço 0x38. |
| ADS1115 | VDD · GND · SCL · SDA · ADDR | 3V3 · GND · GPIO 9 · GPIO 8 · GND | Endereço 0x48. Entrada A0 vem do divisor do MQ-8. |
| MQ-8 | VCC · GND | 5V · GND | Aquecedor ~150 mA. Pré-aquecer ~24 h antes de medir. |
| MQ-8 → ADS1115 | AO → divisor → A0 | AO → 10 kΩ → nó → A0 · nó → 2× 10 kΩ em série → GND | Reduz 5 V para ~3,3 V. Nunca ligar AO direto no ESP32. DO não é usado. |
| LED RGB KY-016 | R · G · B · − | GPIO 6 · GPIO 7 · GPIO 15 · GND | Resistores já na placa. Verde = normal, azul = alerta, vermelho = perigo. |
| Buzzer ativo KY-012 | S · − | GPIO 5 · GND | Pino do meio (+), se houver, no 3V3. |
| Botão 1 (silenciar) | VCC · GND · OUT | 3V3 · GND · GPIO 16 | Conferir no teste se o sinal vai a 0 ou a 1 ao apertar. |
| Botão 2 (alarme manual) | VCC · GND · OUT | 3V3 · GND · GPIO 18 | Idem. |
| Relé 3 V | VCC · GND · IN | 3V3 · GND · GPIO 4 | COM/NA só para carga de teste de baixa tensão na bancada. |

## Resumo dos GPIOs (igual ao `firmware/01_h2vsense/main/pins.h`)

| Função | GPIO |
|---|---|
| I2C SDA | 8 |
| I2C SCL | 9 |
| Relé | 4 |
| Buzzer | 5 |
| LED R | 6 |
| LED G | 7 |
| LED B | 15 |
| Botão silenciar | 16 |
| Botão alarme manual | 18 |

## Ordem de montagem e teste

1. **Placa sozinha:** Encaixar o DevKit na placa de expansão, ligar a antena e o USB-C. Gravar o 00_teste_pinos e ver o LED da placa piscar.
2. **Barramento I2C + OLED:** Ligar o OLED (3V3, GND, GPIO 8, GPIO 9). Rodar o scan I2C: deve aparecer 0x3C.
3. **BMP280 e AHT10:** Ligar em paralelo no mesmo barramento. O scan deve mostrar 0x3C, 0x76 e 0x38.
4. **ADS1115 + MQ-8:** Ligar o ADS1115 (0x48), montar o divisor na protoboard e o MQ-8 no 5V. Deixar o MQ-8 pré-aquecendo ~24 h.
5. **Atuadores e botões:** LED RGB, buzzer, 2 botões e relé nos GPIOs da tabela. Testar cada um no 00_teste_pinos.
6. **Firmware completo:** Gravar o 01_h2vsense, conferir leituras no OLED e no monitor serial. Fotos e vídeo de cada etapa = evidência.

## Unidade de demonstração ES3C28P (opcional)

| Ligação | Pinos | Liga em | Atenção |
|---|---|---|---|
| ES3C28P | Conector I2C 4P (1,25 mm) | Cabo que acompanha a placa → TCA9548A (VIN · GND · SDA · SCL) | TCA9548A com A0–A2 no GND = 0x70. |
| TCA9548A canal 0 | SD0 · SC0 | AHT10 (SDA · SCL) + 3V3 e GND | Isola o AHT10 (0x38) do touch da tela (0x38). |
| TCA9548A canal 1 | SD1 · SC1 | BMP280 (SDA · SCL) + 3V3 e GND |  |
| TCA9548A canal 2 | SD2 · SC2 | ADS1115 (SDA · SCL) + 3V3 e GND; A0 ← divisor do MQ-8 | MQ-8 precisa de 5 V com GND comum: usar o 5V do DevKit da bancada ou de uma fonte USB. |
| Modo recomendado | — | Sem sensores: a ES3C28P recebe os dados da bancada por MQTT e mostra os gráficos | Mais simples para vídeo e Demo Day. |

Confira a serigrafia de cada módulo antes de ligar: a ordem dos pinos muda entre fabricantes.
