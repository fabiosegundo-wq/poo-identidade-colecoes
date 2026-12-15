# Rastreabilidade de IA

Se não utilizou IA, declare explicitamente. Caso tenha utilizado, preencha para cada incremento:

| Pedido ao agente | Sugestão aceita/rejeitada | Minha justificativa técnica | Como conferi |
|---|---|---|---|
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 01: completar `inserir` e `buscar` em C++ e Python | Aceita: C++ com `itens_.emplace(id, item).second` e `find` devolvendo `&it->second` ou `nullptr`; Python com `if id in self._itens` antes de atribuir e `self._itens.get(id)` | `emplace` não substitui uma chave existente; `operator[]` e a atribuição direta em Python sobrescreveriam a duplicata ou criariam entrada na busca | `make test ETAPA=01` (C++ e Python) e `make run` mostrando `Duplicada: false` e `Preservada: 12 %` |
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 01: preencher a etapa 01 de `docs/decisoes.md` | Aceita, conferida contra a saída real | As respostas usam a saída de `make run` e os nomes dos testes | Comparação com a saída local e com `include/identidade.hpp` |

Não envie código que não consiga explicar. Em avaliação, prepare-se para defender uma comparação, uma regra de duplicata e uma decisão sobre memória.
