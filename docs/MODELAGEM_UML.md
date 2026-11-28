# MITOMAGIA — Documento de Modelagem (UML)

28/11/2026 · Henzo Gabriel Scheeffer

> Cópia de trabalho da modelagem mantida no Claude Docs. **A UML é o artefato autoritativo:** o código segue este documento. Todo desvio feito na implementação deve ser registrado aqui (seção 7 ou na tabela da classe afetada).

O modelo tem 21 classes e 8 enum class em C++, divididos em três camadas: interface (Qt), modelo (regras) e persistência. A decisão central é de ownership: cada Jogador cria (new) e destrói (delete) todas as suas cartas, enquanto deck, mão, descarte e mesa apenas guardam ponteiros. Requisitos e regras de negócio estão em [DOCUMENTO_DE_PROJETO.md](DOCUMENTO_DE_PROJETO.md).

## 1. Visão da arquitetura

| Camada | Responsabilidade | Classes | Depende de |
| --- | --- | --- | --- |
| Interface | Exibir o estado, capturar cliques, timers de turno e da IA | JanelaPrincipal, TelaMenu, TelaSelecaoHeroi, TelaMulligan, TelaPartida, TelaResultado, TelaHistorico, WidgetCarta | Modelo, Persistência, Qt Widgets |
| Modelo | Regras do jogo, turnos, combate, efeitos e IA | Partida, Jogador, JogadorHumano, JogadorIA, Heroi, Tesouro, ModificadorRenda, PilhaDeCartas, Mesa, Carta, Criatura, Feitico, Efeito, Atributos, Alvo, LogPartida, GeradorAleatorio | C++ padrão (QRandomGenerator isolado no GeradorAleatorio) |
| Persistência | Ler cartas, heróis e opções; gravar o histórico | Catalogo, Historico, RegistroPartida, Opcoes | Modelo (Carta, Heroi), fstream/sstream |

A interface depende do modelo e da persistência; o modelo não conhece a interface.

## 2. Diagramas de classes

Os diagramas estão no projeto do Astah [`uml/MITOMAGIA.asta`](uml/MITOMAGIA.asta) e exportados em PNG em [`uml/diagramas/`](uml/diagramas/). O modelo do Astah é gerado a partir deste documento pelo script [`uml/gerar_uml_astah.js`](uml/gerar_uml_astah.js) (Astah > Tools > Script Editor, em um projeto novo): se este documento mudar, atualize os dados do script e gere de novo.

| Diagrama | Conteúdo |
| --- | --- |
| 1. Visão geral das camadas | Pacotes interface, modelo, persistencia, std e Qt e as dependências entre eles |
| 2. Visão geral do modelo | As 21 classes do modelo e da persistência só com o nome, com todos os relacionamentos da seção 5 |
| 3. Partida e jogadores | Partida, Jogador, JogadorHumano, JogadorIA, Heroi, Tesouro, ModificadorRenda, PilhaDeCartas, Mesa, LogPartida e GeradorAleatorio completos |
| 4. Cartas e efeitos | Carta, Criatura, Feitico, Efeito, Atributos e Alvo completos |
| 5. Persistência | Catalogo, Historico, RegistroPartida e Opcoes completos |
| 6. Enumerações | As 8 enum class da seção 4 |
| 7. Interface (Qt Widgets) | JanelaPrincipal, telas e WidgetCarta com as classes base do Qt (seção 6) |

![Visão geral do modelo](uml/diagramas/2_visao_geral_modelo.png)

Convenções C++ nos diagramas: itálico = classe abstrata ou função virtual pura (= 0); «virtual» = virtual com corpo; «override» = sobrescreve a base; «livre» = função não membro (operator<<) declarada no cabeçalho da classe. Parâmetros aparecem como `Tipo const&`, equivalente a `const Tipo&`.

## 3. Dicionário de classes

Notação: − privado, + público. Getters simples omitidos.

### 3.1 Partida e jogadores

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Partida | Controla turnos, aplica as regras e decide o fim | −humano: Jogador* · −ia: Jogador* · −daVez: int · −turno: int · −resultado: ResultadoPartida · −log: LogPartida · −gerador: GeradorAleatorio · −catalogo: Catalogo& | +Partida(Catalogo&, string personagem) · +~Partida() · +iniciar() · +trocarCartasMulligan(Jogador&, int indice) · +iniciarTurno() · +jogarCarta(int indiceMao, const Alvo&): bool · +atacar(int atacante, int defensor): bool · +atacar(int atacante): bool (herói — sobrecarga) · +usarPoder(const Alvo&): bool · +encerrarTurno() · +desistir() · −resolverMortes() · −verificarFim() |
| Jogador «abstrata» | Estado de um lado da mesa; dono das cartas | −nome: string · −heroi: Heroi · −tesouro: Tesouro · −deck, mao, descarte: PilhaDeCartas · −mesa: Mesa · −cartas: vector<Carta*> | +Jogador(string, Heroi) · +virtual ~Jogador() (delete das cartas) · +receberCarta(Carta*) · +comprarCarta(GeradorAleatorio&) · +estaDerrotado(): bool · +virtual executarProximaAcao(Partida&): bool = 0 · +virtual controladoPorIA(): bool = 0 |
| JogadorHumano | Lado controlado pela interface | — | executarProximaAcao() retorna false (ações vêm dos cliques) · controladoPorIA() retorna false |
| JogadorIA | Decide jogadas por regras fixas, uma ação por chamada | — | executarProximaAcao(Partida&): bool — 1) joga a carta mais cara que pode pagar; 2) usa o poder se sobrar Dracma; 3) ataca: Provocar primeiro, depois troca vantajosa, senão o herói · −escolherCarta() · −escolherAlvo() · −escolherAtaque() |
| Heroi | Personagem com vida, escudo e poder | −personagem: string · −classe: ClasseHeroi · −vida, vidaMaxima, escudo: int · −danoPoder, custoPoder: int · −poderUsado: bool | +Heroi(string, ClasseHeroi, int vida, int escudo, int dano, int custo) · +receberDano(int) (escudo primeiro) · +curar(int) · +podeUsarPoder(int dracmas): bool · +marcarPoderUsado() · +novoTurno() · +estaVivo(): bool |

### 3.2 Recursos e zonas

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Tesouro | Dracmas: estoque, renda e modificadores | −estoque, renda: int · −RENDA_MAXIMA = 6, ESTOQUE_MAXIMO = 10, RENDA_MINIMA = 1 (const) · −modificadores: vector<ModificadorRenda> | +iniciarTurno() · +pagar(int): bool · +receber(int) · +retirar(int): int (roubo) · +adicionarModificador(const ModificadorRenda&) · +removerModificadoresDe(const Criatura*) · +rendaEfetiva(): int |
| ModificadorRenda | Um efeito de renda ativo | −valor: int (+1 ou −1) · −turnosRestantes: int (−1 = enquanto na mesa) · −origem: const Criatura* | +ModificadorRenda(int valor, int turnos) · +ModificadorRenda(int valor, const Criatura*) (sobrecarga) · +passarTurno(): bool (expirou?) |
| PilhaDeCartas | Sequência de cartas com limite opcional (deck, mão, descarte) | −cartas: vector<Carta*> · −limite: int (0 = sem limite) | +PilhaDeCartas(int limite = 0) · +adicionar(Carta*): bool · +retirarTopo(): Carta* · +remover(int): Carta* · +embaralhar(GeradorAleatorio&) (Fisher-Yates) · +transferirTudoPara(PilhaDeCartas&) · +quantidade(), cartaEm(int), estaVazia(), estaCheia() |
| Mesa | Criaturas em campo | −criaturas: vector<Criatura*> · −LIMITE = 7 (const) | +adicionar(Criatura*): bool · +remover(int): Criatura* · +temProvocar(): bool · +estaCheia(): bool · +novoTurno() (libera ataques) |

### 3.3 Cartas e efeitos

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Carta «abstrata» | Dados e comportamento comuns de toda carta | −id, nome, caminhoArte: string · −custo: int · −classe: ClasseCarta · −efeitos: vector<Efeito> | +Carta(id, nome, custo, classe, arte) · +virtual ~Carta() · +virtual jogar(Partida&, Jogador& dono, const Alvo&) = 0 · +virtual tipo(): TipoCarta = 0 · +virtual clonar(): Carta* = 0 · +adicionarEfeito(const Efeito&) · +operator==(const Carta&) (mesmo id) · operator<<(ostream&, const Carta&) |
| Criatura | Carta que fica na mesa e combate | −categoria: CategoriaCriatura · −base: Atributos · −ataque, vida, vidaMaxima: int · −provocar, investida, protecao: bool · −jaAtacou, entrouNesteTurno: bool | jogar() override (vai para a mesa, dispara AoEntrarEmCampo, registra EnquantoNaMesa) · +atacar(Criatura&) (dano mútuo) · +atacar(Heroi&) (sobrecarga) · +receberDano(int) (Proteção absorve o primeiro) · +curar(int) · +aplicarBuff(const Atributos&) · +podeAtacar(): bool · +estaViva(): bool · clonar() override |
| Feitico | Carta de efeito imediato | — | jogar() override (aplica os efeitos AoJogar e vai para o descarte) · +precisaDeAlvo(): bool · clonar() override |
| Efeito | Um efeito de carta como valor | −tipo: TipoEfeito · −valor: int · −bonus: Atributos · −gatilho: Gatilho · −alvo: TipoAlvo · −duracao: int (0 = imediato) | +Efeito(TipoEfeito, int valor, Gatilho, TipoAlvo, int duracao = 0) · +Efeito(Atributos bonus, Gatilho, TipoAlvo) (Buff — sobrecarga) · +aplicar(Partida&, Jogador& dono, const Alvo&) · operator<< (texto da carta) |
| Atributos | Par ataque/vida | −ataque, vida: int | +Atributos(int ataque = 0, int vida = 0) · +operator+(const Atributos&): Atributos · +operator==(const Atributos&): bool |
| Alvo | Referência leve ao alvo escolhido (criatura ou herói) | −criatura: Criatura* · −heroi: Heroi* | +Alvo() (nenhum) · +Alvo(Criatura&) · +Alvo(Heroi&) (sobrecarga de construtores) · +receberDano(int) · +curar(int) · +ehCriatura(), ehHeroi(), ehValido(): bool |

### 3.4 Persistência e utilitários

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Catalogo | Lê cartas e heróis dos arquivos e monta decks | −modelos: vector<Carta*> · −herois: vector<Heroi> | +carregar(const string& cartas, const string& herois): bool · +~Catalogo() (delete dos modelos) · +montarDeck(Jogador&, ClasseHeroi) (5 neutras + 5 da classe, via clonar()) · +heroiPorNome(string): Heroi · +heroiAleatorio(GeradorAleatorio&): Heroi |
| Historico | Histórico e estatísticas | −registros: vector<RegistroPartida> | +registrar(const RegistroPartida&) · +salvar(const string&): bool · +carregar(const string&): bool · +vitorias(ClasseHeroi): int · +derrotas(ClasseHeroi): int |
| RegistroPartida | Uma partida terminada | −data, heroiJogador, heroiIA: string · −resultado: ResultadoPartida · −turnos: int | +RegistroPartida(data, heroiJogador, heroiIA, resultado, turnos) · +RegistroPartida(const string& linha) (lê do arquivo — sobrecarga) · operator<< (grava a linha) |
| Opcoes | Preferências do jogador | −pausaIA: int (ms) | +carregar(const string&): bool · +salvar(const string&): bool |
| LogPartida | Eventos exibidos no canto esquerdo | −linhas: vector<string> | +registrar(const string&) · +ultimas(int n): vector<string> |
| GeradorAleatorio | Único ponto de aleatoriedade; encapsula o QRandomGenerator — única classe do modelo que inclui um cabeçalho do Qt | −semente: int | +GeradorAleatorio() (semente aleatória) · +GeradorAleatorio(int semente) (fixa — sobrecarga) · +inteiro(int min, int max): int |

## 4. Enumerações

| enum class | Valores | Uso |
| --- | --- | --- |
| ClasseHeroi | Deus, Semideus, Tita | Classe do herói |
| ClasseCarta | Neutra, Deus, Semideus, Tita | A que classe a carta pertence |
| TipoCarta | Criatura, Feitico | Leitura do arquivo e exibição |
| CategoriaCriatura | Monstro, Lacaio | Só visual e balanceamento |
| TipoEfeito | Dano, Cura, ComprarCarta, GanharDracmas, Buff, AumentarRenda, RoubarDracmas, ReduzirRenda | Qual efeito aplicar |
| Gatilho | AoJogar, AoEntrarEmCampo, AoMorrer, EnquantoNaMesa | Quando o efeito dispara |
| TipoAlvo | Escolhido, CriaturaEscolhida, CriaturaAliada, ProprioHeroi, HeroiInimigo, Nenhum | Quem recebe o efeito (CriaturaEscolhida e CriaturaAliada: desvio da Etapa 1, seção 7.1) |
| ResultadoPartida | EmAndamento, Vitoria, Derrota | Estado final, visto pelo jogador |

## 5. Relacionamentos

| Origem | Relação | Destino | Mult. | Justificativa |
| --- | --- | --- | --- | --- |
| Partida | Composição | Jogador | 2 | Partida cria o JogadorHumano e o JogadorIA com new e os destrói no seu destrutor |
| Partida | Composição | LogPartida | 1 | O log só existe durante a partida |
| Partida | Composição | GeradorAleatorio | 1 | Único ponto de aleatoriedade; encapsula o QRandomGenerator (semente fixa para ensaiar) |
| Partida | Associação | Catalogo | 1 | Usa o catálogo para montar os decks; o catálogo vive na JanelaPrincipal |
| JogadorHumano, JogadorIA | Herança | Jogador | — | Mesmas regras, decisões diferentes: o humano age por cliques, a IA por método polimórfico |
| Jogador | Composição | Heroi | 1 | O herói não existe fora do jogador |
| Jogador | Composição | Tesouro | 1 | Dracmas, renda e modificadores do jogador |
| Jogador | Composição | PilhaDeCartas | 3 | Deck, mão (limite 10) e descarte — mesma classe, instâncias diferentes |
| Jogador | Composição | Mesa | 1 | Até 7 criaturas em campo |
| Jogador | Composição (dono) | Carta | 0..* (10) | Recebe as cópias do catálogo e faz delete de todas no destrutor; único dono |
| PilhaDeCartas | Agregação | Carta | 0..* | Só referencia (vector<Carta*>) |
| Mesa | Agregação | Criatura | 0..7 | Só referencia (vector<Criatura*>) |
| Criatura, Feitico | Herança | Carta | — | jogar(), tipo() e clonar() polimórficos |
| Carta | Composição | Efeito | 0..* | Efeitos são valores (vector<Efeito>) |
| Criatura | Composição | Atributos | 1 | Ataque/vida base; operator+ aplica buff |
| Tesouro | Composição | ModificadorRenda | 0..* | Efeitos de renda ativos (por N turnos ou enquanto a criatura de origem estiver na mesa) |
| ModificadorRenda | Associação | Criatura | 0..1 | Origem do efeito "enquanto na mesa"; nullptr quando é por turnos |
| Catalogo | Composição | Carta | 20 | Modelos lidos de cartas.txt; o deck recebe cópias via clonar() |
| Historico | Composição | RegistroPartida | 0..* | Uma linha de historico.txt por partida |
| Efeito, Carta, Heroi | Dependência | Alvo | — | Alvo chega como parâmetro; não é guardado |

## 6. Camada de interface (Qt)

| Classe | Herda de | Papel |
| --- | --- | --- |
| JanelaPrincipal | QMainWindow | QStackedWidget com as telas; dona do Catalogo, Historico, Opcoes e da Partida atual (new ao começar, delete ao terminar) |
| TelaMenu | QWidget | Botões Jogar, Histórico e Sair |
| TelaSelecaoHeroi | QWidget | Lista os 9 personagens com vida, escudo e poder |
| TelaMulligan | QWidget | Mostra a mão inicial e permite trocar cartas |
| TelaPartida | QWidget | Desenha heróis, mesa e mão a partir da Partida; QTimer de 60 s do turno; QTimer da pausa chama JogadorIA::executarProximaAcao(); log no canto esquerdo |
| WidgetCarta | QFrame | Arte, custo, ataque/vida e efeito; emite um sinal ao ser clicada |
| TelaResultado | QWidget | Vitória/Derrota e resumo da partida |
| TelaHistorico | QWidget | Partidas anteriores e estatísticas por herói |

As telas guardam apenas ponteiros para a Partida e chamam seus métodos públicos. Os widgets seguem a posse por parent do Qt (QObject), um mecanismo separado do new/delete do modelo.

No diagrama 7 do Astah, os membros citados nesta tabela aparecem como atributos: JanelaPrincipal (−telas: QStackedWidget\*, −catalogo: Catalogo, −historico: Historico, −opcoes: Opcoes, −partida: Partida\*); TelaMulligan, TelaPartida e TelaResultado (−partida: Partida\*); TelaPartida (−timerTurno, −timerIA: QTimer\*); WidgetCarta (−carta: const Carta\* e o sinal +clicada()). Os demais membros das telas ficam a critério da implementação.

## 7. Decisões de projeto

| ID | Decisão | Alternativa descartada | Justificativa |
| --- | --- | --- | --- |
| DP01 | O Jogador é o único dono (new/delete) de todas as suas cartas; as zonas guardam ponteiros | Cada zona é dona das cartas que contém | Mover carta entre zonas exigiria transferir posse a cada jogada, com risco de delete duplicado ou vazamento |
| DP02 | Monstro e Lacaio como atributo categoria (enum class) de Criatura | Duas subclasses de Criatura | Mesmos atributos e comportamento; herança sem comportamento diferente não se justifica |
| DP03 | Classes de herói definidas por dados (vida, escudo, poder) | Subclasses HeroiDeus, HeroiSemideus, HeroiTita | Na v1 só os números mudam; os dados vêm de herois.txt |
| DP04 | Deck, mão e descarte como instâncias de PilhaDeCartas com limite configurável | Três classes (Deck, Mao, Descarte) | Diferem só no limite e no uso; evita código repetido (DRY) |
| DP05 | JogadorIA executa uma ação por chamada | IA joga o turno inteiro de uma vez | Permite a pausa entre jogadas com QTimer sem travar a interface |
| DP06 | GeradorAleatorio encapsula o QRandomGenerator | rand()/srand() de C | Melhor aleatoriedade; dependência do Qt isolada em uma classe; semente fixa para ensaio |
| DP07 | Alvo como referência leve com construtores sobrecarregados (Criatura& ou Heroi&) | Classe base comum para Criatura e Heroi | Criatura já herda de Carta; uma segunda base exigiria herança múltipla, fora do escopo |
| DP08 | Efeito como valor (vector<Efeito>) com o tipo em enum class | Hierarquia de classes de efeito | Os efeitos da v1 diferem só em tipo, valor e alvo; mantém as cartas definíveis por arquivo de texto |
| DP09 | Efeitos de renda como ModificadorRenda dentro do Tesouro | Controle de duração espalhado pela Partida | O Tesouro concentra todas as regras de Dracmas (encapsulamento) |
| DP10 | Buff apenas permanente na v1 | Buff por N turnos | Nenhuma carta da v1 usa; evita um sistema de desfazer efeitos |
| DP11 | Regras em C++ puro; a interface só lê o estado e chama métodos públicos | Regras dentro das telas Qt | Regras testáveis no terminal; interface substituível |

### 7.1 Desvios aprovados na implementação

Mudanças feitas no código em relação às seções 3 a 5, aprovadas pelo autor. O código já segue esta tabela; os diagramas do Astah devem ser regerados com ela.

| Etapa | Classe | Mudança | Justificativa |
| --- | --- | --- | --- |
| 1 | TipoAlvo | Novos valores `CriaturaEscolhida` e `CriaturaAliada` | T3 ("dano a uma criatura"), D4 e S2 ("criatura aliada") restringem o alvo; com só `Escolhido` seria preciso mudar as cartas |
| 1 | Jogador, Catalogo, Partida | Construtor de cópia e `operator=` privados e sem implementação | São donos de memória (new/delete); uma cópia faria delete duplicado. Usa só encapsulamento, sem `= delete` |
| 1 | Jogador | `+virtual fazerMulligan(Partida&) = 0`; JogadorHumano não faz nada (a troca vem da TelaMulligan), JogadorIA troca as cartas de custo ≥ 5 | A Partida pede o mulligan da IA sem saber o tipo concreto (polimorfismo, sem dynamic_cast) |
| 1 | Jogador | `−danoCausado, −cartasJogadas: int` com `+registrarDanoCausado(int)`, `+registrarCartaJogada()` e getters | Resumo da tela de resultado (RF14) |
| 1 | Jogador | Getters não-const e const das zonas, do herói e do tesouro; `+quantidadeCartas(): int` | A Partida e as cartas alteram as zonas; a interface só lê (const) |
| 1 | Carta | `+virtual podeSerJogada(const Partida&, const Jogador& dono, const Alvo&): bool = 0` | Cada tipo tem sua regra (mesa cheia; alvo obrigatório). A Partida confere antes de cobrar, então uma jogada recusada não muda nada |
| 1 | Carta | `+virtual texto(): string` (Criatura acrescenta as palavras-chave), `+precisaDeAlvo(Gatilho): bool`, `+getEfeitos()` | Texto da carta para o WidgetCarta e para o `operator<<` |
| 1 | Criatura | `+reiniciar()`: volta aos atributos base e recupera a Proteção ao ir para o descarte | O descarte volta a ser deck (RN31); a carta reaparece como nova |
| 1 | Criatura | `+novoTurno()` (chamado por `Mesa::novoTurno()`), `−protecaoAtiva: bool` (a palavra-chave `protecao` não muda; o estado consumido fica à parte) | Libera o ataque; separa a palavra-chave do estado para o `reiniciar()` |
| 1 | Efeito | `aplicar(Partida&, Jogador&, const Alvo&, const Criatura* origem = nullptr)`; `+alvoEhValido(...)`, `+existeAlvoValido(...)`, `+precisaDeAlvo()`, `+texto()` | `origem` cria o ModificadorRenda "enquanto na mesa" (parâmetro padrão); as validações centralizam as restrições de alvo |
| 1 | Alvo | `+descricao(): string`, `+getCriatura()`, `+getHeroi()` | Log e efeitos que precisam da criatura (Buff) |
| 1 | PilhaDeCartas | `+substituir(int, Carta*): Carta*`, `+contem(const Carta*): bool`; constante `SEM_LIMITE = 0` | Mulligan mantém a posição da carta trocada; testes e validação |
| 1 | Mesa | `+contem(const Criatura*)`, `+quantidade()`, `+criaturaEm(int)`, `+estaVazia()` | Validação de alvo e leitura pela interface |
| 1 | Partida | `+Partida(Catalogo&, string, int semente)` (sobrecarga) | Semente fixa (RNF08) e testes reproduzíveis |
| 1 | Partida | `+comprarCarta(Jogador&)`, `+adversarioDe(const Jogador&)` (sobrecarga por const), `+alvoEstaEmJogo(const Alvo&)`, `+jogadorDaVez()`, `+ehVezDoHumano()`, `+terminou()`, `+getLog()` | Usados por Efeito e JogadorIA; a IA e a interface usam a mesma porta de entrada |
| 1 | Catalogo | Implementado já na Etapa 1 com `+adicionarModelo(Carta*)` e `+adicionarHeroi(const Heroi&)`; `carregar()` fica para a Etapa 2 | A Partida depende do Catalogo; os testes preenchem por código e o `carregar()` usará os mesmos métodos |

Regras interpretadas (onde o documento de projeto não fixa o detalhe):

- A renda começa em 0, então o primeiro turno já dá renda 1.
- "Por N turnos" vale nos próximos N inícios de turno do jogador afetado.
- O bônus de 1 ou 2 Dracmas de quem joga em segundo vai para o estoque em `iniciar()`.
- O poder do herói ignora Provocar, como no Hearthstone.
- Um efeito de entrada sem alvo válido em jogo não dispara, mas a criatura entra mesmo assim. Se existe alvo válido, é preciso escolhê-lo.
- Se os dois heróis morrem na mesma ação, vence quem está na vez.
- `turno` soma os turnos dos dois lados.
- O mulligan só vale antes do primeiro turno. A carta nova é comprada antes de a antiga voltar ao deck.

## 8. Rastreabilidade dos conceitos de POO

| Conceito | Onde aparece | Argumento |
| --- | --- | --- |
| Encapsulamento | Todas as classes: atributos privados, regras dentro dos métodos (ex.: Tesouro::pagar() recusa se faltar Dracma) | Ninguém altera vida ou Dracmas por fora |
| Classe abstrata + polimorfismo | Carta::jogar(), tipo() e clonar(); Jogador::executarProximaAcao() | A Partida chama jogar() sem saber se é Criatura ou Feitiço |
| Herança só com comportamento diferente | Criatura/Feitico; JogadorHumano/JogadorIA | Monstro × Lacaio e as classes de herói diferem só em dados (DP02, DP03) |
| Composição | Jogador com Heroi, Tesouro, 3 PilhaDeCartas e Mesa; Carta com Efeito | A parte nasce e morre com o todo |
| Agregação e ownership | PilhaDeCartas e Mesa só referenciam; o Jogador é o único dono (DP01) | Evita delete duplicado e vazamento quando a carta muda de zona |
| Destrutor virtual | Carta e Jogador | delete por ponteiro da base chama o destrutor da filha |
| Sobrecarga de métodos | Criatura::atacar(Criatura&) / atacar(Heroi&); Partida::atacar() | Mesma ação, alvos diferentes |
| Sobrecarga de construtores | Alvo, Efeito, ModificadorRenda, RegistroPartida, GeradorAleatorio | Diferentes formas válidas de criar o objeto |
| Sobrecarga de operadores | Atributos + (buff); == (Carta, Atributos); << (Carta, Efeito, RegistroPartida) | Cada operador tem sentido no domínio |
| enum class | As 8 enumerações da seção 4 | Conjuntos fechados, sem números ou textos mágicos |
| std::vector | Cartas, efeitos, criaturas, registros, modificadores | Coleções de tamanho variável |
| Persistência | Catalogo (cartas.txt, herois.txt), Historico (historico.txt), Opcoes (opcoes.txt) | ifstream/ofstream + stringstream, campos separados por ; |
| Biblioteca gráfica | Camada de interface (seção 6) | Qt Widgets, sinais/slots e QTimer |
