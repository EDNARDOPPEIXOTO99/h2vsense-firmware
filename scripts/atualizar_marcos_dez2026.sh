#!/usr/bin/env bash
# Revisão do cronograma (20/12/2026): move issues de hardware para os marcos novos.
set -euo pipefail
mover() { # $1 = trecho do título, $2 = marco de destino
  n=$(gh issue list --state open --search "in:title \"$1\"" --json number -q '.[0].number')
  if [ -n "$n" ]; then gh issue edit "$n" --milestone "$2" >/dev/null && echo "#$n -> $2"; else echo "não achei: $1"; fi
}
M3="M3 – Jan/2027: Dashboard cloud e API REST"
M4="M4 – Fev/2027: Instalação e piloto de campo"
M5="M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex"
mover "Redesenho da PCB industrial" "$M3"
mover "Retreinar e otimizar o modelo TinyML" "$M3"
mover "MQTT sobre TLS e OTA" "$M3"
mover "Calibração do MQ-8 em câmara controlada" "$M4"
mover "API REST e dashboard" "$M4"
mover "Alertas 24/7" "$M4"
mover "Montagem da PCB industrial e testes IEC 60068-2" "$M5"
mover "Testes de estresse e segurança" "$M5"
mover "Fechar etapas 1 a 4" "$M5"
mover "Instalar unidades no Hub Pecém" "$M5"
gh issue comment "$(gh issue list --state all --search 'in:title "Workshop 2"' --json number -q '.[0].number')" --body "Feito em 14/12/2026. Entregáveis: kit preenchido e playbook (docs/startupce/workshop-2_inside-sales_playbook.md)." && gh issue close "$(gh issue list --state open --search 'in:title "Workshop 2"' --json number -q '.[0].number')" || true
echo "Pronto."
