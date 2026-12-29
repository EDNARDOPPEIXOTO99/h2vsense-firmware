# H2VSENSE Firmware

Firmware e hardware do H2VSENSE: detecção preditiva multivariável de vazamentos de hidrogênio verde na borda (ESP32-S3, ESP-IDF, FreeRTOS, TinyML, MQTT/TLS). Continuação do protótipo EmbarcaTech (TRL 5 → 6) no Programa StartupCE 2026/2027.

**Peixoto Energy H2VSENSE Inova Simples (I.S.)** · CNPJ 66.531.806/0001-14 · Fortaleza/CE

## Origem do projeto

Este repositório é a continuação do protótipo acadêmico desenvolvido na Residência Profissional em Software Embarcado (EmbarcaTech / IFCE Campus Fortaleza):

- Repositório de origem (BitDogLab / RP2040): https://github.com/EDNARDOPPEIXOTO99/H2VSENSE
- Simulação (Wokwi): https://wokwi.com/projects/432119085659150337

O repositório de origem permanece como registro acadêmico (**TRL 5**) e não recebe novas funcionalidades. Todo o desenvolvimento a partir de **03/11/2026** acontece aqui (**TRL 5 → TRL 6**), no âmbito da Bolsa de Inovação Tecnológica do Programa StartupCE 2026/2027 (Edital Sebrae/CE e FUNCAP nº 10/2026), vigência 03/11/2026 a 30/04/2027.

## Status atual (29/12/2026)

Componentes da bancada comprados em 12/12/2026 (NF-e 33176, 21 itens) e retirados em 15/12/2026. A montagem é feita por fases, conforme [`hardware/MONTAGEM_POR_FASES.md`](hardware/MONTAGEM_POR_FASES.md). Cada fase tem uma issue no marco M2, e as evidências ficam em [`docs/evidencias/2026-12/`](docs/evidencias/2026-12/).

| Fase | Issue | Resultado | Data |
|---|---|---|---|
| 0 · Conferência dos componentes | #34 | 21 itens da NF conferidos | 22/12/2026 ✅ |
| 1 · Boot do ESP32-S3 | #35 | ESP-IDF v5.3.1, chip rev v0.2, PSRAM 8 MB, porta CH343 | 24/12/2026 ✅ |
| 2 · Barramento I2C | #36 | OLED 0x3C, AHT10 0x38, BMP280 0x76 | 24/12/2026 ✅ |
| 3 · ADS1115 e MQ-8 | #37 | ADS1115 0x48; MQ-8 no 5 V com divisor 10 kΩ / 20 kΩ | 26/12/2026 ✅ |
| 4 · LED RGB, buzzer, relé e botões | #38 | Todos acionando; botões com nível ativo alto (`BTN_ACTIVE_LEVEL=1`) | 28/12/2026 ✅ |
| 5 · Firmware completo e linha de base | #39 | `01_h2vsense` com os 4 sensores (ok=0x7): T ≈ 30 °C, UR ≈ 60 %, P ≈ 990 hPa; OLED, alarme manual e silenciar ok; linha de base de 30 min em ar limpo | 28–29/12/2026 ✅ |
| 6 · Evidências e tag `v0.2-dez-2026` | #40 | Fotos da bancada, registro de evidências e relatório de dezembro | 29/12/2026 ✅ |

Bancada concluída em 29/12/2026 (fotos em [`docs/evidencias/2026-12/fase6_bancada/`](docs/evidencias/2026-12/fase6_bancada/)). A linha de base de dezembro é preliminar (MQ-8 com poucas horas de pré-aquecimento). O valor de H₂ no OLED é uma **estimativa**: o R0 é medido no boot em ar limpo e a curva ainda é provisória, por isso o ar limpo aparece perto de 100 ppm (Rs/R0 ≈ 1,0). Os limites de alarme (500, 1.000 e 2.000 ppm) não são atingidos em ar limpo. O R0 deve ser medido com o MQ-8 já aquecido: medido a frio, a estimativa sobe conforme o sensor aquece (item de janeiro/2027). A calibração com gás padrão está prevista para fevereiro/2027, no IFCE.

## Hardware alvo

| Item | Detalhe |
|---|---|
| MCU | ESP32-S3-DevKitC-1 (N16R8) com antena externa 2,4 GHz (IPEX) |
| Gás | MQ-8 (hidrogênio), leitura analógica via ADS1115 (16 bits) com divisor de tensão |
| Ambiente | BMP280 (pressão), AHT10 (temperatura e umidade) |
| Interface e atuadores | OLED SSD1306, LED RGB, buzzer, 2 botões, relé (só bancada) |
| Barramento I2C | GPIO 8 (SDA) e GPIO 9 (SCL): OLED 0x3C, BMP280 0x76, AHT10 0x38, ADS1115 0x48 |
| Unidade de demonstração | ESP32-S3 com display 2,8" touch e multiplexador I2C TCA9548A (jan/2027) |
| Mapa de pinos | [`hardware/MAPA_DE_PINOS.md`](hardware/MAPA_DE_PINOS.md) |
| Esquemático e conexões | [`hardware/ESQUEMATICO_BANCADA.pdf`](hardware/ESQUEMATICO_BANCADA.pdf), [`hardware/MONTAGEM_E_CONEXOES_BANCADA.pdf`](hardware/MONTAGEM_E_CONEXOES_BANCADA.pdf) |

## Software

ESP-IDF 5.3 ou superior (C), FreeRTOS, TinyML embarcado, MQTT sobre TLS (AWS IoT Core), OTA e autenticação de mensagens com HMAC-SHA256 (metas do plano).

```
cd firmware/00_teste_pinos        # ou firmware/01_h2vsense
idf.py set-target esp32s3
idf.py build flash monitor -p COMx
```

No Windows, use o terminal **ESP-IDF 5.3 CMD** (menu Iniciar) ou carregue o ambiente no terminal do VS Code com um `idf_env.bat` local (ignorado pelo Git). Para sair do monitor serial: `Ctrl+T` e depois `Ctrl+X`.

## Roadmap (Plano de Atividades v6 e Anexo II revisado em 20/12/2026)

| Marco | Mês | Foco técnico |
|---|---|---|
| M1 | Nov/2026 | Integração de sensores no ESP32-S3, repositório novo, mapa de pinos |
| M2 | Dez/2026 | Componentes comprados e conferidos; bancada montada e testada; esquemático de bancada |
| M3 | Jan/2027 | Esquemático, layout, BOM e Gerber da PCB industrial; pedido PCBA; MQTT/TLS na AWS; dados de bancada para o TinyML |
| M4 | Fev/2027 | PCB industrial montada; calibração do MQ-8 no IFCE; API REST, dashboard, alertas e HMAC |
| M5 | Mar/2027 | Testes de estresse e laudo; instalação do piloto na empresa parceira; encapsulamento e dossiê Inmetro Ex |
| M6 | Abr/2027 | Fim da coleta de 30 dias e relatório da PoC; vídeo e pitch (YouTube); FINEP Tecnova; relatório final |

Detalhes em [`docs/PLANO_E_MARCOS.md`](docs/PLANO_E_MARCOS.md). Mapa do Plano (StartupCE Conecta II, 30/11/2026) em [`docs/startupce/conecta-ii_mapa-do-plano.md`](docs/startupce/conecta-ii_mapa-do-plano.md). Estado do porte em [`docs/STATUS_DA_PORTABILIDADE.md`](docs/STATUS_DA_PORTABILIDADE.md). Registro mensal em [`docs/evidencias/REGISTRO_DE_EVIDENCIAS.md`](docs/evidencias/REGISTRO_DE_EVIDENCIAS.md).

## Estrutura

```
firmware/00_teste_pinos/   teste de bancada: LEDs, buzzer, relé, botões e varredura I2C
firmware/01_h2vsense/      firmware principal (porte do protótipo RP2040 para ESP-IDF), etapa 1
hardware/                  mapa de pinos, esquemático, guia de montagem por fases
docs/                      plano, marcos, guia de portabilidade e material do StartupCE
docs/evidencias/           registro mensal de evidências (fotos, logs, prints), uma pasta por fase
scripts/                   criação dos marcos e das issues no GitHub
```

## Segurança e segredos

Não versionar senhas de Wi-Fi, credenciais MQTT, chaves HMAC ou certificados. Usar `sdkconfig.defaults.local` (ignorado pelo Git) e variáveis de ambiente. Notas fiscais e documentos com endereço ou telefone não entram no repositório.

## Aviso de segurança

Relés e chaves comutam faísca. Em ambientes com hidrogênio, a eletrônica de comutação deve ficar **fora da área classificada**. O relé deste repositório é de uso em bancada. Testes do MQ-8 com gás só em câmara controlada no laboratório, nunca com isqueiro ou gás de cozinha.

## Licença

Todos os direitos reservados, Peixoto Energy H2VSENSE I.S. (definir licença antes de tornar o repositório público).
