# Passo a passo da montagem por fases

Versão de 24/12/2026 (datas da bancada revisadas). Componentes da NF-e 033176 (Smart Kits, 12/12/2026). Ligações detalhadas em `MAPA_DE_PINOS.md`.

## Cuidados

- Montar e desmontar sempre com o USB desligado.
- Conferir a serigrafia de cada módulo antes de ligar: a ordem dos pinos muda entre fabricantes.
- Tudo em 3,3 V, exceto o MQ-8 (5 V). GND de todos os módulos em comum.
- Não testar o MQ-8 com isqueiro, gás de cozinha nem hidrogênio em casa. Teste com gás só no IFCE, em câmara controlada.
- Os itens em dobro são reserva ou a 2ª unidade do piloto: monto só uma bancada agora.

## Fase 0: conferência dos componentes

| Feito | Qtd | Item | O que conferir |
|---|---|---|---|
| [ ] | 2 | Placa ESP32-S3 DevKitC N16R8 com conector IPEX | Gravação N16R8 no módulo, pinos soldados, conector IPEX. Uma é a bancada; a outra fica guardada para a 2ª unidade do piloto |
| [ ] | 1 | Placa de expansão GPIO para ESP32-S3 | Encaixe do DevKit e serigrafia dos pinos (3V3, 5V, GND, G8, G9) |
| [ ] | 2 | Sensor de gás MQ-8 (hidrogênio) | Pinos VCC, GND, AO e DO; potenciômetro inteiro |
| [ ] | 2 | Módulo ADS1115 (ADC 16 bits, I2C) | Pinos soldados; pino ADDR |
| [ ] | 2 | Módulo BMP280 (temperatura e pressão) | Pinos soldados (I2C); 4 ou 6 pinos |
| [ ] | 2 | Módulo AHT10 (temperatura e umidade) | Pinos soldados |
| [ ] | 2 | Display OLED 0,96" 128×64 I2C | Ordem dos pinos (VCC/GND ou GND/VCC primeiro); película na tela |
| [ ] | 2 | Módulo LED RGB KY-016 | Pinos R, G, B e − |
| [ ] | 2 | Módulo buzzer ativo KY-012 | Pinos S, meio e − |
| [ ] | 4 | Módulo push button 12×12 com capa | Pinos e capas |
| [ ] | 1 | Protoboard 830 pontos | Trilhos de alimentação inteiros |
| [ ] | 2 | Jumpers macho/macho 40 vias, 20 cm | Pacotes fechados |
| [ ] | 2 | Jumpers macho/fêmea 40 vias, 20 cm | Pacotes fechados |
| [ ] | 2 | Jumpers fêmea/fêmea 40 vias, 20 cm | Pacotes fechados |
| [ ] | 1 | Resistor 10 kΩ 1/4 W (10 unidades) | 10 resistores (marrom, preto, laranja) |
| [ ] | 2 | Cabo USB tipo C, 1 m | Cabo de dados (o PC reconhece a placa) |
| [ ] | 2 | Antena Wi-Fi 2,4 GHz IPX, 15 cm | Conector IPX e faixa 2,4 GHz na etiqueta |
| [ ] | 1 | Placa ESP32-S3 com display 2,8" touch capacitivo | Tela sem trincas; cabo I2C de 4 vias na caixa |
| [ ] | 1 | Módulo multiplexador I2C TCA9548A | Pinos soldados; A0, A1 e A2 |
| [ ] | 1 | Cartão microSD 8 GB classe 10 | Lacre; vai na unidade de demonstração |
| [ ] | 1 | Módulo relé 3 V, 1 canal | Pinos VCC, GND, IN; bornes COM, NA, NF |

## Dezembro/2026: bancada completa

### Fase 0 · Conferência (feita em 22/12)

1. Abrir a caixa ao lado do DANFE e marcar cada linha da lista de conferência.
2. Fotografar o conjunto e a nota juntos, sem mostrar o endereço e o telefone da nota.
3. Ligar cada ESP32-S3 no USB do PC e conferir se aparece uma porta COM no Gerenciador de Dispositivos.

Evidência: Foto do conjunto; lista de conferência marcada

### Fase 1 · Placa sozinha (24/12)

1. Encaixar o DevKit na placa de expansão e ligar a antena antes do USB.
2. No terminal MSYS2: cd C:\h2vsense-firmware → git pull → cd firmware/00_teste_pinos.
3. idf.py set-target esp32s3 → idf.py build flash monitor -p COMx (x = porta do passo anterior).
4. Ver o log de boot no monitor serial (Ctrl+] para sair).

Evidência: Print do monitor serial com o boot

### Fase 2 · Barramento I2C (24/12)

1. Com o USB desligado, ligar o OLED: VCC 3V3, GND, SDA GPIO 8, SCL GPIO 9.
2. Gravar o 00_teste_pinos de novo: a varredura I2C deve mostrar 0x3C.
3. Ligar BMP280 e AHT10 em paralelo no mesmo barramento. A varredura deve mostrar 0x3C, 0x76 e 0x38.

Evidência: Foto da protoboard + print da varredura I2C

### Fase 3 · ADS1115 e MQ-8 (26/12, com pré-aquecimento até 27/12)

1. Ligar o ADS1115 no barramento com ADDR no GND. A varredura deve mostrar 0x48.
2. Montar o divisor na protoboard: AO do MQ-8 → 10 kΩ → nó → A0 do ADS1115; nó → 2 resistores de 10 kΩ em série → GND.
3. MQ-8 no 5V e GND. Nunca ligar AO direto num pino do ESP32.
4. Deixar o MQ-8 ligado ~24 h para o pré-aquecimento (aquece; não encostar).

Evidência: Foto do divisor; varredura com 4 endereços

### Fase 4 · Alertas e botões (27/12)

1. LED RGB: R GPIO 6, G GPIO 7, B GPIO 15, − GND.
2. Buzzer: S GPIO 5, − GND. Relé: IN GPIO 4, VCC 3V3, GND (sem carga nos bornes).
3. Botões: OUT GPIO 16 (silenciar) e GPIO 18 (alarme manual), VCC 3V3, GND.
4. Rodar o 00_teste_pinos e anotar se o botão vai a 0 ou a 1 ao apertar.

Evidência: Vídeo curto do teste de pinos

### Fase 5 · Firmware completo (28–29/12)

1. cd firmware/01_h2vsense → idf.py set-target esp32s3 → idf.py build flash monitor -p COMx.
2. Conferir leituras de H2 (ppm), temperatura, pressão e umidade no OLED e no monitor.
3. Deixar 30 min rodando em ar limpo e salvar o log do monitor como linha de base.
4. Wi-Fi e MQTT ficam desligados em dezembro.

Evidência: Vídeo do OLED; log de 30 min (linha de base)

### Fase 6 · Evidências e repositório (Até 30/12)

1. Copiar fotos e logs para docs/evidencias/2026-12/ (sem a nota fiscal).
2. Marcar o REGISTRO_DE_EVIDENCIAS.md, commit, push e tag v0.2-dez-2026.
3. Me mandar 2 ou 3 fotos para eu colocar no relatório de dezembro.

Evidência: Commit e tag no GitHub; relatório com fotos

## O que fica para 2027

| Mês | O que montar ou fazer |
|---|---|
| Jan/2027 | Wi-Fi e MQTT com TLS na AWS IoT Core (menuconfig); unidade de demonstração ES3C28P com o TCA9548A, recebendo os dados da bancada por MQTT; coleta de dados da bancada para o TinyML; esquemático e layout no KiCad, BOM, Gerber e pedido da placa já montada pela fábrica (PCBA). |
| Fev/2027 | Montagem da PCB industrial que chega da fábrica (só encaixar módulos e cabos); calibração do MQ-8 em câmara com gás padrão no IFCE, com sensor comercial de referência; dashboard na nuvem e alertas. |
| Mar/2027 | Testes de estresse elétrico e de temperatura com laudo; 2ª unidade montada com a placa reserva; instalação do piloto na empresa parceira. |
