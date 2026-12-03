# H2VSENSE Firmware

Firmware e hardware do H2VSENSE: detecção preditiva multivariável de vazamentos de hidrogênio verde na borda (ESP32-S3, ESP-IDF, FreeRTOS, TinyML, MQTT/TLS). Continuação do protótipo EmbarcaTech (TRL 5 → 6) no Programa StartupCE 2026/2027.

**Peixoto Energy H2VSENSE Inova Simples (I.S.)** · CNPJ 66.531.806/0001-14 · Fortaleza/CE

## Origem do projeto

Este repositório é a continuação do protótipo acadêmico desenvolvido na Residência Profissional em Software Embarcado (EmbarcaTech / IFCE Campus Fortaleza):

- Repositório de origem (BitDogLab / RP2040): https://github.com/EDNARDOPPEIXOTO99/H2VSENSE
- Simulação (Wokwi): https://wokwi.com/projects/432119085659150337

O repositório de origem permanece como registro acadêmico (**TRL 5**) e não recebe novas funcionalidades. Todo o desenvolvimento a partir de **03/11/2026** acontece aqui (**TRL 5 → TRL 6**), no âmbito da Bolsa de Inovação Tecnológica do Programa StartupCE 2026/2027 (Edital Sebrae/CE e FUNCAP nº 10/2026), vigência 03/11/2026 a 30/04/2027.

## Hardware alvo

| Item | Detalhe |
|---|---|
| MCU | ESP32-S3-DevKitC-1 (N16R8) |
| Gás | MQ-8 (hidrogênio), leitura analógica via ADS1115 |
| Ambiente | BMP280 (pressão), AHT10/AHT20 (temperatura e umidade) |
| Interface e atuadores | OLED SSD1306, LED RGB, buzzer, botão, relé (bancada) |
| Mapa de pinos | [`hardware/MAPA_DE_PINOS.md`](hardware/MAPA_DE_PINOS.md) |

## Software

ESP-IDF 5.3 ou superior (C), FreeRTOS, TinyML embarcado, MQTT sobre TLS, OTA e autenticação de mensagens com HMAC-SHA256 (metas do plano).

## Roadmap (Plano de Atividades v4 e Mapa do Plano)

| Marco | Mês | Foco técnico |
|---|---|---|
| M1 | Nov/2026 | Integração de sensores no ESP32-S3, repositório novo, início da PCB industrial e da calibração |
| M2 | Dez/2026 | PCB industrial, calibração do MQ-8 em câmara, firmware TinyML (< 200 ms), MQTT/TLS, OTA |
| M3 | Jan/2027 | API REST, dashboard na nuvem, alertas 24/7, HMAC-SHA256, testes de bancada (IEC 60068-2) |
| M4 | Fev/2027 | Hardware industrial aprovado; piloto de campo (Hub Pecém e/ou IFCE H2Lab), coleta de 30 dias |
| M5 | Mar/2027 | Relatório da PoC, encapsulamento e dossiê Inmetro Ex, PoC paga |
| M6 | Abr/2027 | Resultados, vídeo do protótipo e pitch (YouTube), proposta FINEP Tecnova, relatório final |

Detalhes em [`docs/PLANO_E_MARCOS.md`](docs/PLANO_E_MARCOS.md). Mapa do Plano (StartupCE Conecta II, 30/11/2026) em [`docs/startupce/conecta-ii_mapa-do-plano.md`](docs/startupce/conecta-ii_mapa-do-plano.md). Estado do porte em [`docs/STATUS_DA_PORTABILIDADE.md`](docs/STATUS_DA_PORTABILIDADE.md).

## Estrutura

```
firmware/00_teste_pinos/   teste de bancada: LEDs, buzzer, relé, botão e varredura I2C
firmware/01_h2vsense/      firmware principal (porte do protótipo RP2040 para ESP-IDF), etapa 1
hardware/                  mapa de pinos, esquemas e lista de materiais
docs/                      plano, marcos, guia de portabilidade e material do StartupCE
docs/evidencias/           registro mensal de evidências (fotos, logs, prints)
scripts/                   criação dos marcos e das issues no GitHub
```

## Segurança e segredos

Não versionar senhas de Wi-Fi, credenciais MQTT, chaves HMAC ou certificados. Usar `sdkconfig.defaults.local` (ignorado pelo Git) e variáveis de ambiente.

## Aviso de segurança

Relés e chaves comutam faísca. Em ambientes com hidrogênio, a eletrônica de comutação deve ficar **fora da área classificada**. O relé deste repositório é de uso em bancada.

## Licença

Todos os direitos reservados, Peixoto Energy H2VSENSE I.S. (definir licença antes de tornar o repositório público).
