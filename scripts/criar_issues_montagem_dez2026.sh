#!/usr/bin/env bash
# Cria uma issue por fase da montagem da bancada (marco M2 – Dez/2026).
# Uso (no terminal, na raiz do repositório): bash scripts/criar_issues_montagem_dez2026.sh
set -euo pipefail

M2=$(gh api "repos/{owner}/{repo}/milestones?state=all" --jq '.[] | select(.title | startswith("M2")) | .title' | head -n1)
if [ -z "$M2" ]; then echo "Marco M2 não encontrado. Rode antes scripts/criar_marcos.sh."; exit 1; fi
echo "Marco: $M2"

gh label create hardware  --color 0E8A16 --description "Montagem e testes de bancada" --force >/dev/null
gh label create evidencia --color 5319E7 --description "Gera evidência para o relatório mensal" --force >/dev/null

criar() { # $1 = título, $2 = corpo
  if [ -n "$(gh issue list --state all --search "in:title \"$1\"" --json number -q '.[0].number')" ]; then
    echo "já existe: $1"; return
  fi
  gh issue create --title "$1" --body "$2" --milestone "$M2" --label hardware --label evidencia
}

criar "Fase 0: conferência dos componentes da NF-e 33176" "Guia: \`hardware/MONTAGEM_POR_FASES.md\` (Fase 0).

- [x] 21 itens da nota conferidos (22/12/2026)
- [ ] Fotos do conjunto em \`docs/evidencias/2026-12/fase0_conferencia/\` (sem a nota fiscal)
- [ ] As 2 placas ESP32-S3 aparecem como porta COM no Windows"

criar "Fase 1: boot do ESP32-S3 com o 00_teste_pinos" "- [ ] DevKit na placa de expansão, antena ligada antes do USB
- [ ] \`idf.py set-target esp32s3\` e \`idf.py build flash monitor -p COMx\` em \`firmware/00_teste_pinos\`
- [ ] Print do log de boot em \`docs/evidencias/2026-12/fase1_boot/\`"

criar "Fase 2: barramento I2C com OLED, BMP280 e AHT10" "- [ ] OLED em 3V3/GND/GPIO 8 (SDA)/GPIO 9 (SCL): varredura mostra 0x3C
- [ ] BMP280 (0x76) e AHT10 (0x38) em paralelo no mesmo barramento
- [ ] Foto da protoboard e print da varredura em \`docs/evidencias/2026-12/fase2_i2c/\`"

criar "Fase 3: ADS1115 e MQ-8 com divisor de tensão" "- [ ] ADS1115 com ADDR no GND: varredura mostra 0x48
- [ ] Divisor: AO do MQ-8 → 10 kΩ → A0 do ADS1115; nó → 2 × 10 kΩ → GND
- [ ] MQ-8 no 5V; pré-aquecimento de cerca de 24 h
- [ ] Foto do divisor e print com os 4 endereços em \`docs/evidencias/2026-12/fase3_mq8_ads1115/\`"

criar "Fase 4: LED RGB, buzzer, relé e botões" "- [ ] LED RGB: R GPIO 6, G GPIO 7, B GPIO 15
- [ ] Buzzer GPIO 5; relé IN GPIO 4 (sem carga nos bornes)
- [ ] Botões GPIO 16 (silenciar) e GPIO 18 (alarme manual); anotar o nível lógico ao apertar
- [ ] Vídeo curto do teste em \`docs/evidencias/2026-12/fase4_alertas/\`"

criar "Fase 5: firmware 01_h2vsense e linha de base de 30 min" "- [ ] Build e flash de \`firmware/01_h2vsense\`
- [ ] H2 (ppm), temperatura, pressão e umidade no OLED e no monitor serial
- [ ] Log de 30 min em ar limpo salvo como linha de base
- [ ] Vídeo do OLED e log em \`docs/evidencias/2026-12/fase5_firmware/\`"

criar "Fase 6: evidências de dezembro e tag v0.2-dez-2026" "- [ ] Atualizar \`docs/evidencias/REGISTRO_DE_EVIDENCIAS.md\`
- [ ] Commit, push e tag \`v0.2-dez-2026\`
- [ ] Fotos no relatório de acompanhamento de dezembro (até 30/12/2026)"

echo "Pronto. Veja em: gh issue list --milestone \"$M2\""
