# v1.2 · Etapa 3 — Balões de batalha, achados de código e easter eggs

| | |
| --- | --- |
| Data | 05/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 3 (Partes A, B e C) |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 9; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 05/12/2026, junto com o texto do Manual da seção 4.2 |

## 1. Objetivo

- **Parte A:** corrigir três achados de código.
  - A tela chamava o `Jogador` direto.
  - O `Feitico` tinha um método que escondia o da classe base.
  - O dano no próprio lado entrava na estatística.
- **Parte B:** toda mudança de número numa criatura ou num herói, e a perda de Proteção, aparece num balão por um instante. O jogador entende o combate sem ler o log.
- **Parte C:** os quatro easter eggs pedidos pelo autor, só na interface.

## 2. Parte A — Achados

### 2.1 A tela só conversa com a `Partida`

- **Antes:** `TelaPartida::executarAcaoIA()` chamava `partida->jogadorDaVez().executarProximaAcao(*partida)`.
- **Agora:** a tela chama `partida->executarAcaoAutomatica()`.
- O método novo, [`Partida::executarAcaoAutomatica()`](../../src/modelo/Partida.cpp#L249), confere se a partida não terminou e pede a ação pela referência de `Jogador`. O comentário do polimorfismo foi junto: a `Partida` não sabe que quem está na vez é a IA e não usa `dynamic_cast`. O humano devolve `false`.

Busca pedida no critério de aceite, sobre o código final:

```
$ grep -nE "\.(receberCarta|comprarCarta|executarProximaAcao|fazerMulligan|registrarDanoCausado|registrarCartaJogada)\(" src/interface/TelaPartida.cpp
(0 ocorrências)
$ grep -nE "get(Tesouro|Mao|Mesa|Deck|Descarte|Heroi)\(\)\.(pagar|receber|retirar|adicionar|remover|substituir|embaralhar|retirarTopo|receberDano|curar|marcarPoderUsado|novoTurno|iniciarTurno|aplicarBuff)" src/interface/*.cpp
(0 ocorrências)
```

A `TelaPartida` só lê o `Jogador` (mão, mesa, herói e Dracmas para desenhar) e monta alvos com `Alvo(heroi)` e `Alvo(criatura)`. As ações passam pela `Partida`.

### 2.2 Ocultação de nome no `Feitico`

- `Feitico::precisaDeAlvo()` foi renomeado para [`precisaDeAlvoAoJogar()`](../../src/modelo/Feitico.h#L33) pela ferramenta de renomear do Qt Creator. Ela fez 2 edições, na declaração e na definição; o método não tinha outros usos.
- Um comentário de uma linha explica a ocultação: um `precisaDeAlvo()` na filha esconderia o `Carta::precisaDeAlvo(Gatilho)` da classe base. Sem `using`.

### 2.3 Dano causado só no adversário

- A estatística passou a ser somada num lugar só, [`Partida::causarDano(autor, alvo, dano)`](../../src/modelo/Partida.cpp#L261).
- Ela só soma o dano efetivo quando o alvo é o herói ou uma criatura na mesa do adversário (`pertenceA`). Feitiços e o poder usam esse método.
- Os ataques continuam como estavam: o atacante só acerta o lado inimigo, e o contra-ataque do defensor também.
- **Testes novos:**
  - o Raio Mal Calibrado no próprio herói tira 4 de resistência sem mudar o dano causado;
  - o poder na própria criatura também não muda;
  - o poder no herói inimigo soma o dano efetivo.
- As restrições de alvo (poder só em inimigos e as outras opções) não entraram, como pede o prompt.

## 3. Parte B — Balões

### 3.1 Modelo

- **`enum class TipoEventoBatalha { DanoVida, DanoEscudo, Cura, Bonus, ProtecaoPerdida }`**, em `Enumeracoes.h`, com `paraTexto` como os outros enums. Um tipo novo é um valor no enum e um caso nos `switch` (texto do evento e cor do balão).
- **Classe de valor [`EventoBatalha`](../../src/modelo/EventoBatalha.h#L27)**, com dois construtores (sobrecarga, como no `Efeito`):
  - `EventoBatalha(const Alvo& alvo, TipoEventoBatalha tipo, int quantidade)`;
  - `EventoBatalha(const Alvo& alvo, const Atributos& bonus)`, do tipo `Bonus`.

  Tem getters `const` e `texto()`, que dá "−3", "+2", "+2/+0" ou "−Proteção" com o sinal de menos tipográfico (U+2212).
- **Na `Partida`:**
  - `std::vector<EventoBatalha> eventos` (composição por valor);
  - `consumirEventos()` devolve os eventos desde a última chamada e esvazia a lista. A tela chama depois de cada ação, então na prática são os eventos da última ação;
  - ação recusada não gera evento.
- **Um único lugar registra os eventos:**
  - `causarDano` ([Partida.cpp:261](../../src/modelo/Partida.cpp#L261)), `curar` ([:277](../../src/modelo/Partida.cpp#L277)) e `aplicarBuff` ([:288](../../src/modelo/Partida.cpp#L288)) aplicam a mudança e registram o evento;
  - o dano passa pelo auxiliar privado `registrarDano` ([:509](../../src/modelo/Partida.cpp#L509)): lê o estado antes, aplica e registra a Proteção perdida ou o escudo e depois a vida;
  - os seis pontos do prompt passaram a usar esses métodos:
    - `Efeito::aplicar`: dano, cura e buff;
    - `Partida::usarPoder`;
    - os dois `Partida::atacar`.
  - A busca confirma que nenhum `receberDano`, `curar` ou `aplicarBuff` é chamado fora desse caminho no modelo, exceto dentro do próprio `Criatura::atacar`.
- **Para ler o estado**, o `Alvo` ganhou três consultas: `vidaAtual()`, `escudoAtual()` e `estaProtegido()`. Ele repassa a consulta para a criatura ou o herói apontado, como já fazia com `receberDano`. O `Efeito::vidaDoAlvo` ficou sem uso e saiu.
- **Criatura morta:** o evento é registrado logo depois do golpe, antes de `resolverMortes()` chamar `Criatura::reiniciar()`. Por isso a quantidade é a vida perdida de fato (2 numa criatura de vida 2 que leva 5), e o alvo é a carta que foi para o descarte.

**Por que o ataque entre criaturas compara antes e depois.**
- `Criatura::atacar(Criatura&, int&)` aplica os dois danos por dentro (RN23), e esse método é o exemplo de sobrecarga do roteiro ([Criatura.cpp:126](../../src/modelo/Criatura.cpp#L126)).
- Em vez de desmontar o método, a `Partida` lê a vida e a Proteção das duas criaturas antes, chama `atacar` e registra os eventos com o mesmo `registrarDano` ([Partida.cpp:170](../../src/modelo/Partida.cpp#L170)). Primeiro vem o do defensor, depois o do contra-ataque.
- O ataque ao herói faz o mesmo com `Criatura::atacar(Heroi&)`.
- É a "alternativa aceita" do prompt, usada só onde o método da criatura já aplica o dano. A ordem fica preservada, e a criatura morta sai certa.

### 3.2 Decisão de projeto: ajuste do DP07

Registrada com a skill `engineering:architecture`. A Etapa 6 leva para a seção de decisões da UML.

**DP07 (ajuste) — o `EventoBatalha` guarda o `Alvo` até a tela consumir os eventos**

- **Situação:** aceito pelo autor ao aprovar o prompt da v1.2; aplicado nesta etapa.
- **Contexto:**
  - O DP07 dizia que o `Alvo` é uma referência leve (ponteiro para uma `Criatura` ou um `Heroi`), que chega como parâmetro e nunca é guardada.
  - O balão precisa saber em quem aconteceu cada mudança, e isso só é conhecido dentro da ação. A tela só desenha depois que a ação termina.
- **Decisão:** o `EventoBatalha` guarda uma cópia do `Alvo` (dois ponteiros, sem posse) no `std::vector` da `Partida`, até `consumirEventos()`. A tela usa os eventos na hora, para achar a posição de cada balão, e não os guarda.

| Alternativa | Complexidade | Prós | Contras |
| --- | --- | --- | --- |
| **A. Guardar o `Alvo` no evento** (escolhida) | Baixa | A tela compara o ponteiro com a carta de cada `WidgetCarta`; acha também a criatura que morreu (posição guardada antes da ação) | Muda o enunciado do DP07; exige a garantia de vida da seção abaixo |
| B. Guardar um identificador (id da carta, lado e posição na mesa) | Média | Nenhum ponteiro guardado | O id não é único (as duas partes podem ter a mesma neutra); a posição muda quando uma criatura morre; a tela teria de repetir a busca que o ponteiro já resolve |
| C. A tela comparar o que vê antes e depois da ação | Média | O modelo não muda | Regra de jogo na tela (o que é escudo, Proteção, cura), proibido pelo projeto; a ordem dos eventos se perde; a criatura morta volta reiniciada e não dá para medir |
| D. A `Partida` avisar a tela a cada mudança (observador) | Alta | Nada guardado | O modelo precisaria de uma interface de observador e de um ponteiro para a tela; o aviso chegaria no meio da ação, antes de a tela se atualizar |

- **Por que é seguro, pelo DP01:**
  - cada `Jogador` é o único dono das suas cartas e só faz `delete` delas no próprio destrutor;
  - mover a carta para o descarte não destrói nada;
  - o `Heroi` é membro do `Jogador`, e a `Partida` é dona dos dois jogadores;
  - os eventos vivem dentro da `Partida`, então nunca sobrevivem aos objetos para os quais apontam;
  - a tela recebe uma cópia dos eventos, usa e descarta na mesma função;
  - o `BalaoDeValor` só guarda texto, cor e posição;
  - `TelaPartida::desligar()` continua sendo chamado antes do `delete` da `Partida`.
- **Consequências:**
  - fica fácil acrescentar um tipo de evento;
  - o DP07 da UML precisa do texto novo na Etapa 6, como já está no comentário de `Alvo.h` e `EventoBatalha.h`;
  - se um dia os eventos forem gravados ou guardados por mais tempo (por exemplo, um "replay"), o ponteiro teria de virar um identificador (alternativa B).

### 3.3 Interface

- **[`BalaoDeValor : public QLabel`](../../src/interface/BalaoDeValor.h)** recebe texto, cor, ponto e atraso.
  - **Visual:** número em Cinzel Black, 20 px, sobre uma pílula escura (`#121622` com opacidade 235), com borda de 2 px da cor do evento.
  - **Animação:** sobe 30 px em 900 ms. Fica opaco até 55% da duração e depois some (`QPropertyAnimation` de posição e de opacidade num `QParallelAnimationGroup`).
  - **Fim e atraso:** no fim, o slot `terminar()` chama `deleteLater()`. O atraso usa `QTimer::singleShot` com o próprio balão como contexto, sem lambda.
  - **Cliques:** o balão não recebe cliques.
  - **Constantes:** duração, subida e tamanhos ficam no `.cpp`; as 5 cores ficam no `Estilo` (`corDoEvento`).
- **`TelaPartida`:**
  - **Antes da ação:** `guardarPosicoes()` guarda onde está cada criatura das duas mesas. É chamado no início dos 5 cliques que podem agir e de `executarAcaoIA()`.
  - **Depois de uma ação aceita:** em `concluirAcao` e em `executarAcaoIA`, depois de `atualizar()`, [`mostrarEventos()`](../../src/interface/TelaPartida.cpp#L1056) refaz o layout das duas fileiras (`activate()`) e cria um balão por evento.
  - **Posição:** sobre o retrato, no herói; no centro da carta, na criatura; na posição guardada, na criatura que morreu.
  - **Fila:** o atraso cresce 150 ms (`INTERVALO_FILA_MS`) a cada evento anterior no mesmo alvo.
  - **Ações da IA:** usam o mesmo caminho.
  - **`desligar()`:** apaga os balões que ainda estiverem na tela.
- **Cores:**
  - são as 5 do prompt: `#ff5a5a`, `#6fd0ff`, `#5ee07a`, `#c69cff` e `#ffd166`;
  - sobre a pílula escura, todas ficam legíveis no mármore branco;
  - o vermelho `#ff5a5a` não se confunde com o `COR_BORDA_ALVO` (`#ff5a36`): um é número numa pílula, o outro é borda de carta;
  - nenhuma é cor de classe.
- **`TelaRegras`:** o bloco "4. Mulligan e combate" ganhou a legenda **Balões:** −3 vida · −2 escudo · +2 cura · +2/+0 bônus · −Proteção (golpe absorvido), cada exemplo na cor do jogo. O texto de cada exemplo vem do próprio `EventoBatalha::texto()`.

## 4. Parte C — Easter eggs

### 4.1 Como ativar cada um

| # | Como ativar | O que aparece | Classe |
| --- | --- | --- | --- |
| 1 | No menu, clicar no subtítulo "Deuses, semideuses e titãs. E parece que ninguém leu o manual." (texto mantido, por decisão do autor em 05/12/2026) | A janela "O Manual", em pergaminho: 7 regras de brincadeira, os créditos e o versículo com a referência | `RotuloClicavel` (subtítulo) e `DialogoManual` |
| 2 | Vencer com o herói terminando com a vida cheia (o escudo pode ter caído) | Abaixo de "Vitória!": "Nem Aquiles foi tão invulnerável" | `TelaResultado` |
| 3 | Desistir (aba Opções → Desistir) antes de terminar o seu primeiro turno: no turno 1 (o seu ou o da IA, se ela começou) ou no turno 2, se ele for o seu | Abaixo de "Derrota!": "Nem Ícaro caiu tão rápido" | `TelaResultado` |
| 4 | Com o Cronos, clicar no relógio do turno ("58 s") com o relógio ligado | Um balão de fala sai do retrato do Cronos: "Ninguém mexe no meu tempo". Some em 2,5 s; cliques repetidos não abrem outro | `RotuloClicavel` (relógio) e `BalaoDeFala` |

**Regras respeitadas:**
- Tudo fica na interface: o modelo não ganhou nada para os easter eggs.
- As condições 2 e 3 leem o estado público da `Partida`:
  - resultado, turno e de quem é a vez;
  - vida e vida máxima do herói.
- "Desistiu" é derrota com o herói ainda vivo.
- **Sem lambdas e sem `static`:** os temporizadores usam slots nomeados (`BalaoDeFala::calar`).
- **Discrição:** o subtítulo e o relógio continuam com o cursor comum e sem destaque.
  - O `RotuloClicavel` avisa o clique e o repassa à classe base, que o ignora. Na partida, um clique no relógio com uma carta selecionada continua cancelando a seleção, como antes.
  - Nenhum clique normal do jogo passa pelos easter eggs.
  - A demo do roteiro (Zeus e desistência no passo 11, bem depois do primeiro turno) não é afetada.

**Por que o `BalaoDeFala` é uma classe própria, e não o `BalaoDeValor`:**
- o formato, um retângulo com a ponta apontando para o herói, é desenhado à mão num `paintEvent` com `QPainterPath`, o que a folha de estilo de um `QLabel` não faz;
- o comportamento também é outro: fica parado, é reaproveitado (um só objeto, criado no construtor da tela) e não se apaga.

### 4.2 Texto cômico do Manual (aprovado pelo autor em 05/12/2026)

1. Leia este manual antes de jogar. Ninguém leu, mas fica bonito escrever.
2. O escudo apanha primeiro. A vida só fica sabendo depois, por fofoca.
3. Dracmas não dão em oliveira. Já tentaram. A oliveira não gostou.
4. Criatura recém-chegada não ataca: ainda está procurando o crachá.
5. Provocar é provocar. Reclamações ao Olimpo serão arquivadas, sem ser lidas, como este manual.
6. O relógio de 60 s é de Cronos. Ele não empresta, não negocia e não aceita "só mais um minutinho".
7. Em caso de dúvida, a culpa é do Hermes: ele entregou as regras no endereço errado.

As regras de brincadeira lembram regras de verdade do jogo (escudo antes da vida, criatura recém-jogada, Provocar e relógio). Abaixo delas:
- os créditos: Henzo Gabriel Scheeffer; PRG203405 — Programação Orientada a Objetos; CST em Eletrônica Industrial, IFSC — Câmpus Florianópolis; 2026;
- o versículo, exatamente como no prompt, em itálico e separado por uma linha;
- "Apocalipse 5:13 (NVI)".

Os textos ficam em constantes no [`DialogoManual.cpp`](../../src/interface/DialogoManual.cpp). Para trocar uma regra, basta editar a lista `REGRAS`.

## 5. Como testar na interface

Rode com `--semente 251` e o Zeus. A partida começa igual à do roteiro: a IA é o Jasão, você começa, a mão é Hoplita, Mercador e Raio, e as compras são Sacerdote, Ciclope e Néctar.

**Os 5 balões:**

| Balão | Situação para ver | Visto na minha partida de teste |
| --- | --- | --- |
| Vida, vermelho "−N" | Atacar com o Hoplita o Mercador da IA: "−1" nas duas cartas (dano mútuo). Qualquer ataque que acerte vida | Sim, o dano mútuo do Hoplita no turno 3 |
| Escudo, azul "−N" | Os ataques da IA no Zeus enquanto há escudo. O poder do Zeus (5 Dracmas) no Jasão dá "−5" azul | Sim, nos ataques da IA (o poder, só nos testes do modelo) |
| Escudo e vida em fila | Golpe maior que o escudo restante: o Pégaso (3 de dano) no Zeus com 1 de escudo dá "−1" azul e, 0,15 s depois, "−2" vermelho no mesmo retrato | Sim |
| Cura, verde "+N" | Néctar Vencido (D2) num alvo ferido: "+2" no Mercador da IA. Num alvo com vida cheia não aparece nada | Sim |
| Bônus, roxo "+A/+V" | Turno 4: a IA joga o Treino com Quíron (S2) no Mercador dela: "+1/+1". O Ciclope (D4) numa criatura sua dá "+2/+0" | Sim, o Treino com Quíron (o Ciclope, só nos testes do modelo) |
| Proteção, amarelo "−Proteção" | A IA joga o Pégaso sem Freio (S3, Proteção) no turno 6. Um Raio nele mostra "−Proteção", e a faixa "Protegida" some da carta | Sim |

A sequência exata da minha partida de teste não é a do roteiro: o relógio de 60 s encerrou alguns turnos meus enquanto eu analisava as capturas.

- **Criatura que morre:** o balão sai onde ela estava. Por exemplo, o Hoplita morrendo no ataque do Mercador da IA, no turno 4.
- **"Ao morrer" do Cérbero (D5):** o balão do efeito sai depois do balão da morte.

**Easter eggs:** veja a seção 4.1. Desistir no turno 1 é o mais rápido. Para o Cronos, escolha o Cronos na seleção e clique no relógio.

## 6. Build e testes

| Configuração | Build | Testes | `MITOMAGIA.exe` |
| --- | --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 184 verificações, 0 falhas | 21,9 MB |
| Release | 0 erros, 0 avisos | 184 verificações, 0 falhas | 6,6 MB (6,5 MB na Etapa 2) |

### Testes novos ([`testes/TestesEventos.cpp`](../../testes/TestesEventos.cpp), 23 verificações)

O plano foi feito com a skill `engineering:testing-strategy` antes da implementação.
- **Texto dos 5 tipos:** o construtor com `Atributos` cria um `Bonus`.
- **Escudo parcial:** dano 5 com escudo 2 dá `DanoEscudo 2` e depois `DanoVida 3`.
- **Golpes:** golpe só no escudo; Proteção gera só `ProtecaoPerdida`, sem "−0".
- **Ataques:** dano mútuo, com o defensor primeiro; criatura que morre (quantidade 2, e o alvo está no descarte).
- **Cadeia "Ao morrer" do Cérbero:** morte, contra-ataque e depois o efeito.
- **Poder e feitiço:** poder do herói; feitiço com dois efeitos (T4), em que só o dano vira evento.
- **Cura:** cura limitada (`Cura 2`, não 5); cura em vida cheia sem evento.
- **Bônus:** 2/0 com o ataque subindo; o S2 gera `+1/+1` pelo mesmo caminho.
- **Ações:** ação recusada sem evento; `consumirEventos()` esvazia.
- **`executarAcaoAutomatica()`:** não faz nada na vez do humano e gera eventos nas ações da IA.
- **Mesma semente:** 5 partidas inteiras com a IA agindo pela `Partida` repetem o log linha a linha.
- **Dano causado só no adversário:** 3 verificações.

### Regressão da IA ("mesmas jogadas com a mesma semente")

Montei um programa à parte, fora do repositório, ligado à biblioteca do modelo:
- ele joga 40 partidas inteiras, com um humano roteirizado que joga cartas (às vezes no próprio lado), usa o poder e ataca;
- a IA age normalmente;
- o programa grava o log completo.

Rodei com a biblioteca de antes da etapa e com a de depois: **os dois logs são idênticos, byte a byte** (8.425 linhas). O comportamento da IA e as regras não mudaram; só a estatística de dano causado, que não aparece no log.

### Conferido na interface

Capturas com `PrintWindow` e cliques pela automação do Windows.
- **Os 5 balões e a fila:** conferidos na partida, como na tabela da seção 5.
- **Easter eggs 1, 3 e 4 na tela:** o Manual, a frase do Ícaro e a fala do Cronos (que some sozinha e não aparece com o relógio desligado).
- **Easter eggs 2 e 3 num programa à parte**, que monta a `TelaResultado` real com partidas preparadas pela API pública, em 9 casos:
  - "Nem Aquiles…" aparece na vitória com a vida cheia, inclusive com o escudo caído, e não aparece com 1 de vida perdida;
  - "Nem Ícaro…" aparece ao desistir no turno 1, com o humano ou com a IA começando, e no turno 2 se ele for do humano; não aparece no turno 2 da IA nem no turno 3.
- **Arquivos de dados:** durante os testes, o relógio encerrou turnos meus e uma partida foi gravada no `historico.txt` do Debug2. Devolvi o `historico.txt` e o `opcoes.txt` do Debug2 ao estado original (md5 igual ao do backup). O Release não criou nenhum dos dois.

### Revisão de código (`engineering:code-review`)

**Nenhum problema crítico.** Nenhum recurso proibido no diff: busquei `auto`, `static`, lambdas, `<algorithm>`, iteradores, `try`/`catch`, `dynamic_cast` e `friend`. A única ocorrência de "dynamic_cast" está nos comentários que explicam que ele não é usado. Também não entrou nenhum `static_cast` para descer de `Carta*` para `Criatura*`: o teste do Cérbero põe a carta em jogo pelo caminho normal.

| # | Achado | O que fiz |
| --- | --- | --- |
| 1 | Quando a ação acaba a partida, a tela de resultado entra na hora, e os balões do golpe final não chegam a ser vistos | Mantido: atrasar a troca de tela seria uma animação nova, fora do escopo. Registrado |
| 2 | Dois balões em fila no mesmo alvo nascem no mesmo ponto; o segundo, 0,15 s depois, passa por cima do primeiro. A ordem é visível, mas eles se sobrepõem | Mantido como o prompt pede. Possível melhoria: deslocar cada balão da fila alguns pixels para o lado |
| 3 | `causarDano`, `curar` e `aplicarBuff` são públicos na `Partida`, então a tela poderia chamá-los | Precisam ser públicos porque o `Efeito` os chama (sem `friend`). O comentário diz que são o caminho das ações e dos efeitos, e a busca mostra que a interface não os chama |
| 4 | `consumirEventos()` devolve "desde a última chamada"; numa simulação sem tela, os eventos acumulam | Comportamento documentado no `.h`. As simulações dos testes são curtas |

## 7. Desvios da UML e pendências

### Desvios da UML (para a Etapa 6)

| Classe | Membro | Assinatura exata | Tipo | Motivo |
| --- | --- | --- | --- | --- |
| Enumeracoes | `TipoEventoBatalha` | `enum class TipoEventoBatalha { DanoVida, DanoEscudo, Cura, Bonus, ProtecaoPerdida }` | novo | Tipos de balão (Parte B) |
| Enumeracoes | `paraTexto` | `paraTexto(TipoEventoBatalha valor): string` | novo | Como os outros enums |
| EventoBatalha (nova) | classe | classe de valor, sem herança | novo | Uma mudança de número num alvo |
| EventoBatalha | construtores | `+EventoBatalha(const Alvo& alvo, TipoEventoBatalha tipo, int quantidade)`, `+EventoBatalha(const Alvo& alvo, const Atributos& bonus)` | novo | Sobrecarga, como no `Efeito` |
| EventoBatalha | consultas | `+getAlvo() const: const Alvo&`, `+getTipo() const: TipoEventoBatalha`, `+getQuantidade() const: int`, `+getBonus() const: const Atributos&`, `+texto() const: string` | novo | Getters e texto do balão |
| EventoBatalha | atributos | `-alvo: Alvo`, `-tipo: TipoEventoBatalha`, `-quantidade: int`, `-bonus: Atributos` | novo | Guarda o `Alvo` (ajuste do DP07, seção 3.2) |
| Alvo | consultas | `+vidaAtual() const: int`, `+escudoAtual() const: int`, `+estaProtegido() const: bool` | novo | Ler o estado antes e depois do golpe |
| Partida | `executarAcaoAutomatica` | `+executarAcaoAutomatica(): bool` | novo | A tela só chama a `Partida` (Parte A) |
| Partida | mudanças | `+causarDano(Jogador& autor, const Alvo& alvo, int dano): int`, `+curar(const Alvo& alvo, int quantidade): int`, `+aplicarBuff(Criatura& criatura, const Atributos& bonus): void` | novo | Único caminho para mudar vida, escudo e bônus; registram o evento; o dano soma a estatística só no adversário |
| Partida | eventos | `-eventos: vector<EventoBatalha>`, `+consumirEventos(): vector<EventoBatalha>` | novo | Composição por valor; a tela consome depois de cada ação |
| Partida | auxiliares | `-registrarDano(const Alvo& alvo, int vidaAntes, int escudoAntes, bool protegidoAntes): void`, `-pertenceA(const Alvo& alvo, const Jogador& jogador) const: bool` | novo | Eventos do golpe e lado do alvo |
| Efeito | `vidaDoAlvo` | `-vidaDoAlvo(const Alvo& alvoEscolhido) const: int` | removido | A cura usa o valor devolvido por `Partida::curar` |
| Feitico | `precisaDeAlvo` | `+precisaDeAlvo() const: bool` → `+precisaDeAlvoAoJogar() const: bool` | alterado | Ocultação de nome (Parte A) |
| BalaoDeValor (nova) | classe | `class BalaoDeValor : public QLabel`; `+BalaoDeValor(const QString& texto, const QColor& cor, const QPoint& centro, int atrasoMs, QWidget* parent)`; slots `-comecar()`, `-terminar()`; `-transparencia: QGraphicsOpacityEffect*`, `-animacao: QParallelAnimationGroup*` | novo | Balão de batalha |
| BalaoDeFala (nova) | classe | `class BalaoDeFala : public QWidget`; `+BalaoDeFala(const QString& fala, QWidget* parent)`, `+falarEm(const QPoint& ponta): void`, `+estaFalando() const: bool`, slot `+calar()`, `#paintEvent(QPaintEvent*) override`; `-fala: QString`, `-temporizador: QTimer*` | novo | Easter egg do Cronos |
| RotuloClicavel (nova) | classe | `class RotuloClicavel : public QLabel`; `+RotuloClicavel(const QString& texto = QString(), QWidget* parent = nullptr)`, sinal `clicado()`, `#mousePressEvent(QMouseEvent*) override` | novo | Subtítulo e relógio clicáveis |
| DialogoManual (nova) | classe | `class DialogoManual : public QDialog`; `+DialogoManual(QWidget* parent = nullptr)` | novo | Easter egg do Manual |
| TelaMenu | slot | `-abrirManual(): void` (private slot) | novo | Abre o Manual |
| TelaResultado | atributo | `-fraseEspecial: QLabel*` | novo | Frases de Aquiles e Ícaro |
| TelaPartida | atributos | `-rotuloTempo: QLabel*` → `RotuloClicavel*`; `-falaDoCronos: BalaoDeFala*`; `-cartasAntes: vector<const Carta*>`; `-posicoesAntes: vector<QPoint>` | alterado / novo | Relógio clicável, fala do Cronos e posições antes da ação |
| TelaPartida | métodos | slot `-relogioClicado()`; `-guardarPosicoes(): void`; `-mostrarEventos(): void`; `-posicaoDoAlvo(const Alvo& alvo, QPoint& posicao) const: bool`; `-apagarBaloes(): void` | novo | Balões e easter egg |
| Estilo | `corDoEvento` | `corDoEvento(TipoEventoBatalha tipo): QColor` | novo | Cor dos balões e da legenda |

Ficaram de fora as funções auxiliares internas de um `.cpp`, que não aparecem na UML:
- `comSinal` (`EventoBatalha.cpp`);
- `juntarMesas` (`TelaPartida.cpp`);
- `exemploDeBalao` e `legendaDosBaloes` (`TelaRegras.cpp`);
- `venceuSemPerderVida` e `desistiuNoPrimeiroTurno` (`TelaResultado.cpp`);
- `novaLinhaDoManual` e `novoTextoDoManual` (`DialogoManual.cpp`).

Nos testes, entrou o grupo novo `testarEventos(Verificador&)`.

### Links do roteiro que ficaram desatualizados

Comparado ao commit da Etapa 2. Os links do `TelaPartida.cpp` já estavam desatualizados desde a Etapa 2, e a Etapa 6 corrige todos.

| Link no roteiro | O que mostrava | Agora está em |
| --- | --- | --- |
| `Partida.cpp:45` (Ownership) | `Partida::~Partida()` | `Partida.cpp:47` |
| `Partida.cpp:126` (Classe abstrata e polimorfismo) | `Partida::jogarCarta` | `Partida.cpp:128` (a chamada `carta->jogar` está na 141) |
| `TelaPartida.cpp:349` (Polimorfismo do jogador) | `executarAcaoIA`, que chamava `executarProximaAcao` | O exemplo mudou de lugar: a chamada polimórfica agora está em `Partida.cpp:254`, e a tela chama `executarAcaoAutomatica()` em `TelaPartida.cpp:418`. O texto do roteiro ("A tela pede `executarProximaAcao()`…") precisa dizer "A `Partida` pede…" |
| `TelaPartida.cpp:118` (Qt sem lambdas) | `connect` com slot nomeado | `TelaPartida.cpp:174` |

### Pendências

1. **Texto do Manual (seção 4.2):** aprovado como está. Para mudar depois, basta editar os textos em `DialogoManual.cpp`.
2. **Easter eggs:** você decide se a seção 4.1 vai para o README ou fica só aqui.
3. **Etapa 6:**
   - texto novo do DP07 (seção 3.2);
   - as classes novas e os membros da tabela acima na UML;
   - "Alvos mais seguros" no backlog (já no prompt);
   - os links do roteiro.
4. **Possíveis melhorias** (achados 1 e 2 da revisão): balões do golpe final antes de trocar de tela; deslocar os balões em fila.
5. **Da Etapa 1:** conferir o ícone no Alt+Tab.

## 8. O que esta etapa mostra de POO

- **Classe de valor com sobrecarga de construtores:** `EventoBatalha`, guardado por valor num `std::vector` da `Partida` (composição).
- **Polimorfismo sem `dynamic_cast`:** `Partida::executarAcaoAutomatica()` pede a ação pela referência de `Jogador`. A tela nem sabe que existe uma IA.
- **Encapsulamento das regras:** só a `Partida` muda vida, escudo e bônus e registra o que mudou. A tela só desenha.
- **Ocultação de nome:** um método da filha com o mesmo nome esconde todas as sobrecargas da base. A saída foi um nome próprio.
- **Herança para acrescentar comportamento:**
  - `RotuloClicavel` (`QLabel` com um sinal);
  - `BalaoDeValor` (`QLabel` animado);
  - `BalaoDeFala` (`QWidget` com `paintEvent`);
  - `DialogoManual` (`QDialog`).

## 9. Commit sugerido

```
Etapa 3 da v1.2: balões de batalha, achados de código e easter eggs

- Partida::executarAcaoAutomatica(): a tela não chama mais o Jogador
- Feitico::precisaDeAlvo() vira precisaDeAlvoAoJogar() (ocultação de nome)
- Dano causado soma só o dano no adversário; teste com o próprio herói
- EventoBatalha (classe de valor) e TipoEventoBatalha; a Partida aplica dano,
  cura e bônus por causarDano/curar/aplicarBuff e registra os eventos;
  consumirEventos() entrega à tela. Ajuste do DP07 registrado no relatório
- BalaoDeValor sobre cartas e heróis, em fila no mesmo alvo; legenda nas Regras
- Easter eggs: O Manual (subtítulo do menu), frases de Aquiles e Ícaro no
  resultado e a fala do Cronos no relógio
- 23 verificações novas (184 no total); logs de 40 partidas idênticos antes e
  depois da mudança
```
