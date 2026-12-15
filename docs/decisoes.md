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
| Remover chave existente duas vezes | primeira `true` e a quantidade cai; segunda `false`, sem mexer nas outras chaves | Testes `02: remover existente...` e `02: segunda remocao retorna False` passam; `make run` mostra `Removida: true` |
| Consultar 0, 2 e 100 últimas leituras de [12, 12, 15] | `[]`, `[12, 15]` e `[12, 12, 15]`; a quantidade continua 3 | `make run`: `Historico: 3 \| Recentes: 2`, `Recente: 12 %`, `Recente: 15 %`; os testes conferem 0, 1, 2, 3 e 100 |
| Limpar a coleção devolvida e consultar novamente | o histórico não muda, porque a consulta devolve outra coleção | Teste `copia.clear()` seguido de `ultimas(3) == [12, 12, 15]` passa nas duas linguagens |
| Remover cadastro e consultar histórico independente | o histórico continua com todas as ocorrências | `Removida: true \| Historico preservado: 3` |

1. **Algoritmo de `ultimas`.** Calculo quantos itens devolver, `min(limite, tamanho)`, e copio do ponto `fim - quantos` até o fim, mantendo a ordem de chegada. Em C++ a fronteira delicada é o `size_t`: `size() - limite` com limite maior que o tamanho daria um número enorme; por isso limito antes de subtrair, e limite 0 dá `inicio == end()`, vetor vazio. Em Python a fatia `[-limite:]` já aceita limite maior que a lista, mas `[-0:]` é igual a `[0:]` e devolveria tudo; por isso trato zero antes.
2. **Memória.** Não limita: a consulta só lê, e `registrar` continua acrescentando sem descartar. Para só exibir os dez últimos, a consulta basta enquanto a memória comporta o histórico inteiro e as leituras antigas ainda servem (auditoria, médias, gráficos). Descartar seria necessário se o histórico crescesse sem fim num equipamento com pouca memória; aí `registrar` teria de remover a mais antiga (um *buffer* circular), e perderíamos as ocorrências antigas e a contagem total.
3. **Posse e referências.** Em Python, apagar a entrada só remove a referência do dicionário; se o chamador ainda guarda a `Medicao`, ela continua viva (o coletor só a libera quando ninguém mais a referencia), e como é imutável ninguém a altera. Em C++ o `map` é dono dos itens: `erase` destrói o item, e um ponteiro obtido por `buscar` antes passa a apontar para memória liberada; usá-lo é comportamento indefinido.
4. **Alternativa rejeitada: eliminar repetições.** Guardar só valores distintos violaria "repetições são ocorrências": `[12, 12, 15]` viraria `[12, 15]`, `quantidade()` daria 2 e uma tendência estável sumiria. Seria útil para listar quais valores distintos já apareceram, como uma tabela de estados possíveis de um sensor discreto.

## Evidências da entrega

- **Comando local, resultado e commit testado:** `make test ETAPA=02` → `OK C++ etapa 02`, `OK Python etapa 02`, `OK etapa 02 cumulativa (C++ e Python)`, no commit da branch `pratica/02-historico`; etapa 01 → `OK etapa 01 cumulativa (C++ e Python)` no commit `1f6c079`.
- **URL da execução de Actions desse commit:** está na descrição de cada PR.
- **Diagnóstico de falha:** sem o tratamento do zero, o Python falha com `FALHA Python: 02: ultimas(0) deve retornar valores [], na ordem de chegada, com unidade %`, enquanto o C++ passa. A causa é `[-0:]` ser igual a `[0:]`. Corrigi devolvendo `[]` quando `limite == 0`.
- **Limite dos testes:** os testes conferem o comportamento público, mas não provam que o C++ não usa um ponteiro depois de `remover`, nem que a explicação de identidade e memória está correta. Isso depende de revisão do diff e da defesa oral.
