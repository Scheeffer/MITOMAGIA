# MITOMAGIA — Modelagem UML

v1.2 · 10/12/2026 · Henzo Gabriel Scheeffer

Este documento descreve **as classes do jogo e como elas se relacionam**. Ele foi escrito para quem está começando em Programação Orientada a Objetos: cada classe tem uma ficha curta, e cada conceito de POO aponta para o lugar do código onde aparece.

- **A UML é o artefato autoritativo:** o código segue este documento. Uma mudança feita na implementação entra aqui e no [histórico da modelagem](uml/HISTORICO_DA_MODELAGEM.md).
- **Requisitos e regras do jogo** ficam no [Documento de Projeto](DOCUMENTO_DE_PROJETO.md).
- **Os diagramas** ficam no Astah ([`uml/MITOMAGIA.asta`](uml/MITOMAGIA.asta)) e em PNG ([`uml/diagramas/`](uml/diagramas/)).

## Sumário

0. [Como ler este documento](#0-como-ler-este-documento)
1. [Visão geral: as três camadas](#1-visão-geral-as-três-camadas)
2. [Os 10 diagramas](#2-os-10-diagramas)
3. [Como as classes conversam](#3-como-as-classes-conversam)
4. [Fichas das classes](#4-fichas-das-classes)
5. [Enumerações e funções livres](#5-enumerações-e-funções-livres)
6. [Relacionamentos](#6-relacionamentos)
7. [Decisões de projeto](#7-decisões-de-projeto)
8. [Conceitos de POO: onde ver no código](#8-conceitos-de-poo-onde-ver-no-código)
9. [Como atualizar os diagramas](#9-como-atualizar-os-diagramas)

## 0. Como ler este documento

**Ordem sugerida para quem está começando:**
1. a seção 1, para ver as camadas;
2. o diagrama 2 (só os nomes das classes), para ter o mapa;
3. a seção 3, que conta uma jogada passo a passo;
4. as fichas da seção 4, na ordem: `Partida`, `Jogador`, `Carta`, `Criatura`;
5. a seção 8, para achar cada conceito de POO no código.

**Notação dos membros** (atributos e métodos), a mesma das fichas e dos diagramas:

| Na UML | Significa | No C++ |
| --- | --- | --- |
| `+` / `-` / `#` | público / privado / protegido | `public:` / `private:` / `protected:` |
| `vida: int` | atributo `vida` do tipo `int` | `int vida;` |
| `pagar(valor: int): bool` | método que recebe um `int` e devolve um `bool` | `bool pagar(int valor);` |
| `alvo: const Alvo&` | os tipos ficam como no C++ (referência, ponteiro, `const`) | `const Alvo& alvo` |
| `limite: int = SEM_LIMITE` | parâmetro com valor padrão | `int limite = SEM_LIMITE` |
| `LIMITE: int = 7 {const}` | constante da classe | `const int LIMITE = 7;` |
| *itálico* ou `{abstract}` | método virtual puro; a classe é **abstrata** (não pode ter objetos) | `virtual ... = 0;` |
| `«virtual»` | método virtual com corpo (a filha pode trocar) | `virtual ...` |
| `«override»` | a filha troca o método da mãe | `... override;` |
| `«signal»` / `«slot»` | sinal e slot do Qt | `signals:` / `slots:` |
| `«livre»` | função fora da classe, declarada no mesmo cabeçalho | `ostream& operator<<(...)` |

**Nas fichas**, os métodos aparecem em grupos: *ações* mudam o objeto; *consultas* só leem (são `const` no C++); *getters* só devolvem um atributo. Nos diagramas, os getters simples ficam de fora para as caixas não crescerem demais.

**Notação das ligações** entre classes:

| Desenho | Nome | Quer dizer | Exemplo |
| --- | --- | --- | --- |
| Losango cheio ◆ | Composição | O todo cria e destrói a parte; a parte não existe sozinha | `Jogador` ◆ `Mesa` |
| Losango vazio ◇ | Agregação | O todo só guarda um ponteiro; não é dono | `Mesa` ◇ `Criatura` |
| Linha simples | Associação | Um conhece o outro (ponteiro ou referência), sem posse | `Partida` — `Catalogo` |
| Seta com triângulo vazado | Herança | A filha "é um tipo de" mãe | `Criatura` → `Carta` |
| Tracejada com seta aberta | Uso (dependência) | Recebe como parâmetro e não guarda | `Efeito` ⇢ `Alvo` |

Os números nas pontas são as **multiplicidades**: `1` (exatamente um), `0..1` (no máximo um), `0..*` (qualquer quantidade), `0..7` (de zero a sete).

## 1. Visão geral: as três camadas

O projeto tem **22 classes de modelo e persistência**, **14 classes de interface** e **12 enumerações** (`enum class`): 9 do modelo e 3 da interface. Elas ficam em três camadas:

| Camada | Pasta | O que faz | Pode depender de |
| --- | --- | --- | --- |
| Modelo | `src/modelo/` | Regras do jogo: turnos, cartas, combate, efeitos e a IA | Só C++ padrão. Única exceção: o `GeradorAleatorio` usa o `QRandomGenerator` (DP06) |
| Persistência | `src/persistencia/` | Lê `cartas.txt` e `herois.txt`; lê e grava `historico.txt` e `opcoes.txt` | Modelo, `<fstream>` e `<sstream>` |
| Interface | `src/interface/` | Mostra o estado, recebe os cliques e controla os tempos (relógio e pausa da IA) | Modelo, persistência e Qt Widgets |

**A regra mais importante:** a interface conhece o modelo, mas o modelo não conhece a interface. Por isso as regras podem ser testadas no terminal (`mitomagia_testes`), sem abrir janela nenhuma (DP11).

![Diagrama 1: as camadas e as dependências entre elas](uml/diagramas/01_camadas.png)

## 2. Os 10 diagramas

Cada diagrama mostra poucas classes, com um assunto só. A coluna "Repare" diz o conceito de POO que ele ajuda a enxergar.

| Diagrama | O que mostra | Repare |
| --- | --- | --- |
| [1. Camadas](uml/diagramas/01_camadas.png) | Os pacotes `interface`, `modelo` e `persistencia` e as bibliotecas usadas | O modelo não depende da interface |
| [2. Mapa do modelo](uml/diagramas/02_mapa_do_modelo.png) | As 22 classes de modelo e persistência, só com o nome, e todas as ligações | Onde fica cada classe antes de ver os detalhes |
| [3. A partida](uml/diagramas/03_a_partida.png) | `Partida`, `Jogador`, `JogadorHumano`, `JogadorIA`, `LogPartida`, `GeradorAleatorio` e `EventoBatalha` | Classe abstrata `Jogador` e as duas filhas; a `Partida` compõe tudo o que a partida usa |
| [4. O lado de um jogador](uml/diagramas/04_o_lado_de_um_jogador.png) | `Jogador`, `Heroi`, `Tesouro`, `ModificadorRenda`, `PilhaDeCartas` e `Mesa` | Composição (◆) e agregação (◇) lado a lado: quem é dono das cartas (DP01) |
| [5. As cartas](uml/diagramas/05_as_cartas.png) | `Carta`, `Criatura`, `Feitico`, `Atributos` e `Efeito` | Classe abstrata, métodos virtuais puros e `override` |
| [6. Efeitos, alvos e eventos](uml/diagramas/06_efeitos_alvos_e_eventos.png) | `Efeito`, `Alvo`, `EventoBatalha`, `Atributos`, `Criatura` e `Heroi` | Classes de valor e sobrecarga de construtores |
| [7. Persistência](uml/diagramas/07_persistencia.png) | `Catalogo`, `Historico`, `RegistroPartida` e `Opcoes` | Quem lê e grava cada arquivo |
| [8. Enumerações](uml/diagramas/08_enumeracoes.png) | As 9 `enum class` do modelo | Conjuntos fechados de valores, sem números mágicos |
| [9. Janela e telas](uml/diagramas/09_janela_e_telas.png) | `JanelaPrincipal`, `TelaComFundo` e as 7 telas | Classe abstrata também na interface; herança em três níveis |
| [10. Componentes da interface](uml/diagramas/10_componentes_da_interface.png) | `TelaPartida`, `WidgetCarta`, `BalaoDeValor`, `BalaoDeFala`, `RotuloClicavel` e `DialogoManual` | Classes próprias que herdam de widgets do Qt |

![Diagrama 2: mapa do modelo, só com os nomes das classes](uml/diagramas/02_mapa_do_modelo.png)

## 3. Como as classes conversam

Os diagramas mostram as classes paradas. Esta seção mostra os objetos trabalhando juntos.

### 3.1 Uma jogada: o humano joga uma carta

1. O jogador clica numa carta da mão. O `WidgetCarta` emite o sinal `clicada()`, ligado ao slot `TelaPartida::cartaClicada()`.
2. A tela pergunta à `Partida` se a jogada é possível (`podeJogarCarta`) e destaca os alvos válidos. A tela não sabe as regras: ela só pergunta (DP11).
3. O jogador clica no alvo. A tela chama `Partida::jogarCarta(indiceMao, alvo)`.
4. A `Partida` confere de novo, cobra as Dracmas (`Tesouro::pagar`), tira a carta da mão e chama `carta->jogar(*this, jogador, alvo)`.
5. **Polimorfismo:** a `Partida` não sabe o tipo da carta. Se é uma `Criatura`, o `jogar` a coloca na `Mesa`; se é um `Feitico`, aplica os efeitos e manda a carta para o descarte.
6. Cada `Efeito` muda o jogo pela `Partida` (`causarDano`, `curar` ou `aplicarBuff`). A `Partida` aplica a mudança no `Alvo` e registra um `EventoBatalha`.
7. A `Partida` tira as criaturas mortas da mesa e confere se alguém venceu.
8. A tela chama `consumirEventos()`, cria um `BalaoDeValor` para cada evento e se redesenha a partir do estado da `Partida`.

### 3.2 O turno da IA

1. Um `QTimer` da `TelaPartida` chama o slot `executarAcaoIA()` depois da pausa escolhida nas Opções.
2. A tela chama `Partida::executarAcaoAutomatica()`.
3. A `Partida` chama `jogadorDaVez().executarProximaAcao(*this)`. É uma chamada **virtual**: no turno da IA, executa o código do `JogadorIA`.
4. O `JogadorIA` escolhe **uma** ação e a faz pelos mesmos métodos públicos que o humano usa (`jogarCarta`, `atacar`, `usarPoder`). Ele devolve `false` quando não tem mais o que fazer, e a tela encerra o turno.

### 3.3 Quem cria e quem destrói (posse de memória)

| Objeto | Quem cria | Quem destrói | Como |
| --- | --- | --- | --- |
| `Partida` | `JanelaPrincipal` (ao começar) | `JanelaPrincipal` (ao voltar ao menu) | `new` / `delete`; antes, as telas chamam `desligar()` e esquecem o ponteiro |
| `JogadorHumano` e `JogadorIA` | `Partida` | `Partida`, no destrutor | `new` / `delete`, pelo ponteiro da mãe (destrutor virtual) |
| Cartas do deck | `Catalogo::montarDeck`, com `clonar()` | O `Jogador` dono, no destrutor | `new` / `delete`; mão, deck, descarte e mesa só guardam ponteiros (DP01) |
| Modelos das cartas | `Catalogo::carregar` | `Catalogo`, no destrutor | `new` / `delete` |
| Herói, Tesouro, pilhas, mesa, log, gerador | Junto com o dono | Junto com o dono | Membros por valor (composição) |
| `Efeito`, `Atributos`, `Alvo`, `EventoBatalha`, `ModificadorRenda` | Quem precisa | Automático | Valores, copiados como um `int` |
| Telas e widgets | `JanelaPrincipal` e as telas | O Qt, pelo parent | Posse por parent do Qt, separada do `new`/`delete` do modelo |
| `BalaoDeValor` | `TelaPartida` | Ele mesmo, no fim da animação | `deleteLater()` |

## 4. Fichas das classes

Cada ficha tem: para que a classe serve, o que ela mostra de POO, as ligações e **todos** os membros, agrupados. Nas telas, os widgets internos e os auxiliares privados aparecem só pelo nome; as assinaturas estão no `.h`.

### 4.1 A partida

#### Partida

`src/modelo/Partida.h`

O juiz do jogo. Controla os turnos, confere e aplica as regras, guarda o log e os eventos de batalha e decide quem venceu. A interface e a IA só mudam o jogo por métodos públicos dela.

- **Mostra de POO:** Composição (cria e destrói os dois jogadores); sobrecarga (`atacar`, `podeAtacar`, getters const e não const); objeto não copiável; polimorfismo em `executarAcaoAutomatica()`.
- **Relações:** Compõe 2 `Jogador` (um `JogadorHumano` e um `JogadorIA`), 1 `LogPartida`, 1 `GeradorAleatorio` e 0..* `EventoBatalha`. Usa o `Catalogo` para montar os decks (associação: o catálogo vive na `JanelaPrincipal`).

| Grupo | Membros |
| --- | --- |
| Construtores | `+Partida(catalogo: Catalogo&, personagem: const string&)` · `+Partida(catalogo: Catalogo&, personagem: const string&, semente: int)` · `+~Partida()` |
| Atributos | `-humano: Jogador*` · `-ia: Jogador*` · `-daVez: int` · `-turno: int` · `-resultado: ResultadoPartida` · `-log: LogPartida` · `-gerador: GeradorAleatorio` · `-catalogo: Catalogo&` · `-eventos: vector<EventoBatalha>` |
| Constantes (`const`) | `-CARTAS_INICIAIS: int = 3 {const}` · `-BONUS_SEGUNDO_MINIMO: int = 1 {const}` · `-BONUS_SEGUNDO_MAXIMO: int = 2 {const}` · `-INDICE_HUMANO: int = 0 {const}` · `-INDICE_IA: int = 1 {const}` |
| Ações (mudam o estado) | `+iniciar(): void` · `+trocarCartasMulligan(jogador: Jogador&, indice: int): void` · `+iniciarTurno(): void` · `+encerrarTurno(): void` · `+desistir(): void` · `+jogarCarta(indiceMao: int, alvo: const Alvo&): bool` · `+atacar(atacante: int, defensor: int): bool` · `+atacar(atacante: int): bool` · `+usarPoder(alvo: const Alvo&): bool` · `+comprarCarta(jogador: Jogador&): void` · `+executarAcaoAutomatica(): bool` · `+causarDano(autor: Jogador&, alvo: const Alvo&, dano: int): int` · `+curar(alvo: const Alvo&, quantidade: int): int` · `+aplicarBuff(criatura: Criatura&, bonus: const Atributos&): void` · `+consumirEventos(): vector<EventoBatalha>` |
| Consultas (`const`: só leem) | `+podeJogarCarta(indiceMao: int, alvo: const Alvo&): bool` · `+podeAtacar(atacante: int, defensor: int): bool` · `+podeAtacar(atacante: int): bool` · `+podeUsarPoder(alvo: const Alvo&): bool` · `+alvoEstaEmJogo(alvo: const Alvo&): bool` · `+ehVezDoHumano(): bool` · `+terminou(): bool` |
| Acesso (getters) | `+getHumano(): Jogador&` · `+getHumano(): const Jogador&` · `+getIA(): Jogador&` · `+getIA(): const Jogador&` · `+jogadorDaVez(): Jogador&` · `+jogadorDaVez(): const Jogador&` · `+adversarioDe(jogador: const Jogador&): Jogador&` · `+adversarioDe(jogador: const Jogador&): const Jogador&` · `+getTurno(): int` · `+getResultado(): ResultadoPartida` · `+getSemente(): int` · `+getLog(): LogPartida&` · `+getLog(): const LogPartida&` |
| Auxiliares privados | `-criarJogadores(personagem: const string&): void` · `-resolverMortes(): void` · `-resolverMortesDe(jogador: Jogador&): bool` · `-nomeComDono(criatura: const Criatura&, dono: const Jogador&): string` · `-verificarFim(): void` · `-registrarDano(alvo: const Alvo&, vidaAntes: int, escudoAntes: int, protegidoAntes: bool): void` · `-pertenceA(alvo: const Alvo&, jogador: const Jogador&): bool` |
| Cópia bloqueada (privados, sem corpo) | `-Partida(outra: const Partida&)` · `-operator=(outra: const Partida&): Partida&` |

#### Jogador «abstrata»

`src/modelo/Jogador.h`

Tudo o que pertence a um lado da mesa: herói, Dracmas, deck, mão, descarte e mesa. É o único dono das suas cartas (DP01). Classe abstrata: não existe um "jogador genérico", só o humano e a IA.

- **Mostra de POO:** Classe abstrata (3 métodos virtuais puros); destrutor virtual; composição; dono de memória (`new`/`delete`); objeto não copiável; sobrecarga por const nos getters.
- **Relações:** Compõe 1 `Heroi`, 1 `Tesouro`, 3 `PilhaDeCartas` (deck, mão e descarte), 1 `Mesa` e 0..* `Carta` (dono). Filhas: `JogadorHumano` e `JogadorIA`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Jogador(nome: const string&, heroi: const Heroi&)` · `«virtual» +~Jogador()` |
| Atributos | `-nome: string` · `-heroi: Heroi` · `-tesouro: Tesouro` · `-deck: PilhaDeCartas` · `-mao: PilhaDeCartas` · `-descarte: PilhaDeCartas` · `-mesa: Mesa` · `-cartas: vector<Carta*>` · `-danoCausado: int` · `-cartasJogadas: int` |
| Constantes (`const`) | `-LIMITE_MAO: int = 10 {const}` |
| Virtuais (polimorfismo) | `+executarProximaAcao(partida: Partida&): bool {abstract}` · `+fazerMulligan(partida: Partida&): void {abstract}` · `+controladoPorIA(): bool {abstract}` |
| Ações (mudam o estado) | `+receberCarta(carta: Carta*): void` · `+comprarCarta(gerador: GeradorAleatorio&): void` · `+registrarDanoCausado(dano: int): void` · `+registrarCartaJogada(): void` |
| Consultas (`const`: só leem) | `+precisaRefazerDeck(): bool` · `+estaDerrotado(): bool` · `+quantidadeCartas(): int` |
| Acesso (getters) | `+getDanoCausado(): int` · `+getCartasJogadas(): int` · `+getNome(): const string&` · `+getHeroi(): Heroi&` · `+getHeroi(): const Heroi&` · `+getTesouro(): Tesouro&` · `+getTesouro(): const Tesouro&` · `+getDeck(): PilhaDeCartas&` · `+getDeck(): const PilhaDeCartas&` · `+getMao(): PilhaDeCartas&` · `+getMao(): const PilhaDeCartas&` · `+getDescarte(): PilhaDeCartas&` · `+getDescarte(): const PilhaDeCartas&` · `+getMesa(): Mesa&` · `+getMesa(): const Mesa&` |
| Cópia bloqueada (privados, sem corpo) | `-Jogador(outro: const Jogador&)` · `-operator=(outro: const Jogador&): Jogador&` |

#### JogadorHumano

`src/modelo/JogadorHumano.h` · herda de `Jogador`

O lado de quem está jogando. As ações vêm dos cliques na tela, então os métodos polimórficos não fazem nada sozinhos.

- **Mostra de POO:** Herança e `override`.
- **Relações:** Filha de `Jogador`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+JogadorHumano(nome: const string&, heroi: const Heroi&)` |
| Virtuais (polimorfismo) | `«override» +executarProximaAcao(partida: Partida&): bool` · `«override» +fazerMulligan(partida: Partida&): void` · `«override» +controladoPorIA(): bool` |

#### JogadorIA

`src/modelo/JogadorIA.h` · herda de `Jogador`

O adversário controlado pelo computador. Decide por regras fixas e faz **uma ação por chamada** (DP05), para a tela poder mostrar uma pausa entre as jogadas.

- **Mostra de POO:** Herança e `override`; métodos privados auxiliares (cada regra de decisão num método).
- **Relações:** Filha de `Jogador`. Age pelos mesmos métodos públicos da `Partida` que o humano usa.

| Grupo | Membros |
| --- | --- |
| Construtores | `+JogadorIA(nome: const string&, heroi: const Heroi&)` |
| Constantes (`const`) | `-CUSTO_MINIMO_TROCA: int = 5 {const}` · `-ATAQUE_AO_HEROI: int = -1 {const}` · `-NENHUMA: int = -1 {const}` |
| Virtuais (polimorfismo) | `«override» +executarProximaAcao(partida: Partida&): bool` · `«override» +fazerMulligan(partida: Partida&): void` · `«override» +controladoPorIA(): bool` |
| Auxiliares privados | `-escolherCarta(partida: Partida&, alvoEscolhido: Alvo&): int` · `-escolherAlvo(partida: Partida&, carta: const Carta&): Alvo` · `-escolherAtaque(partida: Partida&, atacante: int&, defensor: int&): bool` · `-alvoParaDano(inimigo: Jogador&, dano: int, podeSerHeroi: bool): Alvo` · `-alvoParaCura(): Alvo` · `-alvoParaBuff(): Alvo` · `-provocarMaisFraco(mesaInimiga: const Mesa&): int` · `-trocaVantajosa(atacante: const Criatura&, mesaInimiga: const Mesa&): int` · `-morreCom(criatura: const Criatura&, dano: int): bool` |

#### LogPartida

`src/modelo/LogPartida.h`

A lista de frases do que aconteceu ("Zeus joga Raio"), mostrada no canto da tela da partida.

- **Mostra de POO:** Encapsulamento de um `vector<string>`.
- **Relações:** Parte da `Partida` (composição).

| Grupo | Membros |
| --- | --- |
| Atributos | `-linhas: vector<string>` |
| Ações (mudam o estado) | `+registrar(linha: const string&): void` |
| Consultas (`const`: só leem) | `+ultimas(n: int): vector<string>` · `+quantidade(): int` |

#### GeradorAleatorio

`src/modelo/GeradorAleatorio.h`

O único lugar do jogo que sorteia números. Com a mesma semente, a partida se repete igual, o que ajuda nos testes e na demonstração.

- **Mostra de POO:** Encapsulamento (esconde o `QRandomGenerator`, DP06); sobrecarga de construtores.
- **Relações:** Parte da `Partida`. Usado por `PilhaDeCartas::embaralhar`, `Jogador::comprarCarta` e `Catalogo::heroiAleatorio`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+GeradorAleatorio()` · `+GeradorAleatorio(semente: int)` |
| Atributos | `-semente: int` · `-motor: QRandomGenerator` |
| Ações (mudam o estado) | `+inteiro(minimo: int, maximo: int): int` |
| Acesso (getters) | `+getSemente(): int` |

#### EventoBatalha

`src/modelo/EventoBatalha.h`

Uma mudança de número que a tela deve mostrar num balão: dano na vida ou no escudo, cura, bônus ou Proteção perdida. A `Partida` cria um evento a cada mudança e a tela busca a lista depois de cada ação.

- **Mostra de POO:** Classe de valor (sem herança, copiada como um `int`); sobrecarga de construtores (um para números, outro para bônus).
- **Relações:** Guarda 1 `Alvo` e 1 `Atributos` (composição por valor). Fica em 0..* dentro da `Partida`. Ajuste do DP07 na seção 7.

| Grupo | Membros |
| --- | --- |
| Construtores | `+EventoBatalha(alvo: const Alvo&, tipo: TipoEventoBatalha, quantidade: int)` · `+EventoBatalha(alvo: const Alvo&, bonus: const Atributos&)` |
| Atributos | `-alvo: Alvo` · `-tipo: TipoEventoBatalha` · `-quantidade: int` · `-bonus: Atributos` |
| Consultas (`const`: só leem) | `+texto(): string` |
| Acesso (getters) | `+getAlvo(): const Alvo&` · `+getTipo(): TipoEventoBatalha` · `+getQuantidade(): int` · `+getBonus(): const Atributos&` |

### 4.2 O lado de um jogador

#### Heroi

`src/modelo/Heroi.h`

O personagem do jogador (Zeus, Hércules, Cronos…), com vida, escudo e poder. As três classes de herói só mudam os números, que vêm do `herois.txt` (DP03).

- **Mostra de POO:** Encapsulamento: a regra do escudo fica dentro de `receberDano()`.
- **Relações:** Parte do `Jogador` e do `Catalogo` (composição por valor). O `Alvo` pode apontar para ele.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Heroi(personagem: const string&, classe: ClasseHeroi, vida: int, escudo: int, danoPoder: int, custoPoder: int)` |
| Atributos | `-personagem: string` · `-classe: ClasseHeroi` · `-vida: int` · `-vidaMaxima: int` · `-escudo: int` · `-danoPoder: int` · `-custoPoder: int` · `-poderUsado: bool` |
| Ações (mudam o estado) | `+receberDano(dano: int): int` · `+curar(quantidade: int): void` · `+marcarPoderUsado(): void` · `+novoTurno(): void` |
| Consultas (`const`: só leem) | `+podeUsarPoder(dracmas: int): bool` · `+estaVivo(): bool` · `+foiPoderUsado(): bool` |
| Acesso (getters) | `+getPersonagem(): const string&` · `+getClasse(): ClasseHeroi` · `+getVida(): int` · `+getVidaMaxima(): int` · `+getEscudo(): int` · `+getDanoPoder(): int` · `+getCustoPoder(): int` |

#### Tesouro

`src/modelo/Tesouro.h`

As Dracmas de um jogador: estoque, renda por turno e os efeitos que aumentam ou reduzem a renda.

- **Mostra de POO:** Encapsulamento: `pagar()` recusa se faltar dinheiro, ninguém mexe no estoque por fora (DP09).
- **Relações:** Parte do `Jogador`. Compõe 0..* `ModificadorRenda`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Tesouro()` |
| Atributos | `-estoque: int` · `-renda: int` · `-modificadores: vector<ModificadorRenda>` |
| Constantes (`const`) | `-RENDA_MAXIMA: int = 6 {const}` · `-RENDA_MINIMA: int = 1 {const}` · `-ESTOQUE_MAXIMO: int = 10 {const}` |
| Ações (mudam o estado) | `+iniciarTurno(): void` · `+pagar(valor: int): bool` · `+receber(valor: int): void` · `+retirar(valor: int): int` · `+adicionarModificador(modificador: const ModificadorRenda&): void` · `+removerModificadoresDe(origem: const Criatura*): void` |
| Consultas (`const`: só leem) | `+rendaEfetiva(): int` |
| Acesso (getters) | `+getEstoque(): int` · `+getRenda(): int` · `+getModificadores(): const vector<ModificadorRenda>&` |

#### ModificadorRenda

`src/modelo/ModificadorRenda.h`

Um efeito de renda ativo: +1 ou −1 Dracma por N turnos, ou enquanto uma criatura estiver na mesa.

- **Mostra de POO:** Classe de valor; sobrecarga de construtores (por turnos ou por criatura de origem).
- **Relações:** Parte do `Tesouro`. Aponta para a `Criatura` de origem (associação 0..1, sem posse).

| Grupo | Membros |
| --- | --- |
| Construtores | `+ModificadorRenda(valor: int, turnos: int)` · `+ModificadorRenda(valor: int, origem: const Criatura*)` |
| Atributos | `-valor: int` · `-turnosRestantes: int` · `-origem: const Criatura*` |
| Ações (mudam o estado) | `+passarTurno(): bool` |
| Consultas (`const`: só leem) | `+ehEnquantoNaMesa(): bool` |
| Acesso (getters) | `+getValor(): int` · `+getTurnosRestantes(): int` · `+getOrigem(): const Criatura*` |

#### PilhaDeCartas

`src/modelo/PilhaDeCartas.h`

Uma sequência de cartas com limite opcional. A mesma classe serve para o deck, a mão (limite 10) e o descarte (DP04).

- **Mostra de POO:** Agregação: guarda ponteiros, não é dona das cartas (DP01); parâmetro padrão no construtor; embaralhamento Fisher-Yates feito à mão.
- **Relações:** Parte do `Jogador` (3 instâncias). Agrega 0..* `Carta`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+PilhaDeCartas(limite: int = SEM_LIMITE)` |
| Atributos | `-cartas: vector<Carta*>` · `-limite: int` |
| Ações (mudam o estado) | `+adicionar(carta: Carta*): bool` · `+retirarTopo(): Carta*` · `+remover(indice: int): Carta*` · `+substituir(indice: int, nova: Carta*): Carta*` · `+embaralhar(gerador: GeradorAleatorio&): void` · `+transferirTudoPara(destino: PilhaDeCartas&): void` |
| Consultas (`const`: só leem) | `+quantidade(): int` · `+cartaEm(indice: int): Carta*` · `+contem(carta: const Carta*): bool` · `+estaVazia(): bool` · `+estaCheia(): bool` |
| Acesso (getters) | `+getLimite(): int` |
| Auxiliares privados | `-indiceValido(indice: int): bool` |

#### Mesa

`src/modelo/Mesa.h`

As criaturas em campo de um jogador, até 7.

- **Mostra de POO:** Agregação: guarda ponteiros, não é dona das criaturas (DP01).
- **Relações:** Parte do `Jogador`. Agrega 0..7 `Criatura`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Mesa()` |
| Atributos | `-criaturas: vector<Criatura*>` |
| Constantes (`const`) | `-LIMITE: int = 7 {const}` |
| Ações (mudam o estado) | `+adicionar(criatura: Criatura*): bool` · `+remover(indice: int): Criatura*` · `+novoTurno(): void` |
| Consultas (`const`: só leem) | `+temProvocar(): bool` · `+estaCheia(): bool` · `+estaVazia(): bool` · `+quantidade(): int` · `+criaturaEm(indice: int): Criatura*` · `+contem(criatura: const Criatura*): bool` |

### 4.3 As cartas

#### Carta «abstrata»

`src/modelo/Carta.h`

O que toda carta tem: id, nome, custo, classe, arte, frase e efeitos. Classe abstrata: cada tipo de carta diz como é jogado.

- **Mostra de POO:** Classe abstrata com 5 métodos virtuais puros; destrutor virtual; polimorfismo (`jogar`, `podeSerJogada`, `clonar`…); sobrecarga de operadores (`==`, `<<`).
- **Relações:** Compõe 0..* `Efeito` (valores). Filhas: `Criatura` e `Feitico`. Recebe `Partida`, `Jogador` e `Alvo` como parâmetro (uso).

| Grupo | Membros |
| --- | --- |
| Construtores | `+Carta(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)` · `«virtual» +~Carta()` |
| Atributos | `-id: string` · `-nome: string` · `-caminhoArte: string` · `-frase: string` · `-custo: int` · `-classe: ClasseCarta` · `-efeitos: vector<Efeito>` |
| Virtuais (polimorfismo) | `+jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void {abstract}` · `+podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool {abstract}` · `+tipo(): TipoCarta {abstract}` · `+descricaoTipo(): string {abstract}` · `+clonar(): Carta* {abstract}` · `«virtual» +texto(): string` · `«virtual» +getAtributos(): Atributos` |
| Ações (mudam o estado) | `+setFrase(novaFrase: const string&): void` · `+adicionarEfeito(efeito: const Efeito&): void` |
| Consultas (`const`: só leem) | `+precisaDeAlvo(gatilho: Gatilho): bool` · `+operator==(outra: const Carta&): bool` |
| Acesso (getters) | `+getFrase(): const string&` · `+getEfeitos(): const vector<Efeito>&` · `+getId(): const string&` · `+getNome(): const string&` · `+getCaminhoArte(): const string&` · `+getCusto(): int` · `+getClasse(): ClasseCarta` |

#### Criatura

`src/modelo/Criatura.h` · herda de `Carta`

Carta que vai para a mesa, ataca e recebe dano. Monstro e Lacaio são só uma categoria, não subclasses (DP02).

- **Mostra de POO:** Herança e `override`; sobrecarga (`atacar` uma criatura ou um herói); parâmetro por referência para devolver um segundo valor (`danoSofrido`).
- **Relações:** Filha de `Carta`. Compõe 1 `Atributos` (os valores de fábrica, para `reiniciar()`). A `Mesa` guarda ponteiros para ela; o `Alvo` e o `ModificadorRenda` podem apontar para ela.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Criatura(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&, categoria: CategoriaCriatura, base: const Atributos&, provocar: bool, investida: bool, protecao: bool)` |
| Atributos | `-categoria: CategoriaCriatura` · `-base: Atributos` · `-ataque: int` · `-vida: int` · `-vidaMaxima: int` · `-provocar: bool` · `-investida: bool` · `-protecao: bool` · `-protecaoAtiva: bool` · `-jaAtacou: bool` · `-entrouNesteTurno: bool` |
| Virtuais (polimorfismo) | `«override» +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void` · `«override» +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool` · `«override» +tipo(): TipoCarta` · `«override» +descricaoTipo(): string` · `«override» +clonar(): Carta*` · `«override» +texto(): string` · `«override» +getAtributos(): Atributos` |
| Ações (mudam o estado) | `+atacar(defensor: Criatura&, danoSofrido: int&): int` · `+atacar(heroi: Heroi&): int` · `+receberDano(dano: int): int` · `+curar(quantidade: int): void` · `+aplicarBuff(bonus: const Atributos&): void` · `+novoTurno(): void` · `+reiniciar(): void` |
| Consultas (`const`: só leem) | `+podeAtacar(): bool` · `+estaViva(): bool` · `+temProvocar(): bool` · `+temInvestida(): bool` · `+temProtecao(): bool` · `+estaProtegida(): bool` |
| Acesso (getters) | `+getCategoria(): CategoriaCriatura` · `+getBase(): const Atributos&` · `+getAtaque(): int` · `+getVida(): int` · `+getVidaMaxima(): int` · `+getJaAtacou(): bool` · `+getEntrouNesteTurno(): bool` |

#### Feitico

`src/modelo/Feitico.h` · herda de `Carta`

Carta de efeito imediato: aplica os efeitos e vai para o descarte.

- **Mostra de POO:** Herança e `override`. O nome `precisaDeAlvoAoJogar()` evita esconder o `Carta::precisaDeAlvo(Gatilho)` da classe mãe (ocultação de nome).
- **Relações:** Filha de `Carta`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Feitico(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)` |
| Virtuais (polimorfismo) | `«override» +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void` · `«override» +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool` · `«override» +tipo(): TipoCarta` · `«override» +descricaoTipo(): string` · `«override» +clonar(): Carta*` |
| Consultas (`const`: só leem) | `+precisaDeAlvoAoJogar(): bool` |

#### Atributos

`src/modelo/Atributos.h`

Um par ataque/vida. Somar dois `Atributos` é aplicar um bônus.

- **Mostra de POO:** Classe de valor; sobrecarga de operadores (`+` e `==`); parâmetros padrão.
- **Relações:** Parte de `Criatura`, `Efeito` e `EventoBatalha` (composição por valor).

| Grupo | Membros |
| --- | --- |
| Construtores | `+Atributos(ataque: int = 0, vida: int = 0)` |
| Atributos | `-ataque: int` · `-vida: int` |
| Consultas (`const`: só leem) | `+operator+(outro: const Atributos&): Atributos` · `+operator==(outro: const Atributos&): bool` |
| Acesso (getters) | `+getAtaque(): int` · `+getVida(): int` |

### 4.4 Efeitos e alvos

#### Efeito

`src/modelo/Efeito.h`

Um efeito de carta (dano, cura, comprar carta, Dracmas, bônus, renda), com o gatilho (quando dispara) e o tipo de alvo. É um valor guardado na carta (DP08).

- **Mostra de POO:** Classe de valor; sobrecarga de construtores (bônus tem construtor próprio); parâmetros padrão; sobrecarga do `<<`.
- **Relações:** Parte da `Carta` (0..*). Compõe 1 `Atributos` (o bônus). Usa `Alvo` e `Partida` como parâmetros.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Efeito(tipo: TipoEfeito, valor: int, gatilho: Gatilho, alvo: TipoAlvo, duracao: int = 0)` · `+Efeito(bonus: const Atributos&, gatilho: Gatilho, alvo: TipoAlvo)` |
| Atributos | `-tipo: TipoEfeito` · `-valor: int` · `-bonus: Atributos` · `-gatilho: Gatilho` · `-alvo: TipoAlvo` · `-duracao: int` |
| Ações (mudam o estado) | `+aplicar(partida: Partida&, dono: Jogador&, alvoEscolhido: const Alvo&, origem: const Criatura* = nullptr): void (const)` |
| Consultas (`const`: só leem) | `+precisaDeAlvo(): bool` · `+alvoEhValido(partida: const Partida&, dono: const Jogador&, alvoEscolhido: const Alvo&): bool` · `+existeAlvoValido(partida: const Partida&, dono: const Jogador&): bool` · `+texto(): string` |
| Acesso (getters) | `+getTipo(): TipoEfeito` · `+getValor(): int` · `+getBonus(): const Atributos&` · `+getGatilho(): Gatilho` · `+getTipoAlvo(): TipoAlvo` · `+getDuracao(): int` |
| Auxiliares privados | `-textoDoAlvo(): string` · `-textoDoGatilho(): string` |

#### Alvo

`src/modelo/Alvo.h`

Quem recebe uma ação: uma criatura **ou** um herói (ou nenhum). É só uma "etiqueta" com dois ponteiros, sem posse (DP07).

- **Mostra de POO:** Sobrecarga de construtores (`Alvo()`, `Alvo(Criatura&)`, `Alvo(Heroi&)`); evita herança múltipla (DP07).
- **Relações:** Aponta para 0..1 `Criatura` e 0..1 `Heroi` (associação, sem posse). Passado como parâmetro para `Carta`, `Efeito` e `Partida`; guardado só dentro do `EventoBatalha`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Alvo()` · `+Alvo(criatura: Criatura&)` · `+Alvo(heroi: Heroi&)` |
| Atributos | `-criatura: Criatura*` · `-heroi: Heroi*` |
| Ações (mudam o estado) | `+receberDano(dano: int): int (const)` · `+curar(quantidade: int): void (const)` |
| Consultas (`const`: só leem) | `+ehCriatura(): bool` · `+ehHeroi(): bool` · `+ehValido(): bool` · `+vidaAtual(): int` · `+escudoAtual(): int` · `+estaProtegido(): bool` · `+descricao(): string` |
| Acesso (getters) | `+getCriatura(): Criatura*` · `+getHeroi(): Heroi*` |

### 4.5 Persistência

#### Catalogo

`src/persistencia/Catalogo.h`

Lê `dados/cartas.txt` e `dados/herois.txt` e monta o deck de cada jogador: 20 **cópias** (`clonar()`), 10 de cartas neutras e 10 da classe do herói.

- **Mostra de POO:** Dono de memória (faz `delete` dos modelos); objeto não copiável; polimorfismo (`clonar()` copia sem saber o tipo); validação antes do `new`.
- **Relações:** Compõe 0..* `Carta` (os modelos) e 0..* `Heroi`. Vive na `JanelaPrincipal`; a `Partida` o usa.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Catalogo()` · `+~Catalogo()` |
| Atributos | `-modelos: vector<Carta*>` · `-herois: vector<Heroi>` |
| Constantes (`const`) | `-TAMANHO_DECK: int = 20 {const}` · `-CARTAS_NEUTRAS_POR_DECK: int = 10 {const}` · `-CARTAS_DA_CLASSE_POR_DECK: int = TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK {const}` |
| Ações (mudam o estado) | `+carregar(arquivoCartas: const string&, arquivoHerois: const string&): bool` · `+adicionarModelo(modelo: Carta*): void` · `+adicionarHeroi(heroi: const Heroi&): void` · `+montarDeck(jogador: Jogador&, classe: ClasseHeroi): void (const)` |
| Consultas (`const`: só leem) | `+heroiPorNome(personagem: const string&): Heroi` · `+heroiAleatorio(gerador: GeradorAleatorio&): Heroi` · `+quantidadeModelos(): int` · `+modeloEm(indice: int): const Carta*` · `+quantidadeHerois(): int` · `+heroiEm(indice: int): const Heroi&` |
| Auxiliares privados | `-classeDasCartas(classe: ClasseHeroi): ClasseCarta` · `-heroiVazio(): Heroi` · `-carregarCartas(arquivo: const string&): bool` · `-carregarHerois(arquivo: const string&): bool` · `-lerCarta(campos: const vector<string>&, motivo: string&): Carta*` · `-lerPalavrasChave(campo: const string&, provocar: bool&, investida: bool&, protecao: bool&, motivo: string&): bool` · `-lerEfeitos(campo: const string&, tipo: TipoCarta, efeitos: vector<Efeito>&, motivo: string&): bool` · `-lerEfeito(texto: const string&, tipo: TipoCarta, efeitos: vector<Efeito>&, motivo: string&): bool` · `-lerClasse(campos: const vector<string>&, classes: vector<Heroi>&, motivo: string&): bool` · `-lerPersonagem(campos: const vector<string>&, classes: const vector<Heroi>&, motivo: string&): bool` · `-existeModelo(id: const string&): bool` · `-existeHeroi(personagem: const string&): bool` |
| Cópia bloqueada (privados, sem corpo) | `-Catalogo(outro: const Catalogo&)` · `-operator=(outro: const Catalogo&): Catalogo&` |

#### Historico

`src/persistencia/Historico.h`

As partidas já jogadas (`historico.txt`) e as estatísticas por classe e por herói. Também responde se a pasta permite gravar, para a janela avisar antes da primeira partida.

- **Mostra de POO:** Sobrecarga (`vitorias` por classe ou por personagem).
- **Relações:** Compõe 0..* `RegistroPartida`. Vive na `JanelaPrincipal`.

| Grupo | Membros |
| --- | --- |
| Atributos | `-registros: vector<RegistroPartida>` |
| Ações (mudam o estado) | `+registrar(registro: const RegistroPartida&): void` · `+salvar(caminho: const string&): bool (const)` · `+carregar(caminho: const string&): bool` |
| Consultas (`const`: só leem) | `+vitorias(classe: ClasseHeroi): int` · `+derrotas(classe: ClasseHeroi): int` · `+vitorias(personagem: const string&): int` · `+derrotas(personagem: const string&): int` · `+podeGravar(caminho: const string&): bool` · `+quantidade(): int` · `+registroEm(indice: int): const RegistroPartida&` |

#### RegistroPartida

`src/persistencia/RegistroPartida.h`

Uma partida terminada: data, heróis, resultado e turnos. Corresponde a uma linha do `historico.txt`.

- **Mostra de POO:** Sobrecarga de construtores (a partir dos dados ou de uma linha do arquivo); sobrecarga do `<<` para gravar.
- **Relações:** Parte do `Historico`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+RegistroPartida(data: const string&, heroiJogador: const string&, classeJogador: ClasseHeroi, heroiIA: const string&, resultado: ResultadoPartida, turnos: int)` · `+RegistroPartida(linha: const string&)` |
| Atributos | `-data: string` · `-heroiJogador: string` · `-classeJogador: ClasseHeroi` · `-heroiIA: string` · `-resultado: ResultadoPartida` · `-turnos: int` · `-valido: bool` |
| Consultas (`const`: só leem) | `+ehValido(): bool` |
| Acesso (getters) | `+getData(): const string&` · `+getHeroiJogador(): const string&` · `+getClasseJogador(): ClasseHeroi` · `+getHeroiIA(): const string&` · `+getResultado(): ResultadoPartida` · `+getTurnos(): int` |

#### Opcoes

`src/persistencia/Opcoes.h`

As preferências do jogador (`opcoes.txt`): pausa da IA e relógio de 60 s ligado ou não.

- **Mostra de POO:** Encapsulamento: `setPausaIA()` mantém o valor dentro da faixa.
- **Relações:** Vive na `JanelaPrincipal`; a `TelaPartida` lê e altera.

| Grupo | Membros |
| --- | --- |
| Construtores | `+Opcoes()` |
| Atributos | `-pausaIA: int` · `-relogioLigado: bool` |
| Constantes (`const`) | `-PAUSA_IA_PADRAO: int = 1000 {const}` · `-PAUSA_IA_MINIMA: int = 200 {const}` · `-PAUSA_IA_MAXIMA: int = 5000 {const}` · `-RELOGIO_LIGADO_PADRAO: bool = true {const}` |
| Ações (mudam o estado) | `+carregar(caminho: const string&): bool` · `+salvar(caminho: const string&): bool (const)` · `+setPausaIA(milissegundos: int): void` · `+setRelogioLigado(ligado: bool): void` |
| Acesso (getters) | `+getPausaIA(): int` · `+getPausaIAMinima(): int` · `+getPausaIAMaxima(): int` · `+getRelogioLigado(): bool` |

### 4.6 Interface: janela e telas

#### JanelaPrincipal

`src/interface/JanelaPrincipal.h` · herda de `QMainWindow`

A janela do jogo. Troca as telas num `QStackedWidget`, é dona do `Catalogo`, do `Historico`, das `Opcoes` e da `Partida` atual (`new` ao começar, `delete` ao voltar ao menu). Se a pasta do jogo não permite gravar, avisa uma vez por execução.

- **Mostra de POO:** Herança de classe do Qt; composição; sinais e slots nomeados (sem lambdas); parâmetro padrão.
- **Relações:** Compõe `Catalogo`, `Historico`, `Opcoes`, 0..1 `Partida` e as 7 telas.

| Grupo | Membros |
| --- | --- |
| Construtores | `+JanelaPrincipal(semente: int = SEM_SEMENTE, parent: QWidget* = nullptr)` · `«override» +~JanelaPrincipal()` |
| Atributos | `-catalogo: Catalogo` · `-historico: Historico` · `-opcoes: Opcoes` · `-partida: Partida*` · `-semente: int` · `-carregou: bool` · `-avisouSemGravacao: bool` · `-telas: QStackedWidget*` · `-telaMenu: TelaMenu*` · `-telaSelecaoHeroi: TelaSelecaoHeroi*` · `-telaMulligan: TelaMulligan*` · `-telaPartida: TelaPartida*` · `-telaResultado: TelaResultado*` · `-telaHistorico: TelaHistorico*` · `-telaRegras: TelaRegras*` |
| Constantes (`const`) | `-LARGURA_JANELA: int = 1366 {const}` · `-ALTURA_JANELA: int = 768 {const}` |
| Ações (mudam o estado) | `+conferirGravacao(): void` |
| Consultas (`const`: só leem) | `+dadosCarregados(): bool` |
| Slots | `-mostrarMenu(): void` · `-mostrarSelecaoHeroi(): void` · `-mostrarRegras(): void` · `-mostrarHistorico(): void` · `-comecarPartida(personagem: const QString&): void` · `-comecarTurnos(): void` · `-terminarPartida(): void` · `-voltarAoMenu(): void` · `-salvarOpcoes(): void` |
| Auxiliares privados | `-criarTelas(): void` · `-registrarNoHistorico(): void` · `-avisarSemGravacao(): void` · `-liberarPartida(): void` |

#### TelaComFundo «abstrata»

`src/interface/TelaComFundo.h` · herda de `QWidget`

A base de todas as telas: desenha a imagem de fundo (Olimpo ou mesa de mármore) com um véu escuro opcional. Cada tela só diz qual é o seu fundo.

- **Mostra de POO:** Classe abstrata na interface (`caminhoDoFundo()` é virtual pura); método virtual com padrão (`opacidadeDoVeu()`); membros `protected`; herança em vários níveis (`TelaMenu` → `TelaComFundo` → `QWidget`).
- **Relações:** Filha de `QWidget`. Mãe das 7 telas.

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaComFundo(parent: QWidget* = nullptr)` |
| Atributos | `-original: QPixmap` · `-escalada: QPixmap` · `-fundoProcurado: bool` |
| Virtuais (polimorfismo) | `#caminhoDoFundo(): QString {abstract}` · `«virtual» #opacidadeDoVeu(): int` · `«override» #paintEvent(evento: QPaintEvent*): void` · `«override» #resizeEvent(evento: QResizeEvent*): void` |
| Auxiliares privados | `-carregarFundo(): void` · `-escalarFundo(): void` |

#### TelaMenu

`src/interface/TelaMenu.h` · herda de `TelaComFundo`

O menu inicial: Jogar, Regras, Histórico e Sair. O subtítulo abre "O Manual".

- **Mostra de POO:** Herança e `override`; sinais.
- **Relações:** Filha de `TelaComFundo`. Compõe 1 `RotuloClicavel` (o subtítulo) e cria um `DialogoManual` quando clicado.

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaMenu(parent: QWidget* = nullptr)` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #opacidadeDoVeu(): int` |
| Sinais (`signals`) | `jogarPedido(): void` · `regrasPedido(): void` · `historicoPedido(): void` · `sairPedido(): void` |
| Slots | `-abrirManual(): void` |

#### TelaRegras

`src/interface/TelaRegras.h` · herda de `TelaComFundo`

"Como jogar": o resumo das regras, a legenda dos balões e os números das classes, lidos do `Catalogo`.

- **Mostra de POO:** Herança e `override`.
- **Relações:** Filha de `TelaComFundo`. Lê o `Catalogo` (associação).

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaRegras(catalogo: const Catalogo&, parent: QWidget* = nullptr)` |
| Atributos | `-catalogo: const Catalogo&` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #opacidadeDoVeu(): int` |
| Sinais (`signals`) | `voltarPedido(): void` |
| Privados: auxiliares (só os nomes) | `criarBloco` · `textoDasClasses` |

#### TelaSelecaoHeroi

`src/interface/TelaSelecaoHeroi.h` · herda de `TelaComFundo`

A escolha do herói: os 9 personagens, com vida, escudo e poder, por classe.

- **Mostra de POO:** Herança e `override`; sinais e slots.
- **Relações:** Filha de `TelaComFundo`. Lê o `Catalogo`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaSelecaoHeroi(catalogo: const Catalogo&, parent: QWidget* = nullptr)` |
| Atributos | `-catalogo: const Catalogo&` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #opacidadeDoVeu(): int` |
| Sinais (`signals`) | `heroiEscolhido(personagem: const QString&): void` · `voltarPedido(): void` |
| Slots | `-heroiClicado(indice: int): void` |
| Privados: widgets internos (só os nomes) | `grupoHerois` |
| Privados: auxiliares (só os nomes) | `criarBotaoHeroi` · `colunaDaClasse` |

#### TelaMulligan

`src/interface/TelaMulligan.h` · herda de `TelaComFundo`

A mão inicial: o jogador marca as cartas que quer trocar antes do primeiro turno.

- **Mostra de POO:** Herança e `override`; slots nomeados.
- **Relações:** Filha de `TelaComFundo`. Compõe 0..* `WidgetCarta`; aponta para a `Partida` atual (0..1).

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaMulligan(parent: QWidget* = nullptr)` |
| Atributos | `-partida: Partida*` · `-marcadas: vector<bool>` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` |
| Ações (mudam o estado) | `+mostrar(novaPartida: Partida*): void` · `+desligar(): void` |
| Sinais (`signals`) | `mulliganConcluido(): void` |
| Slots | `-cartaClicada(): void` · `-confirmarClicado(): void` |
| Privados: widgets internos (só os nomes) | `cartas` · `linhaCartas` · `confronto` · `quemComeca` |
| Privados: auxiliares (só os nomes) | `prepararWidgets` · `atualizar` |

#### TelaPartida

`src/interface/TelaPartida.h` · herda de `TelaComFundo`

A mesa do jogo: heróis, mesas, mãos, log, relógio do turno e a aba Opções. Só lê o estado e chama métodos públicos da `Partida` (DP11). Depois de cada ação, mostra os balões dos eventos.

- **Mostra de POO:** Herança e `override`; sinais e slots nomeados; `QTimer` sem lambdas; nenhuma regra do jogo dentro da tela.
- **Relações:** Filha de `TelaComFundo`. Aponta para a `Partida` (0..1) e para as `Opcoes`; compõe 0..* `WidgetCarta`, 1 `RotuloClicavel` (o relógio) e 1 `BalaoDeFala`; aponta para 0..* `Carta` (as posições antes da ação); cria `BalaoDeValor` para cada `EventoBatalha`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaPartida(opcoes: Opcoes&, parent: QWidget* = nullptr)` |
| Atributos | `-partida: Partida*` · `-opcoes: Opcoes&` · `-segundosRestantes: int` · `-modo: ModoSelecao` · `-indiceSelecionado: int` · `-linhasDoLog: int` · `-fimAvisado: bool` · `-cartasAntes: vector<const Carta*>` · `-posicoesAntes: vector<QPoint>` |
| Constantes (`const`) | `-SEGUNDOS_POR_TURNO: int = 60 {const}` · `-UM_SEGUNDO_MS: int = 1000 {const}` · `-NENHUM: int = -1 {const}` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #mousePressEvent(evento: QMouseEvent*): void` · `«override» #keyPressEvent(evento: QKeyEvent*): void` |
| Ações (mudam o estado) | `+comecar(novaPartida: Partida*): void` · `+desligar(): void` |
| Sinais (`signals`) | `partidaTerminada(): void` · `opcoesAlteradas(): void` |
| Slots | `-cartaClicada(): void` · `-heroiAliadoClicado(): void` · `-heroiInimigoClicado(): void` · `-poderClicado(): void` · `-encerrarTurnoClicado(): void` · `-desistirClicado(): void` · `-pausaIAAlterada(milissegundos: int): void` · `-relogioAlterado(ligado: bool): void` · `-segundoPassou(): void` · `-executarAcaoIA(): void` · `-relogioClicado(): void` |
| Privados: widgets internos (só os nomes) | `timerTurno` · `timerIA` · `botaoHeroiIA` · `recursosIA` · `fileiraMaoIA` · `maoIA` · `fileiraMesaIA` · `mesaIA` · `rotuloTurno` · `rotuloTempo` · `rotuloMensagem` · `botaoEncerrar` · `fileiraMesaJogador` · `mesaJogador` · `botaoHeroiJogador` · `botaoPoder` · `recursosJogador` · `fileiraMaoJogador` · `maoJogador` · `listaLog` · `campoPausa` · `caixaRelogio` · `rotuloSemente` · `falaDoCronos` |
| Privados: auxiliares (só os nomes) | `criarPainelLateral` · `criarCampo` · `criarQuadro` · `completarFileira` · `esquecerCartas` · `cartaDaMaoClicada` · `criaturaAliadaClicada` · `criaturaInimigaClicada` · `usarAlvo` · `selecionar` · `cancelarSelecao` · `concluirAcao` · `passarTurno` · `agendarIA` · `reiniciarRelogio` · `verificarFim` · `humanoPodeAgir` · `cartaTemJogada` · `criaturaTemAtaque` · `poderTemAlvo` · `alvoValidoParaSelecao` · `alvosEmJogo` · `indiceDoEmissor` · `atualizar` · `atualizarLadoIA` · `atualizarCentro` · `atualizarLadoJogador` · `atualizarLog` · `atualizarHeroi` · `definirArteDoHeroi` · `mostrarMensagem` · `textoDosRecursos` · `estadoDaCriatura` · `guardarPosicoes` · `mostrarEventos` · `posicaoDoAlvo` · `apagarBaloes` |

#### TelaResultado

`src/interface/TelaResultado.h` · herda de `TelaComFundo`

Vitória ou derrota, o resumo da partida e as frases especiais (Aquiles e Ícaro).

- **Mostra de POO:** Herança e `override`.
- **Relações:** Filha de `TelaComFundo`. Aponta para a `Partida` (0..1).

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaResultado(parent: QWidget* = nullptr)` |
| Atributos | `-partida: Partida*` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #opacidadeDoVeu(): int` |
| Ações (mudam o estado) | `+mostrar(novaPartida: Partida*): void` · `+desligar(): void` |
| Sinais (`signals`) | `voltarAoMenuPedido(): void` |
| Privados: widgets internos (só os nomes) | `titulo` · `fraseEspecial` · `confronto` · `resumo` |

#### TelaHistorico

`src/interface/TelaHistorico.h` · herda de `TelaComFundo`

As partidas anteriores e as estatísticas por herói e por classe.

- **Mostra de POO:** Herança e `override`.
- **Relações:** Filha de `TelaComFundo`. Lê o `Historico` e o `Catalogo`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+TelaHistorico(historico: const Historico&, catalogo: const Catalogo&, parent: QWidget* = nullptr)` |
| Atributos | `-historico: const Historico&` · `-catalogo: const Catalogo&` |
| Virtuais (polimorfismo) | `«override» #caminhoDoFundo(): QString` · `«override» #opacidadeDoVeu(): int` |
| Ações (mudam o estado) | `+atualizar(): void` |
| Sinais (`signals`) | `voltarPedido(): void` |
| Privados: widgets internos (só os nomes) | `tabelaPartidas` · `tabelaHerois` · `resumoClasses` |
| Privados: auxiliares (só os nomes) | `preencherPartidas` · `preencherHerois` · `preencherResumoClasses` |

### 4.7 Interface: componentes

#### WidgetCarta

`src/interface/WidgetCarta.h` · herda de `QFrame`

Desenha uma carta (arte ou placeholder, custo, ataque/vida, texto) ou o verso, e avisa quando é clicada.

- **Mostra de POO:** Herança de classe do Qt; `override` de `paintEvent`; sinal.
- **Relações:** Filha de `QFrame`. Aponta para a `Carta` que mostra (0..1, sem posse).

| Grupo | Membros |
| --- | --- |
| Construtores | `+WidgetCarta(carta: const Carta* = nullptr, parent: QWidget* = nullptr)` |
| Atributos | `-carta: const Carta*` · `-arte: QPixmap` · `-destaque: DestaqueCarta` · `-estado: QString` |
| Virtuais (polimorfismo) | `«override» #paintEvent(evento: QPaintEvent*): void` · `«override» #mousePressEvent(evento: QMouseEvent*): void` |
| Ações (mudam o estado) | `+setCarta(novaCarta: const Carta*): void` · `+setDestaque(novoDestaque: DestaqueCarta): void` · `+setEstado(novoEstado: const QString&): void` |
| Acesso (getters) | `+getCarta(): const Carta*` |
| Sinais (`signals`) | `clicada(): void` |
| Privados: auxiliares (só os nomes) | `desenharVerso` · `desenharFrente` · `desenharTopo` · `desenharArte` · `desenharTexto` · `desenharAtributos` · `desenharNumero` · `corDaBorda` · `carregarArte` · `atualizarDica` |

#### BalaoDeValor

`src/interface/BalaoDeValor.h` · herda de `QLabel`

O balão que sobe e some sobre uma carta ou herói ("−3", "+2/+0", "−Proteção"). Apaga a si mesmo no fim da animação.

- **Mostra de POO:** Herança de classe do Qt; posse pelo parent do Qt e `deleteLater()`.
- **Relações:** Filha de `QLabel`. Criado pela `TelaPartida` a partir de um `EventoBatalha`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+BalaoDeValor(texto: const QString&, cor: const QColor&, centro: const QPoint&, atrasoMs: int, parent: QWidget*)` |
| Slots | `-comecar(): void` · `-terminar(): void` |
| Privados: widgets internos (só os nomes) | `transparencia` · `animacao` |

#### BalaoDeFala

`src/interface/BalaoDeFala.h` · herda de `QWidget`

O balão de fala do Cronos (easter egg do relógio).

- **Mostra de POO:** Herança e `override` de `paintEvent`; slot.
- **Relações:** Filha de `QWidget`. Parte da `TelaPartida`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+BalaoDeFala(fala: const QString&, parent: QWidget*)` |
| Atributos | `-fala: QString` |
| Virtuais (polimorfismo) | `«override» #paintEvent(evento: QPaintEvent*): void` |
| Ações (mudam o estado) | `+falarEm(ponta: const QPoint&): void` |
| Consultas (`const`: só leem) | `+estaFalando(): bool` |
| Slots | `+calar(): void` |
| Privados: widgets internos (só os nomes) | `temporizador` |

#### RotuloClicavel

`src/interface/RotuloClicavel.h` · herda de `QLabel`

Um texto que emite um sinal quando clicado (subtítulo do menu e relógio da partida).

- **Mostra de POO:** Herança e `override` de `mousePressEvent`; sinal.
- **Relações:** Filha de `QLabel`. Usado pela `TelaMenu` e pela `TelaPartida`.

| Grupo | Membros |
| --- | --- |
| Construtores | `+RotuloClicavel(texto: const QString& = QString(), parent: QWidget* = nullptr)` |
| Virtuais (polimorfismo) | `«override» #mousePressEvent(evento: QMouseEvent*): void` |
| Sinais (`signals`) | `clicado(): void` |

#### DialogoManual

`src/interface/DialogoManual.h` · herda de `QDialog`

A janela de "O Manual": pergaminho cômico, créditos e versículo (easter egg do subtítulo).

- **Mostra de POO:** Herança de classe do Qt.
- **Relações:** Filha de `QDialog`. Criado pela `TelaMenu` como variável local (`exec()`).

| Grupo | Membros |
| --- | --- |
| Construtores | `+DialogoManual(parent: QWidget* = nullptr)` |

## 5. Enumerações e funções livres

### 5.1 Enumerações do modelo

Todas em `src/modelo/Enumeracoes.h`.

| `enum class` | Valores | Para que serve |
| --- | --- | --- |
| `ClasseHeroi` | `Deus`, `Semideus`, `Tita` | Classe do herói (DP03) |
| `ClasseCarta` | `Neutra`, `Deus`, `Semideus`, `Tita` | A que classe a carta pertence (Neutra serve para todos) |
| `TipoCarta` | `Criatura`, `Feitico` | Criatura ou feitiço, ao ler o `cartas.txt` e ao mostrar |
| `CategoriaCriatura` | `Monstro`, `Lacaio` | Só visual e equilíbrio (DP02) |
| `TipoEfeito` | `Dano`, `Cura`, `ComprarCarta`, `GanharDracmas`, `Buff`, `AumentarRenda`, `RoubarDracmas`, `ReduzirRenda` | O que o efeito faz (DP08) |
| `Gatilho` | `AoJogar`, `AoEntrarEmCampo`, `AoMorrer`, `EnquantoNaMesa` | Quando o efeito dispara |
| `TipoAlvo` | `Escolhido`, `CriaturaEscolhida`, `CriaturaAliada`, `ProprioHeroi`, `HeroiInimigo`, `Nenhum` | Quem pode receber o efeito |
| `ResultadoPartida` | `EmAndamento`, `Vitoria`, `Derrota` | Como a partida terminou, visto pelo jogador |
| `TipoEventoBatalha` | `DanoVida`, `DanoEscudo`, `Cura`, `Bonus`, `ProtecaoPerdida` | O tipo do balão de um `EventoBatalha` |

### 5.2 Enumerações da interface

Só existem nas telas e não entram no modelo.

| `enum class` | Valores | Para que serve |
| --- | --- | --- |
| `PapelDaFonte` | `Titulo`, `Subtitulo`, `Destaque`, `Texto`, `TextoNegrito` | Família e peso da fonte de cada texto (`Estilo.h`) |
| `ModoSelecao` | `Nenhum`, `Carta`, `Ataque`, `Poder` | O que o próximo clique escolhe (`TelaPartida.h`) |
| `DestaqueCarta` | `Nenhum`, `Disponivel`, `Selecionada`, `AlvoValido` | Como a moldura da carta é destacada (`WidgetCarta.h`) |

### 5.3 Funções livres

Funções que não guardam estado não precisam ser classes. Elas ficam em cabeçalhos próprios:

| Cabeçalho | Camada | Funções e constantes |
| --- | --- | --- |
| `src/modelo/Enumeracoes.h` | Modelo | `paraTexto(valor)`, sobrecarregada para as 9 enumerações, e `deTexto(texto, saida): bool`, para as outras 8 (`TipoEventoBatalha` só aparece na tela, nunca é lida de arquivo) |
| `src/modelo/Tesouro.h` | Modelo | `textoDracmas(quantidade: int): string` ("1 Dracma", "2 Dracmas") |
| `src/modelo/PilhaDeCartas.h` | Modelo | Constante `SEM_LIMITE = 0` |
| `src/modelo/Carta.h`, `src/modelo/Efeito.h` e `src/persistencia/RegistroPartida.h` | Modelo e persistência | `operator<<(saida: ostream&, ...): ostream&`, uma versão para cada classe: a carta e o efeito escrevem o seu texto, e o registro escreve a linha do `historico.txt` |
| `src/persistencia/Campos.h` | Persistência | Separadores (`SEPARADOR_CAMPOS = ';'`, `SEPARADOR_LISTA = ','`, `SEPARADOR_EFEITOS = '\|'`, `SEPARADOR_PARTES_EFEITO = ':'`, `INICIO_COMENTARIO = '#'`, `CAMPO_VAZIO = "-"`); `separarCampos`, `limparEspacos`, `removerMarcaUtf8`, `linhaIgnoravel`, `lerInteiro` (confere o texto antes de converter, porque `std::stoi` lançaria exceção), `lerLinhasDoArquivo` e `avisarLinhaIgnorada` |
| `src/interface/Estilo.h` | Interface | Fontes (`FAMILIA_TITULOS`, `FAMILIA_DESTAQUE`, `FAMILIA_TEXTO`, `fonteDoPapel`, `estiloDaFonte`); fundos (`CAMINHO_FUNDO_OLIMPO`, `CAMINHO_FUNDO_MESA`, `VEU_OLIMPO`, `novoPainel`); classes (`corDaClasse` e `nomeDaClasse`, sobrecarregadas para `ClasseCarta` e `ClasseHeroi`, e `identidadeDaClasse`); balões (`corDoEvento`); arte (`caminhoArteCarta`, `caminhoArteHeroi`, `retratoComMoldura`); folhas de estilo (`folhaDeEstilo`, `estiloDoHeroi`, com parâmetro padrão) |
| `src/interface/JanelaPrincipal.h` | Interface | Constante `SEM_SEMENTE = -1` |
| `src/main.cpp` | — | `lerSemente`, `registrarFonte`, `registrarFontes`, `definirPastaDeTrabalho`, `usarPastaDoUsuario` (só no Linux) e `main` |

## 6. Relacionamentos

A tabela completa das ligações dos diagramas. "a" é o todo, o cliente ou a filha; "b" é a parte, o fornecedor ou a mãe.

### 6.1 Modelo e persistência

| a | Ligação | b | Mult. em b | Por quê |
| --- | --- | --- | --- | --- |
| `Partida` | Composição (humano, ia) | `Jogador` | 2 | A Partida cria o JogadorHumano e o JogadorIA com `new` e faz `delete` no destrutor |
| `Partida` | Composição | `LogPartida` | 1 | O log só existe durante a partida |
| `Partida` | Composição | `GeradorAleatorio` | 1 | Único ponto de sorteio; com a mesma semente, a partida se repete |
| `Partida` | Composição (eventos) | `EventoBatalha` | 0..* | Guardados por valor até a tela chamar `consumirEventos()` |
| `Partida` | Associação (usa) | `Catalogo` | 1 | Referência (`Catalogo&`) para montar os decks; o catálogo vive na JanelaPrincipal |
| `JogadorHumano` | Herança | `Jogador` | — | Mesmas regras, decisões diferentes: o humano age por cliques |
| `JogadorIA` | Herança | `Jogador` | — | A IA decide por um método polimórfico, uma ação por chamada |
| `Jogador` | Uso (dependência) («executarProximaAcao(Partida&)») | `Partida` | — | O jogador recebe a Partida como parâmetro para agir por ela |
| `Jogador` | Composição | `Heroi` | 1 | O herói é um membro por valor do jogador |
| `Jogador` | Composição | `Tesouro` | 1 | Dracmas, renda e modificadores do jogador |
| `Jogador` | Composição (deck, mao, descarte) | `PilhaDeCartas` | 3 | A mesma classe, três instâncias com limites diferentes (DP04) |
| `Jogador` | Composição | `Mesa` | 1 | Até 7 criaturas em campo |
| `Jogador` | Composição (cartas (dono)) | `Carta` | 0..* | Recebe as cópias do catálogo e faz `delete` de todas no destrutor: único dono (DP01) |
| `PilhaDeCartas` | Agregação | `Carta` | 0..* | Só guarda ponteiros (`vector<Carta*>`), não é dona |
| `PilhaDeCartas` | Uso (dependência) («embaralhar») | `GeradorAleatorio` | — | Recebe o gerador como parâmetro (Fisher-Yates) |
| `Mesa` | Agregação | `Criatura` | 0..7 | Só guarda ponteiros (`vector<Criatura*>`), não é dona |
| `Tesouro` | Composição | `ModificadorRenda` | 0..* | Efeitos de renda ativos, guardados por valor (DP09) |
| `ModificadorRenda` | Associação (origem) | `Criatura` | 0..1 | Criatura do efeito "enquanto na mesa"; `nullptr` quando é por turnos |
| `Criatura` | Herança | `Carta` | — | `jogar()`, `podeSerJogada()`, `clonar()` e outros são polimórficos |
| `Feitico` | Herança | `Carta` | — | Idem |
| `Carta` | Composição | `Efeito` | 0..* | Efeitos são valores (`vector<Efeito>`, DP08) |
| `Carta` | Uso (dependência) («jogar(..., alvo)») | `Alvo` | — | O alvo chega como parâmetro e não é guardado |
| `Criatura` | Composição (base) | `Atributos` | 1 | Ataque e vida de fábrica, para `reiniciar()` |
| `Efeito` | Composição (bonus) | `Atributos` | 1 | O bônus do efeito Buff |
| `Efeito` | Uso (dependência) («aplicar(..., alvo)») | `Alvo` | — | O alvo chega como parâmetro e não é guardado |
| `Alvo` | Associação | `Criatura` | 0..1 | Ponteiro sem posse (DP07) |
| `Alvo` | Associação | `Heroi` | 0..1 | Ponteiro sem posse (DP07) |
| `EventoBatalha` | Composição | `Alvo` | 1 | Cópia do Alvo, guardada até a tela consumir o evento (DP07 ajustado) |
| `EventoBatalha` | Composição (bonus) | `Atributos` | 1 | O bônus mostrado no balão "+2/+0" |
| `Catalogo` | Composição (modelos) | `Carta` | 0..* | Modelos lidos do `cartas.txt`; `delete` no destrutor; o deck recebe cópias (`clonar()`) |
| `Catalogo` | Composição (herois) | `Heroi` | 0..* | Personagens lidos do `herois.txt`, guardados por valor |
| `Historico` | Composição | `RegistroPartida` | 0..* | Uma linha do `historico.txt` por partida |

### 6.2 Interface

| a | Ligação | b | Mult. em b | Por quê |
| --- | --- | --- | --- | --- |
| `JanelaPrincipal` | Herança | `QMainWindow` | — | Janela do Qt |
| `TelaComFundo` | Herança | `QWidget` | — | Base de todas as telas |
| `TelaMenu` | Herança | `TelaComFundo` | — | Fundo do Olimpo |
| `TelaRegras` | Herança | `TelaComFundo` | — | Fundo do Olimpo |
| `TelaSelecaoHeroi` | Herança | `TelaComFundo` | — | Fundo do Olimpo |
| `TelaHistorico` | Herança | `TelaComFundo` | — | Fundo do Olimpo |
| `TelaResultado` | Herança | `TelaComFundo` | — | Fundo do Olimpo |
| `TelaMulligan` | Herança | `TelaComFundo` | — | Fundo da mesa |
| `TelaPartida` | Herança | `TelaComFundo` | — | Fundo da mesa |
| `WidgetCarta` | Herança | `QFrame` | — | Desenha a carta com QPainter |
| `BalaoDeValor` | Herança | `QLabel` | — | Texto animado |
| `BalaoDeFala` | Herança | `QWidget` | — | Desenha o balão com QPainter |
| `RotuloClicavel` | Herança | `QLabel` | — | Rótulo com sinal de clique |
| `DialogoManual` | Herança | `QDialog` | — | Janela modal |
| `JanelaPrincipal` | Composição | `Catalogo` | 1 | Membro por valor |
| `JanelaPrincipal` | Composição | `Historico` | 1 | Membro por valor |
| `JanelaPrincipal` | Composição | `Opcoes` | 1 | Membro por valor |
| `JanelaPrincipal` | Composição (partida atual) | `Partida` | 0..1 | `new` ao começar a partida, `delete` ao voltar ao menu |
| `JanelaPrincipal` | Composição | `TelaMenu` | 1 | Posse pelo parent do Qt (QStackedWidget) |
| `JanelaPrincipal` | Composição | `TelaRegras` | 1 | Idem |
| `JanelaPrincipal` | Composição | `TelaSelecaoHeroi` | 1 | Idem |
| `JanelaPrincipal` | Composição | `TelaMulligan` | 1 | Idem |
| `JanelaPrincipal` | Composição | `TelaPartida` | 1 | Idem |
| `JanelaPrincipal` | Composição | `TelaResultado` | 1 | Idem |
| `JanelaPrincipal` | Composição | `TelaHistorico` | 1 | Idem |
| `TelaMenu` | Composição (subtitulo) | `RotuloClicavel` | 1 | Filho do Qt, criado no construtor |
| `TelaMenu` | Uso (dependência) («abre») | `DialogoManual` | — | Variável local: `exec()` e some no fim do slot |
| `TelaRegras` | Associação | `Catalogo` | 1 | Referência const: lê os números das classes |
| `TelaSelecaoHeroi` | Associação | `Catalogo` | 1 | Referência const: lista os personagens |
| `TelaHistorico` | Associação | `Historico` | 1 | Referência const |
| `TelaHistorico` | Associação | `Catalogo` | 1 | Referência const |
| `TelaMulligan` | Associação | `Partida` | 0..1 | Ponteiro sem posse; `desligar()` o zera antes do `delete` da Partida |
| `TelaMulligan` | Composição | `WidgetCarta` | 0..* | Filhos do Qt |
| `TelaPartida` | Associação | `Partida` | 0..1 | Ponteiro sem posse; `desligar()` o zera antes do `delete` da Partida |
| `TelaPartida` | Associação (pausa e relogio) | `Opcoes` | 1 | Referência: lê e altera as opções |
| `TelaPartida` | Composição | `WidgetCarta` | 0..* | Filhos do Qt, reaproveitados a cada atualização |
| `TelaPartida` | Associação (cartasAntes) | `Carta` | 0..* | Ponteiros const sem posse: onde estava cada criatura antes da ação, para o balão de quem morreu sair no lugar certo |
| `TelaPartida` | Composição (relogio) | `RotuloClicavel` | 1 | Filho do Qt |
| `TelaPartida` | Composição (falaDoCronos) | `BalaoDeFala` | 1 | Filho do Qt |
| `TelaPartida` | Uso (dependência) («consumirEventos()») | `EventoBatalha` | — | Recebe a lista, usa e descarta na mesma função |
| `TelaPartida` | Uso (dependência) («cria») | `BalaoDeValor` | — | Criado com parent; apaga a si mesmo (`deleteLater()`) |
| `TelaResultado` | Associação | `Partida` | 0..1 | Ponteiro sem posse |
| `WidgetCarta` | Associação (mostra) | `Carta` | 0..1 | Ponteiro const sem posse |

## 7. Decisões de projeto

Cada decisão diz o que foi escolhido, o que foi descartado e por quê. São boas respostas para "por que você fez assim?".

| ID | Decisão | Alternativa descartada | Justificativa |
| --- | --- | --- | --- |
| DP01 | O `Jogador` é o único dono (`new`/`delete`) de todas as suas cartas; deck, mão, descarte e mesa só guardam ponteiros | Cada zona é dona das cartas que contém | Mover uma carta de zona exigiria passar a posse a cada jogada, com risco de `delete` duplicado ou de vazamento |
| DP02 | Monstro e Lacaio são um atributo `categoria` (`enum class`) da `Criatura` | Duas subclasses de `Criatura` | Os dois têm os mesmos atributos e o mesmo comportamento; herança sem comportamento diferente não se justifica |
| DP03 | As classes de herói (Deus, Semideus, Titã) são definidas por dados: vida, escudo e poder | Subclasses `HeroiDeus`, `HeroiSemideus`, `HeroiTita` | Só os números mudam, e eles vêm do `herois.txt` |
| DP04 | Deck, mão e descarte são três objetos `PilhaDeCartas`, com limite configurável | Três classes (`Deck`, `Mao`, `Descarte`) | Elas diferem só no limite e no uso; evita código repetido |
| DP05 | A IA faz uma ação por chamada. A tela pede a ação à `Partida` (`executarAcaoAutomatica`), e a `Partida` chama o jogador da vez | A IA joga o turno inteiro de uma vez; a tela chamar o `Jogador` direto | A pausa entre as jogadas usa um `QTimer`, sem travar a janela. Desde a v1.2, a tela só conversa com a `Partida` |
| DP06 | O `GeradorAleatorio` encapsula o `QRandomGenerator` | `rand()`/`srand()` do C | Sorteio melhor; o Qt fica isolado numa classe do modelo; a semente fixa permite repetir a partida |
| DP07 | O `Alvo` é uma referência leve, com construtores sobrecarregados (`Criatura&` ou `Heroi&`). Ele chega como parâmetro; o único lugar que guarda uma cópia é o `EventoBatalha`, até a tela consumir os eventos (ajuste da v1.2) | Uma classe mãe comum para `Criatura` e `Heroi`; guardar um identificador no evento | A `Criatura` já herda de `Carta`, e uma segunda mãe seria herança múltipla. O evento é seguro porque vive dentro da `Partida`, que é dona (direta ou indireta) de tudo o que o `Alvo` aponta (DP01) |
| DP08 | O `Efeito` é um valor (`vector<Efeito>`), com o tipo numa `enum class` | Uma hierarquia de classes de efeito | Os efeitos diferem só em tipo, valor e alvo; assim as cartas continuam definidas por um arquivo de texto |
| DP09 | Os efeitos de renda são `ModificadorRenda` dentro do `Tesouro` | Controlar a duração espalhado pela `Partida` | O `Tesouro` concentra todas as regras de Dracmas (encapsulamento) |
| DP10 | O bônus (buff) é sempre permanente | Bônus por N turnos | Nenhuma carta usa; evita um sistema para desfazer efeitos |
| DP11 | As regras ficam em C++ puro; a interface só lê o estado e chama métodos públicos da `Partida` | Regras dentro das telas do Qt | As regras podem ser testadas no terminal, e a interface pode ser trocada |
| DP12 | O fundo das telas é desenhado por uma classe abstrata, `TelaComFundo`; cada tela só diz o caminho da imagem (`caminhoDoFundo()`, virtual pura) e, se quiser, a opacidade do véu (v1.2) | Cada tela desenhar o seu fundo; uma folha de estilo do Qt com imagem de fundo | O código de desenho fica num lugar só (sem repetição), e a folha de estilo não faz a escala "cobrir" (manter a proporção e cortar as sobras). A imagem só é carregada no primeiro desenho ou redimensionamento, nunca no construtor, porque uma chamada virtual dentro do construtor da mãe não chega à filha |
| DP13 | A `Partida` é o único caminho para mudar vida, escudo e bônus (`causarDano`, `curar`, `aplicarBuff`) e registra um `EventoBatalha` a cada mudança; a tela busca os eventos com `consumirEventos()` (v1.2) | A tela comparar o antes e o depois; a `Partida` avisar a tela a cada mudança (observador) | Comparar na tela seria regra do jogo na interface (o que é escudo, Proteção, cura). Um observador exigiria que o modelo conhecesse a tela. Com um caminho só, a estatística "dano causado" também fica certa |

## 8. Conceitos de POO: onde ver no código

| Conceito | Onde aparece | Para explicar |
| --- | --- | --- |
| Encapsulamento | Todas as classes: atributos privados e regras dentro dos métodos (`Tesouro::pagar()` recusa se faltar Dracma; `Heroi::receberDano()` tira do escudo primeiro) | Ninguém altera vida ou Dracmas por fora |
| Classe abstrata | `Carta` (5 virtuais puros), `Jogador` (3) e `TelaComFundo` (1) | Não existe "uma carta qualquer": só criaturas e feitiços |
| Polimorfismo | `carta->jogar(...)` em `Partida::jogarCarta`; `jogadorDaVez().executarProximaAcao(*this)` em `Partida::executarAcaoAutomatica`; `caminhoDoFundo()` em `TelaComFundo` | A mesma chamada executa código diferente conforme o objeto |
| Herança só com comportamento diferente | `Criatura`/`Feitico`; `JogadorHumano`/`JogadorIA`; as 7 telas | Monstro × Lacaio e as classes de herói diferem só em dados (DP02, DP03) |
| Herança em vários níveis | `TelaMenu` → `TelaComFundo` → `QWidget` | A filha herda da mãe e da avó |
| Ocultação de nome evitada | `Feitico::precisaDeAlvoAoJogar()` em vez de `precisaDeAlvo()` | Um método da filha com o mesmo nome esconderia o `Carta::precisaDeAlvo(Gatilho)` da mãe |
| Composição | `Jogador` com `Heroi`, `Tesouro`, 3 `PilhaDeCartas` e `Mesa`; `Carta` com `Efeito`; `Partida` com `EventoBatalha` | A parte nasce e morre com o todo |
| Agregação e posse | `PilhaDeCartas` e `Mesa` só apontam; o `Jogador` é o único dono (DP01) | Evita `delete` duplicado e vazamento quando a carta muda de zona |
| Destrutor virtual | `Carta` e `Jogador` | O `delete` pelo ponteiro da mãe chama o destrutor da filha |
| Objeto não copiável | `Partida`, `Jogador` e `Catalogo`: construtor de cópia e `operator=` privados e sem corpo | Uma cópia de quem é dono de memória faria `delete` duplicado |
| Sobrecarga de métodos | `Criatura::atacar(Criatura&, int&)` / `atacar(Heroi&)`; `Partida::atacar` e `podeAtacar`; `Historico::vitorias(ClasseHeroi)` / `vitorias(string)`; getters const e não const | Mesma ação, com alvos ou leitores diferentes |
| Sobrecarga de construtores | `Alvo`, `Efeito`, `EventoBatalha`, `ModificadorRenda`, `RegistroPartida`, `GeradorAleatorio`, `Partida` | Formas diferentes e válidas de criar o objeto |
| Parâmetros padrão | `PilhaDeCartas(limite = SEM_LIMITE)`, `Atributos(0, 0)`, `Efeito(..., duracao = 0)`, `Efeito::aplicar(..., origem = nullptr)`, os `parent = nullptr` das telas | O caso comum não precisa repetir o valor |
| Sobrecarga de operadores | `Atributos` `+` (bônus) e `==`; `Carta` `==`; `<<` de `Carta`, `Efeito` e `RegistroPartida` | Cada operador tem sentido no jogo |
| Classes de valor | `Atributos`, `Efeito`, `Alvo`, `EventoBatalha`, `ModificadorRenda` | Copiadas como um `int`, sem `new`/`delete` |
| `enum class` | As 9 enumerações do modelo e as 3 da interface | Conjuntos fechados, sem números ou textos mágicos |
| `std::vector` | Cartas, efeitos, criaturas, registros, modificadores e eventos | Coleções de tamanho variável |
| Persistência em arquivo | `Catalogo` (`cartas.txt`, `herois.txt`), `Historico` (`historico.txt`), `Opcoes` (`opcoes.txt`) | `ifstream`/`ofstream` e `stringstream`; erros com `is_open()` e `bool`, sem exceções |
| Biblioteca gráfica | Camada de interface | Qt Widgets, sinais e slots nomeados (sem lambdas), `QTimer` e `QPainter` |

## 9. Como atualizar os diagramas

O modelo do Astah é gerado pelo script [`uml/gerar_uml_astah.js`](uml/gerar_uml_astah.js), a partir dos mesmos dados deste documento.

1. Abra o Astah UML com um **projeto novo e vazio**.
2. Em *Tools > Script Editor* (ECMAScript), rode `load('<pasta do repositório>/docs/uml/gerar_uml_astah.js');`.
3. Confira a mensagem `OK` e a lista de avisos no fim.
4. Salve como `docs/uml/MITOMAGIA.asta`. As caixas e as linhas já saem arrumadas: a posição de cada uma está no fim do script, em `criaDiagrama` (`linhas`, `ancora`, `posicoes`, `notaEm` e `dobras`). Se você arrumar algo à mão no Astah, leve a posição para lá, ou a próxima geração desfaz a mudança.
5. Exporte os diagramas em PNG, com o Astah fechado ou aberto, pela linha de comando:

   ```powershell
   & "C:\Program Files\astah-UML\astah-command.bat" -image all -f docs\uml\MITOMAGIA.asta -t png -o saida
   ```

   Copie cada imagem para `docs/uml/diagramas/`, com os nomes da seção 2.

Se uma classe mudar, atualize **este documento, o script e o [histórico](uml/HISTORICO_DA_MODELAGEM.md)** juntos.
