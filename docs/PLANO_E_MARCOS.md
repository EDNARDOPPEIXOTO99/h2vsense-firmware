# Plano de Atividades e marcos

Fonte: Plano de Atividades do Bolsista v6 (20/12/2026), Anexo II com quadros 1 a 3 revisados em 20/12/2026 (após o acompanhamento do plano de 16/12/2026) e Mapa do Plano do StartupCE Conecta II (vigência 03/11/2026 a 30/04/2027, regime parcial de 20 h semanais).
Cada marco corresponde a um mês e fecha com o relatório mensal enviado à Inovenow até o dia 5 do mês seguinte.

| Marco | Entrega ao programa | Workshop do mês | Relatório até |
|---|---|---|---|
| M1 Nov/2026 | Sensores no ESP32-S3, repositório novo, início da PCB industrial e da calibração | W1 (23/11): ICP, Canvas de Proposta de Valor, precificação | 05/12/2026 |
| M2 Dez/2026 | Componentes comprados (NF-e 33176) e recebidos (15/12); bancada montada e testada; esquemático de bancada | W2 (14/12): funil, playbook comercial, contas-alvo; mentoria de tecnologia (12/12); acompanhamento (16/12) | 05/01/2027 (evidências até 30/12/2026) |
| M3 Jan/2027 | Esquemático, layout, BOM e Gerber da PCB; pedido PCBA; MQTT/TLS na AWS; dados de bancada para o TinyML | W3 (18/01): diagnóstico jurídico e LGPD; mentoria de modelagem de negócio (16/01, 11h) | 05/02/2027 |
| M4 Fev/2027 | PCB industrial montada; calibração do MQ-8 no IFCE; API REST, dashboard, alertas e HMAC; protocolo TRL 6 aprovado com a empresa parceira | W4 (22/02): OKRs e painel de indicadores | 05/03/2027 |
| M5 Mar/2027 | Testes de estresse e laudo (fim da Etapa 1); instalação do piloto na empresa parceira; encapsulamento e dossiê Inmetro Ex | W5 (22/03): plano de captação | 05/04/2027 |
| M6 Abr/2027 | Fim da coleta de 30 dias e relatório da PoC assinado pelo parceiro; vídeo e pitch no YouTube; FINEP Tecnova; relatório final | W6 (05/04): pitch; Demo Day no fim de abril | 05/05/2027 |

Outros compromissos: Mapeamento T0 (novembro), T1 (abril), StartupCE Conecta II (30/11, Fortaleza) e frequência mínima de 75% (Edital item 8.5, I).

## Mapa do Plano (Conecta II, 30/11/2026)

Objetivo (item 1.2 do Anexo II): avançar o H2VSENSE do TRL 5 para o TRL 6 por meio de encapsulamento Ex, testes de campo no Hub de Hidrogênio Verde do Pecém (CE) e primeiras PoCs industriais pagas.

| Etapa | Entrega | Evidência | Período |
|---|---|---|---|
| 1 | Protótipo da PCB industrial montado | Arquivos Gerber, BOM e fotos da placa | Nov/2026 a Fev/2027 |
| 2 | Sensor MQ-8 calibrado em câmara controlada | Relatório de calibração e curvas de leitura | Nov/2026 a Mar/2027 |
| 3 | Firmware com modelo TinyML embarcado | Código-fonte no repositório e logs de inferência | Nov/2026 a Mar/2027 |
| 4 | Hardware aprovado nos testes de bancada | Laudo/planilha de testes térmicos e elétricos | Dez/2026 a Mar/2027 |
| 5 | Repositório estruturado e versionado | Link do repositório novo | Nov/2026 a Abr/2027 |
| 6 | Vídeo do protótipo e pitch; mapa do caderno consolidado | Link do vídeo no YouTube e foto do mapa | Nov/2026 a Abr/2027 |

Revisão de 20/12/2026: os componentes chegaram em 15/12/2026 e a montagem começou em 21/12/2026, por isso as etapas 2 a 4 terminam em março/2027 e o piloto de campo (antes previsto para o H2Lab, cujo edital foi adiado para 2027) passa para março e abril/2027 com empresa parceira.

Detalhes, risco principal e apoio em [`startupce/conecta-ii_mapa-do-plano.md`](startupce/conecta-ii_mapa-do-plano.md).

## Fluxo de trabalho

1. Cada item do plano vira uma issue ligada ao marco do mês (ver `scripts/criar_marcos.sh`).
2. Commits pequenos e descritivos, com a issue no texto (`#12`).
3. Ao fechar o mês: registrar as evidências em `docs/evidencias/REGISTRO_DE_EVIDENCIAS.md` e criar a tag (`v0.1-nov-2026`, `v0.2-dez-2026` e assim por diante).
4. Enviar o relatório mensal pela plataforma Inovenow.
