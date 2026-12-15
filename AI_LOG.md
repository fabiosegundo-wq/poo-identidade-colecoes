# Rastreabilidade de IA

Se não utilizou IA, declare explicitamente. Caso tenha utilizado, preencha para cada incremento:

| Pedido ao agente | Sugestão aceita/rejeitada | Minha justificativa técnica | Como conferi |
|---|---|---|---|
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 01: completar `inserir` e `buscar` em C++ e Python | Aceita: C++ com `itens_.emplace(id, item).second` e `find` devolvendo `&it->second` ou `nullptr`; Python com `if id in self._itens` antes de atribuir e `self._itens.get(id)` | `emplace` não substitui uma chave existente; `operator[]` e a atribuição direta em Python sobrescreveriam a duplicata ou criariam entrada na busca | `make test ETAPA=01` (C++ e Python) e `make run` mostrando `Duplicada: false` e `Preservada: 12 %` |
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 01: preencher a etapa 01 de `docs/decisoes.md` | Aceita, conferida contra a saída real | As respostas usam a saída de `make run` e os nomes dos testes | Comparação com a saída local e com `include/identidade.hpp` |
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 02: completar `remover` e `ultimas` em C++ e Python | Aceita: `itens_.erase(id) == 1`; em Python `in` antes de `del`; `ultimas` com `min(limite, tamanho)` e cópia do fim em C++, e fatia `[-limite:]` com o zero tratado à parte em Python | `erase` por chave informa quantas entradas apagou; limitar antes de subtrair evita estouro de `size_t`; `[-0:]` devolveria tudo | `make test ETAPA=02`, `make run` (`Recentes: 2`, 12 % e 15 %) e uma cópia descartável sem o `if limite == 0`, que falhou só no Python em `ultimas(0)` |
| 15/12/2026, Claude Code (Claude Opus 5.5), etapa 02: preencher a etapa 02 de `docs/decisoes.md` | Aceita, conferida contra a saída real | Inclui a alternativa rejeitada (eliminar repetições) e o diagnóstico do `[-0:]` | Comparação com os testes de `tests/contrato.py` e com `docs/contrato.md` |

Não envie código que não consiga explicar. Em avaliação, prepare-se para defender uma comparação, uma regra de duplicata e uma decisão sobre memória.
