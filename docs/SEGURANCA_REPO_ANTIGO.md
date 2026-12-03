
# Segurança do repositório antigo (público)

No repositório https://github.com/EDNARDOPPEIXOTO99/H2VSENSE há segredos versionados:

- Senhas de Wi-Fi em `include/config.h` e em `src/H2VSENSE.c`.
- Chave HMAC no código (`task_mqtt.c`).

O repositório é público, então trate esses segredos como expostos.

1. **Troque as senhas** das redes Wi-Fi que aparecem no código e **gere uma chave HMAC nova** para o produto.
2. Se quiser limpar o histórico: `git filter-repo --replace-text segredos.txt` (ou BFG), depois `git push --force`. Só apagar o arquivo não basta, porque os commits antigos continuam acessíveis.
3. Alternativa mais simples: tornar o repositório antigo **privado** ou arquivá-lo.
4. No repositório novo, segredos ficam só no `menuconfig` / `sdkconfig.defaults.local` (ignorado pelo Git).
