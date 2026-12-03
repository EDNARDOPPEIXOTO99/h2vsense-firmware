#!/usr/bin/env bash
# Cria rótulos, marcos e issues do plano. Requer GitHub CLI (gh) autenticado, executado dentro do repositório clonado.
set -euo pipefail

gh label create tecnico --color 1D76DB --description "Desenvolvimento técnico" 2>/dev/null || true
gh label create startupce --color 5319E7 --description "Atividade do Programa StartupCE" 2>/dev/null || true

gh api repos/:owner/:repo/milestones -f title="M1 – Nov/2026: Integração e validação do protótipo" -f due_on="2026-12-05T02:59:59Z" -f description="Relatório mensal até 05/12/2026" >/dev/null
gh issue create --title "Integrar MQ-8, BMP280 e AHT10 via I2C no ESP32-S3" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label tecnico >/dev/null
gh issue create --title "Validar leitura em tempo real e calibrar em bancada" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label tecnico >/dev/null
gh issue create --title "Documentar arquitetura física e de circuito (TRL 5 → 6)" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label tecnico >/dev/null
gh issue create --title "Estruturar e versionar o repositório novo (Mapa do Plano, etapa 5)" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label tecnico >/dev/null
gh issue create --title "Workshop 1: ICP, Canvas de Proposta de Valor e precificação" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label startupce >/dev/null
gh issue create --title "Mapeamento T0 e relatório mensal de novembro" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label startupce >/dev/null
gh issue create --title "StartupCE Conecta II: Mapa do Plano (30/11)" --body "Marco: M1 – Nov/2026: Integração e validação do protótipo" --milestone "M1 – Nov/2026: Integração e validação do protótipo" --label startupce >/dev/null

gh api repos/:owner/:repo/milestones -f title="M2 – Dez/2026: Firmware TinyML e conectividade IoT" -f due_on="2027-01-05T02:59:59Z" -f description="Relatório mensal até 05/01/2027" >/dev/null
gh issue create --title "Retreinar e otimizar o modelo TinyML" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label tecnico >/dev/null
gh issue create --title "Inferência on-device com resposta < 200 ms" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label tecnico >/dev/null
gh issue create --title "MQTT sobre TLS e OTA" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label tecnico >/dev/null
gh issue create --title "Redesenho da PCB industrial: esquemático, layout e BOM (etapa 1)" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label tecnico >/dev/null
gh issue create --title "Calibração do MQ-8 em câmara controlada (etapa 2)" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label tecnico >/dev/null
gh issue create --title "Workshop 2: funil, playbook comercial e contas-alvo" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label startupce >/dev/null
gh issue create --title "Mentoria temática de tecnologia (14/12, 10h)" --body "Marco: M2 – Dez/2026: Firmware TinyML e conectividade IoT" --milestone "M2 – Dez/2026: Firmware TinyML e conectividade IoT" --label startupce >/dev/null

gh api repos/:owner/:repo/milestones -f title="M3 – Jan/2027: Dashboard cloud e API REST" -f due_on="2027-02-05T02:59:59Z" -f description="Relatório mensal até 05/02/2027" >/dev/null
gh issue create --title "API REST e dashboard na nuvem (AWS)" --body "Marco: M3 – Jan/2027: Dashboard cloud e API REST" --milestone "M3 – Jan/2027: Dashboard cloud e API REST" --label tecnico >/dev/null
gh issue create --title "Alertas 24/7 e autenticação HMAC-SHA256" --body "Marco: M3 – Jan/2027: Dashboard cloud e API REST" --milestone "M3 – Jan/2027: Dashboard cloud e API REST" --label tecnico >/dev/null
gh issue create --title "Testes de estresse e segurança" --body "Marco: M3 – Jan/2027: Dashboard cloud e API REST" --milestone "M3 – Jan/2027: Dashboard cloud e API REST" --label tecnico >/dev/null
gh issue create --title "Montagem da PCB industrial e testes IEC 60068-2 (etapa 4)" --body "Marco: M3 – Jan/2027: Dashboard cloud e API REST" --milestone "M3 – Jan/2027: Dashboard cloud e API REST" --label tecnico >/dev/null
gh issue create --title "Workshop 3: diagnóstico jurídico e LGPD" --body "Marco: M3 – Jan/2027: Dashboard cloud e API REST" --milestone "M3 – Jan/2027: Dashboard cloud e API REST" --label startupce >/dev/null

gh api repos/:owner/:repo/milestones -f title="M4 – Fev/2027: Instalação e piloto de campo" -f due_on="2027-03-05T02:59:59Z" -f description="Relatório mensal até 05/03/2027" >/dev/null
gh issue create --title "Instalar unidades no Hub Pecém e/ou IFCE H2Lab" --body "Marco: M4 – Fev/2027: Instalação e piloto de campo" --milestone "M4 – Fev/2027: Instalação e piloto de campo" --label tecnico >/dev/null
gh issue create --title "Coleta contínua por no mínimo 30 dias" --body "Marco: M4 – Fev/2027: Instalação e piloto de campo" --milestone "M4 – Fev/2027: Instalação e piloto de campo" --label tecnico >/dev/null
gh issue create --title "Fechar etapas 1 a 4: Gerber, relatório de calibração, logs TinyML e laudo de testes" --body "Marco: M4 – Fev/2027: Instalação e piloto de campo" --milestone "M4 – Fev/2027: Instalação e piloto de campo" --label tecnico >/dev/null
gh issue create --title "Workshop 4: OKRs e painel de indicadores" --body "Marco: M4 – Fev/2027: Instalação e piloto de campo" --milestone "M4 – Fev/2027: Instalação e piloto de campo" --label startupce >/dev/null

gh api repos/:owner/:repo/milestones -f title="M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" -f due_on="2027-04-05T02:59:59Z" -f description="Relatório mensal até 05/04/2027" >/dev/null
gh issue create --title "Relatório técnico da PoC (precisão e falsos positivos)" --body "Marco: M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --milestone "M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --label tecnico >/dev/null
gh issue create --title "Consulta técnica sobre certificação Inmetro Ex" --body "Marco: M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --milestone "M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --label tecnico >/dev/null
gh issue create --title "Projeto mecânico do encapsulamento Ex (IP66)" --body "Marco: M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --milestone "M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --label tecnico >/dev/null
gh issue create --title "Estruturar a primeira PoC paga" --body "Marco: M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --milestone "M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --label tecnico >/dev/null
gh issue create --title "Workshop 5: plano de captação" --body "Marco: M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --milestone "M5 – Mar/2027: Relatórios de desempenho e Inmetro Ex" --label startupce >/dev/null

gh api repos/:owner/:repo/milestones -f title="M6 – Abr/2027: Validação comercial e encerramento" -f due_on="2027-05-05T02:59:59Z" -f description="Relatório mensal até 05/05/2027" >/dev/null
gh issue create --title "Consolidar resultados e métricas" --body "Marco: M6 – Abr/2027: Validação comercial e encerramento" --milestone "M6 – Abr/2027: Validação comercial e encerramento" --label tecnico >/dev/null
gh issue create --title "Vídeo do protótipo e pitch no YouTube; mapa do caderno consolidado (etapa 6)" --body "Marco: M6 – Abr/2027: Validação comercial e encerramento" --milestone "M6 – Abr/2027: Validação comercial e encerramento" --label tecnico >/dev/null
gh issue create --title "Proposta FINEP Tecnova" --body "Marco: M6 – Abr/2027: Validação comercial e encerramento" --milestone "M6 – Abr/2027: Validação comercial e encerramento" --label tecnico >/dev/null
gh issue create --title "Relatório final e prestação de contas da bolsa" --body "Marco: M6 – Abr/2027: Validação comercial e encerramento" --milestone "M6 – Abr/2027: Validação comercial e encerramento" --label tecnico >/dev/null
gh issue create --title "Workshop 6: pitch, Mapeamento T1 e Demo Day" --body "Marco: M6 – Abr/2027: Validação comercial e encerramento" --milestone "M6 – Abr/2027: Validação comercial e encerramento" --label startupce >/dev/null

echo "Marcos e issues criados."
