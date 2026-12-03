# Workshop 1: cliente ideal, proposta de valor e precificação (23/11/2026)

Entregáveis pedidos pelo programa: perfil de cliente ideal (ICP), Canvas de Proposta de Valor e modelo de precificação.
Versão final: Caderno da Startup enviado na plataforma Inovenow. Aqui fica a cópia de trabalho, com hipóteses a validar nas conversas com clientes.

## 1. Perfil de cliente ideal (ICP)
- Segmento e porte das empresas: plantas-piloto e miniplantas de hidrogênio verde em fase de comissionamento; primeiro alvo, as 6 miniplantas do H2Lab (SDE-CE, ENBPar e Itaipu Parquetec, com IFCE, UECE e UFC).
- Quem decide a compra e quem usa: coordenação técnica e de segurança da planta decide; operadores e técnicos de laboratório usam.
- Dor principal: vazamento de H2 não detectado a tempo, com risco à segurança, perda de produto e parada da operação; sensores convencionais de limiar fixo geram falsos alarmes.
- Gatilho de compra: comissionamento da planta, recomendações de segurança da ANP e auditorias (sem afirmar que a ANP exige o produto).
- Onde encontrar esses clientes: H2Lab, Hub de Hidrogênio Verde do Pecém e laboratórios de universidades no Ceará.
- Situação: ainda não temos clientes; as estimativas serão confirmadas nas conversas ao longo da jornada.

## 2. Canvas de Proposta de Valor
- Tarefas do cliente: monitorar continuamente a planta, cumprir requisitos de segurança e registrar evidências para auditoria.
- Dores: falsos alarmes, detecção tardia, falta de histórico de dados e custo de equipamento importado.
- Ganhos esperados: alerta preditivo antes do limite inferior de explosividade, dados auditáveis e painel em nuvem.
- Produtos e serviços: H2VSENSE (ESP32-S3, MQ-8 com BMP280 e AHT10, TinyML na borda, MQTT/TLS, HMAC-SHA256, OTA) e plataforma em nuvem.
- Como aliviamos as dores: fusão multivariável reduz falsos positivos; inferência on-device funciona sem conectividade.
- Como criamos ganhos: alertas 24/7, relatórios de evidência e suporte local no Ceará.

## 3. Modelo de precificação
- Formato: HaaS + SaaS (hardware como serviço com assinatura da plataforma) e PoC paga.
- Custos que entram na conta: hardware, calibração, certificação Inmetro Ex (pós-projeto), nuvem e suporte.
- Referência de preço: R$ 6.900/mês por planta + R$ 9.000 de implantação.
- Hipótese para a primeira PoC paga: piloto de 90 dias a R$ 4.900/mês, com início previsto em abril/2027 (a confirmar com o cliente).
