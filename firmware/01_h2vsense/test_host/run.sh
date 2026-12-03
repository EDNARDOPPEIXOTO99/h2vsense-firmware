#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
M=../main
gcc -Wall -Wextra -O1 -o /tmp/test_sensor_math test_sensor_math.c $M/sensor_math.c -lm
/tmp/test_sensor_math
gcc -Wall -Wextra -O1 -g -fsanitize=address,undefined -I$M -o /tmp/test_oled test_oled.c $M/gfx.c $M/oled_screen.c
# a tela e impressa em ASCII; use "run.sh -v" para ver
if [ "${1:-}" = "-v" ]; then /tmp/test_oled; else /tmp/test_oled | grep -E "^(ok|FALHA|TUDO|REPROVADO)"; fi
