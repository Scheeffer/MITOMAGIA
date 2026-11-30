# v1.1 · Etapa A — Os 7 achados

| | |
| --- | --- |
| Data | 30/11/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa A |
| Commit | Sugerido na seção 6 (aguardando aprovação) |
| Aprovação | Aguardando |

## 1. Objetivo

Corrigir os 7 achados dos testes de 29/11 (lista no [relatório extra](v1_0_extra_testes_e_equilibrio.md#5-desvios-da-uml-e-pendências)) e testar o que é regra do modelo (achados 1, 3 e 4).

## 2. O que foi feito

| # | Achado | Correção | Arquivos |
| --- | --- | --- | --- |
| 1 | "Dano causado" somava o dano nominal | `receberDano(int)` do `Heroi`, da `Criatura` e do `Alvo` passa a devolver o **dano efetivo**: o que saiu do escudo e da vida. A Proteção devolve 0, e o dano além da vida restante não conta. `Criatura::atacar(Criatura&, int& danoSofrido)` devolve o dano causado e informa o do contra-ataque pelo parâmetro; `atacar(Heroi&)` devolve o dano causado. A `Partida` e o `Efeito` somam esses valores em `registrarDanoCausado` | `Heroi`, `Criatura`, `Alvo`, `Efeito.cpp`, `Partida.cpp` |
| 2 | Diálogo "Desistir?" com "Yes"/"No" | `QMessageBox` montado com os botões "Desistir" e "Continuar jogando"; Esc e Enter escolhem "Continuar jogando" | `TelaPartida.cpp` |
| 3 | Textos do log | Função livre `textoDracmas(int)` em `Tesouro.h`: "1 Dracma", "2 Dracmas". É usada no log, no texto das cartas e nas telas (mulligan, seleção de herói, botão do poder e dica da carta). A morte virou "Hoplita Estagiário (IA) morre", sem gênero. O ataque virou "Hoplita Estagiário (Você) ataca Hoplita Estagiário (IA)", pelo novo auxiliar privado `Partida::nomeComDono` | `Tesouro`, `Efeito.cpp`, `Partida`, `TelaMulligan.cpp`, `TelaSelecaoHeroi.cpp`, `TelaPartida.cpp`, `WidgetCarta.cpp` |
| 4 | O log não avisava o deck refeito | Nova consulta `Jogador::precisaRefazerDeck()` (deck vazio e descarte com cartas), usada pelo `comprarCarta()`. A `Partida` pergunta antes da compra e registra "Você embaralha o descarte, que vira o novo deck" | `Jogador`, `Partida.cpp` |
| 5 | Cor da Titã parecida com o verde de "pode jogar" | `COR_TITA` passou de verde (`#4f8a4a`) para bronze (`#b06a3b`). É diferente do dourado do Deus, do azul do Semideus e do cinza das neutras, e tem contraste no fundo escuro | `Estilo.cpp` |
| 6 | "Renda 1 (base 0)" antes do primeiro turno | A base só aparece quando já vale algo (`getRenda() > 0`) e é diferente da renda efetiva | `TelaPartida.cpp` |
| 7 | O centro da tela mudava de altura | O rótulo da mensagem tem altura fixa de duas linhas (`LINHAS_DA_MENSAGEM = 2`) | `TelaPartida.cpp` |

**Extra, do mesmo tipo do achado 3:** ao conferir na interface, o log mostrava "renda de Você +1". Virou "Você: renda +1", que funciona para os dois lados (`Efeito.cpp`).

**Decisões de implementação:**
- **Dano efetivo:** havia duas saídas razoáveis. Uma era medir a vida antes e depois em cada lugar que causa dano; a outra, cada objeto devolver quanto perdeu. A segunda é mais simples de explicar (encapsulamento: só o objeto sabe quanto perdeu) e evita repetir a conta em 4 lugares. No combate entre criaturas há dois valores, causado e sofrido; o segundo volta por um parâmetro por referência, para não criar uma classe só para isso.
- **Dono no log:** usei o nome do jogador ("Você", "IA"), e não o do herói. A IA pode sortear o mesmo herói que você, e aí "Hoplita (Zeus) ataca Hoplita (Zeus)" seria ambíguo.
- **Log do dano dos efeitos:** continua mostrando o dano da carta ("recebe 4 de dano"). Só a estatística usa o dano efetivo.

**Testes novos (14), em `TestesHeroi.cpp`, `TestesCartas.cpp` e `TestesPartida.cpp`:**
- `receberDano()` devolve o efetivo: escudo mais vida, Proteção 0 e excesso fora;
- `atacar()` informa o dano causado e o sofrido;
- o dano causado do resultado conta só o efetivo, com e sem Proteção;
- `textoDracmas()` e o texto da carta no singular;
- o log no singular, com o dono no ataque e na morte e o novo texto da renda;
- o aviso do deck refeito.

A nova seção de saída é [Partida: textos do log].

**Documentação:**
- `docs/MODELAGEM_UML.md`: seções 3.1, 3.3 e 3.5, 5 linhas novas na 7.1 e a seção 8 (sobrecarga de `atacar`);
- `docs/uml/gerar_uml_astah.js`: os mesmos dados, com a sintaxe conferida (`node --check`);
- `docs/ROTEIRO_APRESENTACAO.md`: os links `arquivo:linha` que mudaram de lugar e a assinatura de `atacar`.

## 3. Como testar na interface

Rode o jogo com `--semente 251` e escolha o Zeus.
1. **Achado 3:** no mulligan, "A IA joga em segundo e recebe 1 Dracma." No log, "--- Turno 1: Você (1 Dracma) ---". Na seleção de herói, os Semideuses mostram "custa 1 Dracma". Passe o mouse no Hoplita: "1 Dracma".
2. **Achado 6:** antes do primeiro turno da IA, os recursos dela mostram "Renda 1", sem "(base 0)". Depois de jogar o Sacerdote, os seus mostram "Renda N (base N−1)".
3. **Achado 5:** na seleção de herói, a coluna Titã está em bronze, e não mais em verde.
4. **Achado 2:** Opções → Desistir. Os botões são "Desistir" e "Continuar jogando"; Esc continua a partida.
5. **Achados 3 e 4:** ataque uma criatura e leia o log: "X (Você) ataca Y (IA)" e "Y (IA) morre". O aviso do deck refeito aparece quando o deck acaba, perto do turno 15.
6. **Achado 1:** no fim da partida, o "dano causado" da tela de resultado não conta o dano anulado pela Proteção nem o que passou da vida.
7. **Achado 7:** passe o turno algumas vezes. A faixa do centro ("Turno N — sua vez") não muda de altura com mensagens longas.

**Conferido pela interface:**
- os itens 1 a 4 desta lista;
- a demo da semente 251, que continua igual à do roteiro: Zeus contra Jasão, você começa, mão Hoplita, Mercador e Raio.

**Cobertos só pelos testes automáticos:** os itens 5 (log do combate e deck refeito) e 6 (dano causado).

**Não conferido na tela:** o item 7, que depende de uma mensagem de duas linhas que não apareceu nas jogadas feitas. A altura fixa é garantida pelo código.

O `historico.txt` não mudou com os testes.

## 4. Build e testes

- Build pelo Qt Creator (Debug2): 0 erros e 0 avisos.
- `mitomagia_testes`: **157 verificações, 0 falhas** (eram 143; 14 novas).
- Nenhum recurso proibido nas linhas novas: sem ponteiro inteligente, template, map/set, `<algorithm>`, lambda, try/catch, `dynamic_cast`, friend, `static`, move ou `auto`.

## 5. Desvios da UML e pendências

**Desvios** (registrados na seção 7.1 da [MODELAGEM_UML.md](../MODELAGEM_UML.md), linhas "v1.1 A"):
- `Heroi::receberDano`, `Criatura::receberDano` e `Alvo::receberDano` devolvem `int`;
- `Criatura::atacar(Criatura&, int& danoSofrido): int` e `atacar(Heroi&): int`;
- `Jogador::precisaRefazerDeck(): bool`;
- `Partida::nomeComDono(...)`, privado;
- a função livre `textoDracmas(int)` em `Tesouro.h`.

**Diagramas do Astah para gerar de novo:** o **3** (Partida e jogadores: Heroi, Jogador, Partida, Tesouro) e o **4** (Cartas e efeitos: Criatura, Alvo). O script já tem os dados novos. Se preferir, gere tudo de uma vez no fim da Etapa C, que também muda o diagrama 7.

**Pendências:**
- O número de testes no `CHECKLIST_V1.md` e no roteiro (143) é atualizado na Etapa F, depois das Etapas B e C, que também mudam a contagem.
- O simulador descartável da Etapa B (fora do repositório) precisa da nova assinatura de `atacar`.

## 6. Commit sugerido

```
Etapa A da v1.1: os 7 achados dos testes de 29/11

- dano causado conta só o dano efetivo (receberDano devolve int;
  atacar informa o dano causado e o sofrido)
- diálogo Desistir com botões em português
- log: "1 Dracma" no singular (textoDracmas), dono das criaturas no
  ataque e na morte ("morre"), "Você: renda +1"
- log avisa quando o descarte vira o novo deck (precisaRefazerDeck)
- cor da Titã em bronze; renda base só depois do 1º turno; mensagem
  do centro com altura fixa de duas linhas
- 14 testes novos (157 verificações); UML 7.1 e script do Astah
```
