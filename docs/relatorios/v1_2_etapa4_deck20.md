# v1.2 · Etapa 4 — Deck de 20 e as 20 cartas novas

| | |
| --- | --- |
| Data | 10/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 4, com os ajustes do autor de 10/12 (prazo novo e ordem do trabalho) |
| Branch | `v1_2_deck20`, criado a partir do `57ea3c6`. O `main` não foi tocado |
| Situação | Aprovada pelo autor em 10/12/2026 e commitada (`e714d97`). No mesmo dia, por decisão do autor, o branch entrou no `main` |

## 1. Objetivo

- Cada deck passa a ter 20 cartas, sem sorteio: as 10 neutras e as 10 da classe.
- O catálogo vai a 40 cartas.
- As classes continuam equilibradas.
- A demo ganha uma semente nova.

## 2. O que foi feito

### 2.1 Cartas e deck

- **`dados/cartas.txt`:** as 20 linhas do [anexo aprovado](../prompts/desenvolvimento/03_anexo_cartas_novas.md), cada uma na seção da sua classe, com 10 números ajustados (seção 2.3).
- **`Catalogo.h`:** `TAMANHO_DECK = 20`, `CARTAS_NEUTRAS_POR_DECK = 10` e `CARTAS_DA_CLASSE_POR_DECK = TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK`.

Essa é a única mudança em `src/`: três constantes. Nenhuma classe nova, nenhum método novo e nenhum `if` por carta. As 20 cartas são só dados, combinando efeitos que já existiam (DP03 e DP08).

### 2.2 Como o equilíbrio foi medido

Com o simulador da [Etapa B da v1.1](v1_1_etapaB_equilibrio.md), ligado a uma cópia do modelo atual, em `C:\build\equilibrio\v12`. As regras são as mesmas:
- 3.000 partidas por confronto, com quem começa alternado;
- cenário (a), IA contra IA, e cenário (b), humano com estratégia contra a IA.

**Conferência do simulador:** com o deck de 10, ele repete exatamente os números da v1.1 (50,2%, 53,5% e 49,0%; 13,0 pontos).

### 2.3 Antes e depois

**Com os números do anexo, sem ajuste**, o cenário (a) ficou fora da meta:

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 49,8% | 18,1% | 38,0% |
| Semideus | 80,5% | 49,2% | 74,0% |
| Titã | 63,3% | 24,5% | 48,8% |

Combinado: **Deus vence Semideus em 18,8%; Deus vence Titã em 37,3%; Semideus vence Titã em 74,8%.** No cenário (b), a diferença era de 8,7 pontos.

**Causa:** as cinco cartas novas do Semideus somavam demais. Com mais Investida e duas cartas novas que compram carta (Sandálias e Teseu), além da Hidra que já existia, ele atacava cedo e não ficava sem jogada.

**A mudança escolhida.** São 10 números, todos de cartas novas. Nenhuma carta antiga, nenhum herói e nenhuma palavra-chave mudou.

| Carta | Anexo | Agora | Sentido |
| --- | --- | --- | --- |
| S7 Sandálias Aladas | +2 de ataque e compra 1 | **+1** de ataque e compra 1 | enfraquece |
| S8 Atalanta | 2/2 | **2/1** | enfraquece |
| S9 Teseu | 3/3 | **2/3** | enfraquece |
| S10 Cavalo de Troia | custo 5 | custo **6** | enfraquece |
| D7 Coruja de Atena | 2/3 | **2/4** | fortalece |
| D8 Águia Fofoqueira | 4/3 | **5/3** | fortalece |
| D9 Ira Divina | custo 5 | custo **4** | fortalece |
| D10 Fênix | 5/5 | **5/6** | fortalece |
| N8 Harpia Trombadinha | 3/2 | **3/3** | todos os decks |
| N10 Minotauro Perdido | 6/5 | **6/4** | todos os decks |

A Titã ficou como no anexo: o receio com as paredes de Provocar (T6 e T8) não se confirmou.

**Depois — cenário (a), IA contra IA:**

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 51,5% | 45,8% | 53,7% |
| Semideus | 52,7% | 49,3% | 50,8% |
| Titã | 47,9% | 48,8% | 50,3% |

Combinado: **Deus vence Semideus em 46,5%; Deus vence Titã em 52,9%; Semideus vence Titã em 51,0%.** Os três ficam entre 46% e 54%: meta atingida.

**Depois — cenário (b), humano com estratégia contra a IA:**

| Humano \ IA | Deus | Semideus | Titã | Média da linha |
| --- | --- | --- | --- | --- |
| Deus | 33,5% | 46,7% | 30,4% | 36,9% |
| Semideus | 24,5% | 37,0% | 19,4% | 27,0% |
| Titã | 29,7% | 53,6% | 31,2% | 38,2% |

Diferença entre a melhor e a pior linha: **11,2 pontos**, abaixo do limite de 13,0: meta atingida.

**Validação com outras sementes.** A busca usou as sementes a partir de 1. Para garantir que o ajuste não serve só para elas, repeti a medição em duas faixas que a busca não viu:

| Faixa de sementes | Deus × Semideus | Deus × Titã | Semideus × Titã | (b) |
| --- | --- | --- | --- | --- |
| a partir de 1 (oficial) | 46,5% | 52,9% | 51,0% | 11,2 |
| a partir de 1.000.000 | 46,6% | 53,1% | 48,4% | 12,5 |
| a partir de 5.000.000 | 46,6% | 53,4% | 51,2% | 11,8 |

As duas metas valem nas três. O confronto com menos folga é Deus × Semideus, que fica só meio ponto acima do limite de 46%.

### 2.4 Em busca do equilíbrio

Primeiro medi o efeito de cada número sozinho (51 variantes). Depois, uma busca passo a passo escolheu, em cada passo, a mudança de um número que mais aproximava os três confrontos de 50%. As principais variantes, na medição oficial e na de validação:

| Variante | (a) desvio máximo de 50% | (b) | Por que não |
| --- | --- | --- | --- |
| Anexo, sem ajuste | 31,2 | 8,7 | Semideus forte demais |
| Primeira busca, sem restrição | 2,9 | não medido | Ícaro 2/1 por 2 Dracmas ficava pior em tudo que o Argonauta (2/1 por 1); Cavalo de Troia 2/5 por 6 |
| Coruja 3/3, Atalanta custando 4 | 2,9 e 3,4 | 11,8 e **13,8** | (b) passa do limite na validação; a Coruja vira um Grifo mais barato |
| Coruja 2/4, Fênix 5/6, Atalanta custando 4 | 2,9 e 3,1 | 11,5 e **13,8** | (b) passa do limite na validação |
| Idem, com as Sandálias custando 3 em vez de +1 | 4,1 e 3,5 | 10,2 e 12,5 | Um confronto em 45,9%, fora dos 46% |
| Idem, com Teseu 3/2 | 7,4 e 7,5 | 8,6 e 10,7 | (a) fora da meta |
| **Idem, com Atalanta 2/1 custando 3** | **3,5 e 3,4** | **11,2 e 12,5** | Escolhida |

Regras que segui na busca, além dos números:
- no máximo uma mudança por carta;
- nenhuma carta nova pode ficar pior em tudo que uma carta mais barata;
- não baratear as criaturas da Deus, porque a identidade dela é carta cara e forte.

### 2.5 Duração das partidas

| | Deck de 10 | Deck de 20 |
| --- | --- | --- |
| Turnos em média, IA contra IA | 32,5 | 24,8 |
| Turnos em média, humano com estratégia | 22,1 | 17,9 |
| Partidas que refazem o deck (RN31), IA contra IA | 99,9% | 41,6% |
| Partidas que refazem o deck, humano com estratégia | 99,1% | 10,2% |
| Vitórias do humano com estratégia | cerca de 20% | cerca de 34% |

- **Partidas mais curtas:** o deck de 20 tem mais cartas que resolvem a partida.
- **O aviso do deck refeito** ficou raro. Se quiser mostrá-lo na apresentação, use os testes do modelo.
- **A IA ficou menos difícil** para quem joga só com a estratégia simples.

### 2.6 Semente nova da demo: 14174

**Escolha do autor em 10/12/2026: a 14174.** As três candidatas estão abaixo.

Procurei em 60 mil sementes, com o Zeus, sem trocar cartas na mulligan e com um humano que segue jogadas simples. O programa anotou em que turno aparece pela primeira vez cada um dos 11 itens do roteiro. **Nas três aparecem todos os 11, inclusive os 5 balões.** Você começa nas três, e as três terminam em vitória se as jogadas forem seguidas.

| | **14174** | **45017** | **154** |
| --- | --- | --- | --- |
| Herói da IA | Hércules | Perseu | Jasão |
| Mão inicial | Néctar, Sacerdote, Hoplita | Hoplita, Mercador, Néctar | Ciclope, Sátiro, Ira Divina |
| Provocar | turno 1 | turno 1 | turno 11 |
| Gatilho de entrada | turno 3 | turno 3 | turno 1 |
| Feitiço com alvo | turno 3 | turno 11 | turno 9 |
| Renda | turno 5 | turno 7 | turno 5 |
| Ataque seu | turno 5 | turno 3 | turno 7 |
| Poder | turno 7 | turno 9 | turno 7 |
| Balão de vida | turno 2 | turno 4 | turno 2 |
| Balão de escudo | turno 3 | turno 3 | turno 1 |
| Balão "−Proteção" | turno 2 | turno 10 | turno 2 |
| Balão de bônus | turno 6 | turno 12 | turno 9 |
| Balão de cura | turno 11 | turno 11 | turno 13 |
| **Tudo visto até** | **turno 11** | turno 12 | turno 13 |
| Vitória no | turno 21 | **turno 15** | turno 19 |

Os turnos contam os dois lados: o turno 11 é o seu 6º.

**O que cada uma tem de melhor:**
- **14174 (escolhida):**
  - é a que mostra tudo mais cedo;
  - no turno 2, a IA joga o Pégaso, que é obrigado a atacar o Hoplita (Provocar) e perde a Proteção: dois balões e duas palavras-chave numa jogada só;
  - no turno 3, a Flecha no Calcanhar mata o Pégaso, e o Sátiro mostra o gatilho de entrada com alvo;
  - no turno 7, o poder do Zeus mata o Ícaro;
  - no turno 11, a Ira Divina mostra um feitiço com dois efeitos.
- **45017:**
  - começa como a demo antiga, com Hoplita e Mercador;
  - é a vitória mais rápida, então dá para terminar a partida e mostrar a tela de resultado;
  - no turno 14, o Cérbero morre e mostra o "Ao morrer";
  - em troca, o bônus e o "−Proteção" só aparecem no turno 10 ou depois.
- **154:**
  - número curto, fácil de digitar;
  - o Sátiro já mostra o gatilho de entrada no turno 1;
  - o Provocar só aparece no turno 11.

**O que mudou com a escolha:**
- **[`ROTEIRO_APRESENTACAO.md`](../ROTEIRO_APRESENTACAO.md), seção 2:** reescrita, com 14 passos, o turno de cada um e o que dizer. Na lista "Antes de começar", mudaram só a semente e o nome do `.bat`.
- **`pacote/demo_semente_251.bat`** virou [`demo_semente_14174.bat`](../../pacote/demo_semente_14174.bat).
- **`pacote/LEIAME.txt`:** semente, herói da IA e mão inicial novos.
- **`CMakeLists.txt`:** um comentário citava a 251.

**Demo jogada inteira no jogo de verdade**, a partir do pacote do Release: aberta pelo `.bat`, sem o Qt no PATH, com os passos do roteiro até a tela de resultado. As compras, as jogadas da IA até o turno 12 e os 5 balões saíram como previsto, e a recusa do Provocar (passo 10) mostra a mensagem certa. A partida foi gravada no `historico.txt`. No teste, o relógio ficou desligado para eu ter tempo de analisar as capturas.

### 2.7 Arte

- **`preparar_arte.ps1`** lê as ids do `dados/cartas.txt`, como já fazia com os heróis. As medidas saem de cada imagem: os originais de 1344×756 (T8, T9 e T10) e os de 1376×768 passam pelo mesmo corte.
- **As 20 artes novas** viraram PNG de 400×200. `N10.png` (205 KB) e `T9.png` (204 KB) passam um pouco dos 200 KB sugeridos; o limite é só uma recomendação.
- **T4 e T5** ainda tinham a moldura preta e a margem clara do original. O script ganhou a tabela `$MARGENS`, com quanto tirar de cada lado antes do corte, e as duas ficaram como as demais.
- **`CREDITOS.md` e `LEIAME.md` da arte:** 40 cartas, com origem e data de cada uma.

## 3. Como testar na interface

1. No Qt Creator, com o branch `v1_2_deck20`, rode o CMake (Compilar → Executar CMake) e compile. O CMake é necessário para as imagens novas entrarem.
2. Comece uma partida: "Deck 17" depois da mão inicial (20 cartas menos 3).
3. Com `--semente 14174` e o Zeus, siga a seção 2 do [roteiro](../ROTEIRO_APRESENTACAO.md). Vale ensaiar uma vez com o relógio de 60 s ligado.
4. Passe o mouse nas cartas novas para ler nome, texto e frase na dica.

## 4. Build e testes

| Configuração | Build | Testes | `MITOMAGIA.exe` |
| --- | --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 215 verificações, 0 falhas | 25,6 MB |
| Release | 0 erros, 0 avisos | 215 verificações, 0 falhas | 10,3 MB (6,6 MB na Etapa 3): as artes novas somam 3,5 MB |

**Testes novos** ([`testes/TestesCartasNovas.cpp`](../../testes/TestesCartasNovas.cpp), 31 verificações; plano feito com a skill `engineering:testing-strategy`):
- **Deck:** 20 cartas nas três classes, 10 neutras, nenhuma repetida; cada carta é uma cópia, nunca o modelo do `Catalogo`.
- **Leitura:** nenhuma linha do `cartas.txt` é ignorada (o teste conta as linhas do arquivo).
- **Texto:** as 20 cartas novas, pelo `Efeito::texto()`.
- **Efeitos jogados pela `Partida`:** Ira Divina (dois alvos), Fênix e Cavalo de Troia (ao morrer), Cobrador de Pedágio (a renda volta quando ele morre), Colo de Gaia e Ganimedes (alvo obrigatório).

O `DadosDeTeste.cpp` tem os valores das 40 cartas, e o teste antigo compara cada uma com o arquivo.

**Memória:** um programa à parte contou as alocações de um ciclo completo (catálogo, 3 decks e 200 partidas): 70.494 alocações e **nenhum objeto sobrando**.

**Regressão longa:** 45.000 partidas com jogadas ao acaso e 2,8 milhões de ações, conferindo as regras a cada uma: **0 violações**.

**Revisão de código** (`engineering:code-review`): nenhum problema crítico e nenhum recurso proibido. Um achado de comportamento:

| Achado | O que fiz |
| --- | --- |
| O Ganimedes (D6) exige um alvo para a cura, e a IA só escolhe alguém ferido. Por isso, com todos de vida cheia, ela guarda a carta em vez de jogá-la como um 1/3 | Mantido. As medições já contam com isso, e mudar a IA mudaria as jogadas em todas as partidas. Fica como ideia para a v1.3 |

## 5. Desvios da UML e pendências

### Desvios da UML (para a Etapa 6)

| Classe | Membro | Assinatura exata | Tipo | Motivo |
| --- | --- | --- | --- | --- |
| Catalogo | `TAMANHO_DECK` | `-TAMANHO_DECK: int = 20` | novo | Limite nomeado do deck |
| Catalogo | constantes do deck | `-CARTAS_NEUTRAS_POR_DECK: int = 10`, `-CARTAS_DA_CLASSE_POR_DECK: int = TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK` | alterado (eram 5 e 5) | Deck de 20 |

**Links do roteiro:** nenhum mudou de linha com esta etapa.

### Pendências

1. **Decidir se o branch entra no `main`.**
2. **Documentos da Etapa 6:** RN02, RF03, a seção 6 (40 cartas, com os 10 números desta etapa, e não os do anexo), o README ("10 cartas: 5 neutras e 5 da classe") e o `CLAUDE.md` (deck 20). A semente 251 ou o nome antigo do `.bat` ainda aparecem no README (linhas 107 e 135), no `CLAUDE.md` e no `docs/imagens/LEIAME.md`.
3. **Roteiro:** as partes fora da demo ainda dizem "161 verificações" (agora são 215), em dois lugares. Fica para a Etapa 6, com os links.
4. **Confirmar a origem da T8, da T9 e da T10:** registrei "Google Gemini (Nano Banana 2)", como as outras. Os metadados trazem a assinatura do Google, mas o tamanho é diferente; se foi outro modelo do Gemini, corrija as três linhas do `CREDITOS.md`.

## 6. Commit sugerido

No branch `v1_2_deck20`:

```
Etapa 4 da v1.2: deck de 20 e as 20 cartas novas

- cartas.txt com 40 cartas; deck de 20 (10 neutras + 10 da classe), sem sorteio
- Equilíbrio só com 10 números das cartas novas: IA contra IA entre 46% e 54%;
  humano com estratégia com 11,2 pontos entre a melhor e a pior classe
- 31 verificações novas (215 no total); 45 mil partidas sem violação de regra
- preparar_arte.ps1 lê as ids do cartas.txt; arte das 20 cartas novas; T4 e T5
  sem a moldura do original
- Semente nova da demo (14174) no roteiro, no .bat e no pacote
```
