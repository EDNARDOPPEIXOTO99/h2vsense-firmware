# Como publicar este esqueleto no GitHub

Pré-requisitos: Git e GitHub CLI (`gh auth login`) instalados.

```bash
cd h2vsense-firmware
git init -b main
git add .
git commit -m "Estrutura inicial do repositório H2VSENSE (StartupCE 2026/2027)"

gh repo create h2vsense-firmware --private --source=. --push \
  --description "Firmware e hardware do H2VSENSE: detecção preditiva multivariável de vazamentos de hidrogênio verde na borda (ESP32-S3, ESP-IDF, FreeRTOS, TinyML, MQTT/TLS). Continuação do protótipo EmbarcaTech (TRL 5 → 6) no Programa StartupCE 2026/2027."

gh repo edit --add-topic esp32-s3,esp-idf,freertos,tinyml,edge-ai,iot,mqtt,hydrogen,green-hydrogen,gas-leak-detection,embedded-systems,startup-ce

bash scripts/criar_marcos.sh
```

Depois:
1. Cole o texto de `docs/AVISO_PARA_O_REPOSITORIO_ANTIGO.md` no README do repositório antigo.
2. Teste os cálculos no computador: `bash firmware/01_h2vsense/test_host/run.sh`.
3. Firmware principal: `cd firmware/01_h2vsense && idf.py set-target esp32s3 && idf.py menuconfig` (menu H2VSENSE) `&& idf.py build flash monitor`. Wi-Fi e MQTT vêm desligados; ligue e preencha as credenciais no menuconfig.
4. Teste os pinos: `cd firmware/00_teste_pinos && idf.py set-target esp32s3 && idf.py build flash monitor`.
5. Registre as evidências em `docs/evidencias/REGISTRO_DE_EVIDENCIAS.md` e crie a tag `v0.1-nov-2026` ao fechar o mês.
