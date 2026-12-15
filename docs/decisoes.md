# Previsões, evidências e decisões

Preencha antes e depois da execução. Explique com suas palavras; resultados de testes sozinhos não respondem às perguntas.

## Etapa 01 — reconhecer e cadastrar (até 300 palavras)

| Situação | Minha previsão antes de executar | Evidência observada e explicação |
|---|---|---|
| Duas instâncias com LT-101: identidade e igualdade | `a` e `b` são objetos distintos (identidade falsa); `alias` é o próprio `a`; `a == b` é verdadeiro porque a igualdade compara a tag | `make run`: `Mesma instancia: false \| Alias: true \| Iguais: true` (Python com `False/True`). `&a == &b` e `a is b` comparam instâncias; `==` compara o identificador do domínio |
| Inserir 12% e depois 99% com a mesma tag | primeira `true`; segunda `false`, e 12% continua guardado | `Primeira: true`, `Duplicada: false`, `Preservada: 12 %`. A chave já existia; recusar antes de atribuir preserva valor e unidade |
| Buscar outra instância da mesma tag | encontra o item de 12%, porque a busca é pela chave equivalente, não pelo objeto usado na inserção | `buscar(b)` devolve o item inserido com `a`: `Preservada: 12 %` |
| Buscar chave ausente e consultar leitura zero | ausente: `nullptr`/`None` e a quantidade não muda; leitura 0 é um valor válido encontrado | Testes `01: busca ausente nao altera quantidade` e `01: zero nao representa ausencia` passam. Ausência é indicada pelo ponteiro nulo/`None`, nunca pelo valor 0 |

1. **Os dois `second`.** O primeiro vem do retorno de `emplace`, um `std::pair<iterator, bool>`: `.second` é o `bool` que diz se houve nova entrada. O segundo vem do elemento do `map`, um `std::pair<const IdSensor, T>`: em `it->second`, `second` é o item guardado. O `std::map` é uma árvore ordenada: ele decide se duas chaves são a mesma por equivalência (`!(a < b) && !(b < a)`), por isso precisa de `operator<`. O `dict` é uma tabela de espalhamento: o `hash` escolhe onde procurar e `==` confirma que é a mesma chave.
2. **Sobrescrever.** Inserir 99% depois de 12% devolveria sucesso e o cadastro passaria a 99%, perdendo o primeiro valor sem aviso. Seria adequado se o requisito fosse "guardar o estado mais recente de cada sensor" (por exemplo, a última configuração ou leitura atual), uma operação de atualização (*upsert*), e não um cadastro que recusa duplicatas.
3. **Conjunto de tags.** Um `set` só diz quais chaves existem; o catálogo associa cada chave a uma medição (valor e unidade), que é o que a busca devolve. Hashes diferentes para objetos iguais não são aceitáveis: dois `IdSensor("LT-101")` cairiam em posições diferentes, o `dict` guardaria duas entradas para a mesma tag e a busca por outra instância falharia. O contrário (chaves diferentes com o mesmo hash) é aceitável: é uma colisão, e `==` desempata.

## Etapa 02 — remover, consultar e pensar na memória (até 350 palavras)

| Situação | Minha previsão | Evidência C++ e Python |
|---|---|---|
| Remover chave existente duas vezes | preencher | preencher |
| Consultar 0, 2 e 100 últimas leituras de [12, 12, 15] | preencher | preencher |
| Limpar a coleção devolvida e consultar novamente | preencher | preencher |
| Remover cadastro e consultar histórico independente | preencher | preencher |

1. Descreva seu algoritmo para `ultimas`, sobretudo o caso zero. Cite a decisão de fronteira que precisou adaptar em cada linguagem.
2. A consulta limita a memória do histórico? Para apenas exibir os últimos dez valores, quando bastaria esta consulta e quando seria necessário descartar dados antigos? O que se perde ao descartar?
3. Compare posse e referências: se o chamador ainda tem uma medição Python, apagar a entrada do catálogo a destrói? E um ponteiro C++ para uma entrada removida pode continuar sendo usado?
4. Escolha uma alternativa rejeitada (eliminar repetições, retornar a coleção interna, ordenar por valor ou guardar apenas uma soma). Indique qual requisito ela violaria e um cenário em que seria útil.

## Evidências da entrega

- Comando local, resultado e commit testado:
- URL da execução de Actions desse commit:
- Um diagnóstico de falha encontrado e como o corrigiu:
- Limite observado dos testes: o que ainda exige inspeção/explicação?
