# MITOMAGIA — Documento de Modelagem (UML)

28/11/2026 · Henzo Gabriel Scheeffer

> Este arquivo é a versão oficial da modelagem. **A UML é o artefato autoritativo:** o código segue este documento. Todo desvio feito na implementação deve ser registrado aqui (seção 7.1 e na tabela da classe afetada).

O projeto tem 21 classes de modelo e persistência, 9 classes de interface e 8 enum class em C++, divididos em três camadas: interface (Qt), modelo (regras) e persistência. A decisão central é de ownership: cada Jogador cria (new) e destrói (delete) todas as suas cartas, enquanto deck, mão, descarte e mesa apenas guardam ponteiros. Requisitos e regras de negócio estão em [DOCUMENTO_DE_PROJETO.md](DOCUMENTO_DE_PROJETO.md).

## 1. Visão da arquitetura

| Camada | Responsabilidade | Classes | Depende de |
| --- | --- | --- | --- |
| Interface | Exibir o estado, capturar cliques, timers de turno e da IA | JanelaPrincipal, TelaMenu, TelaRegras, TelaSelecaoHeroi, TelaMulligan, TelaPartida, TelaResultado, TelaHistorico, WidgetCarta | Modelo, Persistência, Qt Widgets |
| Modelo | Regras do jogo, turnos, combate, efeitos e IA | Partida, Jogador, JogadorHumano, JogadorIA, Heroi, Tesouro, ModificadorRenda, PilhaDeCartas, Mesa, Carta, Criatura, Feitico, Efeito, Atributos, Alvo, LogPartida, GeradorAleatorio | C++ padrão (QRandomGenerator isolado no GeradorAleatorio) |
| Persistência | Ler cartas, heróis e opções; gravar o histórico | Catalogo, Historico, RegistroPartida, Opcoes | Modelo (Carta, Heroi), fstream/sstream |

A interface depende do modelo e da persistência; o modelo não conhece a interface.

![Diagrama 1: as camadas interface, modelo e persistência e as dependências entre elas](uml/diagramas/1_camadas.png)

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

Notação: − privado, + público. Getters simples omitidos. As tabelas já mostram o código final: o que mudou em relação à modelagem original, e por quê, está na seção 7.1.

### 3.1 Partida e jogadores

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Partida | Controla turnos, aplica as regras e decide o fim. É a única porta de entrada das ações, para a interface e para a IA | −humano: Jogador* · −ia: Jogador* · −daVez: int · −turno: int · −resultado: ResultadoPartida · −log: LogPartida · −gerador: GeradorAleatorio · −catalogo: Catalogo& · −CARTAS_INICIAIS = 3, BONUS_SEGUNDO_MINIMO = 1, BONUS_SEGUNDO_MAXIMO = 2, INDICE_HUMANO = 0, INDICE_IA = 1 (const) | +Partida(Catalogo&, string personagem) · +Partida(Catalogo&, string personagem, int semente) (sobrecarga, RNF08) · +~Partida() · +iniciar() · +trocarCartasMulligan(Jogador&, int indice) · +iniciarTurno() · +encerrarTurno() · +desistir() · +jogarCarta(int indiceMao, const Alvo&): bool · +atacar(int atacante, int defensor): bool · +atacar(int atacante): bool (herói — sobrecarga) · +usarPoder(const Alvo&): bool · +comprarCarta(Jogador&) · consultas const que não alteram nada: +podeJogarCarta(int, const Alvo&), +podeAtacar(int, int), +podeAtacar(int) (sobrecarga), +podeUsarPoder(const Alvo&): bool · +jogadorDaVez(), +adversarioDe(const Jogador&), +getHumano(), +getIA(), +getLog() (sobrecarga const e não const) · +alvoEstaEmJogo(const Alvo&), +ehVezDoHumano(), +terminou(): bool · +getTurno(), +getResultado(), +getSemente() · −Partida(const Partida&) e −operator= (sem implementação: não copiável) · −criarJogadores(string) · −resolverMortes() · −resolverMortesDe(Jogador&): bool · −nomeComDono(const Criatura&, const Jogador&): string ("Nome (dono)" no log) · −verificarFim() |
| Jogador «abstrata» | Estado de um lado da mesa; dono das cartas | −nome: string · −heroi: Heroi · −tesouro: Tesouro · −deck, mao, descarte: PilhaDeCartas · −mesa: Mesa · −cartas: vector<Carta*> · −danoCausado, cartasJogadas: int · −LIMITE_MAO = 10 (const) | +Jogador(string, const Heroi&) · +virtual ~Jogador() (delete das cartas) · +receberCarta(Carta*) · +comprarCarta(GeradorAleatorio&) · +precisaRefazerDeck(): bool (deck vazio e descarte com cartas) · +estaDerrotado(): bool · +virtual executarProximaAcao(Partida&): bool = 0 · +virtual fazerMulligan(Partida&) = 0 · +virtual controladoPorIA(): bool = 0 · +registrarDanoCausado(int) · +registrarCartaJogada() · +getHeroi(), getTesouro(), getDeck(), getMao(), getDescarte(), getMesa() (sobrecarga const e não const) · +quantidadeCartas(): int · −Jogador(const Jogador&) e −operator= (sem implementação: não copiável) |
| JogadorHumano | Lado controlado pela interface | — | executarProximaAcao() retorna false (as ações vêm dos cliques) · fazerMulligan() não faz nada (a troca vem da TelaMulligan) · controladoPorIA() retorna false |
| JogadorIA | Decide jogadas por regras fixas, uma ação por chamada | −CUSTO_MINIMO_TROCA = 5, ATAQUE_AO_HEROI = −1, NENHUMA = −1 (const) | executarProximaAcao(Partida&): bool — 1) joga a carta mais cara que pode pagar; 2) usa o poder, se puder pagar; 3) ataca: Provocar primeiro (o de menor vida), depois troca vantajosa, senão o herói · fazerMulligan(Partida&): troca as cartas de custo ≥ 5 · controladoPorIA() retorna true · −escolherCarta(Partida&, Alvo&): int · −escolherAlvo(Partida&, const Carta&): Alvo · −escolherAtaque(Partida&, int&, int&): bool · −alvoParaDano(), alvoParaCura(), alvoParaBuff(), provocarMaisFraco(), trocaVantajosa(), morreCom() |
| Heroi | Personagem com vida, escudo e poder | −personagem: string · −classe: ClasseHeroi · −vida, vidaMaxima, escudo: int · −danoPoder, custoPoder: int · −poderUsado: bool | +Heroi(string, ClasseHeroi, int vida, int escudo, int danoPoder, int custoPoder) · +receberDano(int): int (escudo primeiro; devolve o dano efetivo) · +curar(int) (não passa da vida máxima, não regenera escudo) · +podeUsarPoder(int dracmas): bool · +marcarPoderUsado() · +novoTurno() · +estaVivo(): bool |

As seções 3.1 e 3.2 aparecem juntas no diagrama 3:

![Diagrama 3: Partida, jogadores, herói, Dracmas e zonas](uml/diagramas/3_partida_e_jogadores.png)

### 3.2 Recursos e zonas

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Tesouro | Dracmas: estoque, renda e modificadores | −estoque, renda: int · −RENDA_MAXIMA = 6, RENDA_MINIMA = 1, ESTOQUE_MAXIMO = 10 (const) · −modificadores: vector<ModificadorRenda> | +Tesouro() · +iniciarTurno() · +pagar(int): bool · +receber(int) · +retirar(int): int (roubo) · +adicionarModificador(const ModificadorRenda&) · +removerModificadoresDe(const Criatura*) · +rendaEfetiva(): int · +getModificadores() |
| ModificadorRenda | Um efeito de renda ativo | −valor: int (+1 ou −1) · −turnosRestantes: int (−1 = enquanto na mesa) · −origem: const Criatura* | +ModificadorRenda(int valor, int turnos) · +ModificadorRenda(int valor, const Criatura*) (sobrecarga) · +passarTurno(): bool (expirou?) · +ehEnquantoNaMesa(): bool |
| PilhaDeCartas | Sequência de cartas com limite opcional (deck, mão, descarte) | −cartas: vector<Carta*> · −limite: int · constante do arquivo SEM_LIMITE = 0 | +PilhaDeCartas(int limite = SEM_LIMITE) · +adicionar(Carta*): bool · +retirarTopo(): Carta* · +remover(int): Carta* · +substituir(int, Carta*): Carta* (mulligan) · +embaralhar(GeradorAleatorio&) (Fisher-Yates) · +transferirTudoPara(PilhaDeCartas&) · +quantidade(), cartaEm(int), contem(const Carta*), estaVazia(), estaCheia() · −indiceValido(int): bool |
| Mesa | Criaturas em campo | −criaturas: vector<Criatura*> · −LIMITE = 7 (const) | +adicionar(Criatura*): bool · +remover(int): Criatura* · +novoTurno() (libera ataques) · +temProvocar(): bool · +estaCheia(), estaVazia(): bool · +quantidade(), criaturaEm(int), contem(const Criatura*) |

### 3.3 Cartas e efeitos

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Carta «abstrata» | Dados e comportamento comuns de toda carta | −id, nome, caminhoArte, frase: string · −custo: int · −classe: ClasseCarta · −efeitos: vector<Efeito> | +Carta(id, nome, custo, classe, arte) · +virtual ~Carta() · +virtual jogar(Partida&, Jogador& dono, const Alvo&) = 0 · +virtual podeSerJogada(const Partida&, const Jogador& dono, const Alvo&): bool = 0 · +virtual tipo(): TipoCarta = 0 · +virtual descricaoTipo(): string = 0 · +virtual clonar(): Carta* = 0 · +virtual texto(): string · +virtual getAtributos(): Atributos (0/0) · +adicionarEfeito(const Efeito&) · +getEfeitos() · +precisaDeAlvo(Gatilho): bool · +setFrase(string) · +operator==(const Carta&) (mesmo id) · operator<<(ostream&, const Carta&) |
| Criatura | Carta que fica na mesa e combate | −categoria: CategoriaCriatura · −base: Atributos · −ataque, vida, vidaMaxima: int · −provocar, investida, protecao: bool (palavras-chave) · −protecaoAtiva: bool (estado) · −jaAtacou, entrouNesteTurno: bool | jogar() override (vai para a mesa, dispara AoEntrarEmCampo, registra EnquantoNaMesa) · podeSerJogada() override (mesa cheia; alvo do efeito de entrada) · tipo(), descricaoTipo() ("Criatura — Monstro/Lacaio"), clonar(), texto() (acrescenta as palavras-chave), getAtributos() override · +atacar(Criatura&, int& danoSofrido): int (dano mútuo; devolve o dano efetivo causado) · +atacar(Heroi&): int (sobrecarga) · +receberDano(int): int (Proteção absorve o primeiro; devolve a vida perdida de fato) · +curar(int) · +aplicarBuff(const Atributos&) · +podeAtacar(), estaViva(), estaProtegida(): bool · +novoTurno() · +reiniciar() (volta aos atributos base ao ir para o descarte) |
| Feitico | Carta de efeito imediato | — | jogar() override (aplica os efeitos AoJogar e vai para o descarte) · podeSerJogada() override (alvo obrigatório) · tipo(), descricaoTipo() ("Feitiço"), clonar() · +precisaDeAlvo(): bool |
| Efeito | Um efeito de carta como valor | −tipo: TipoEfeito · −valor: int · −bonus: Atributos · −gatilho: Gatilho · −alvo: TipoAlvo · −duracao: int (0 = imediato) | +Efeito(TipoEfeito, int valor, Gatilho, TipoAlvo, int duracao = 0) · +Efeito(const Atributos& bonus, Gatilho, TipoAlvo) (Buff — sobrecarga) · +aplicar(Partida&, Jogador& dono, const Alvo&, const Criatura* origem = nullptr) · +precisaDeAlvo(): bool · +alvoEhValido(const Partida&, const Jogador&, const Alvo&): bool · +existeAlvoValido(const Partida&, const Jogador&): bool · +texto(): string · operator<<(ostream&, const Efeito&) (texto da carta) |
| Atributos | Par ataque/vida | −ataque, vida: int | +Atributos(int ataque = 0, int vida = 0) · +operator+(const Atributos&): Atributos · +operator==(const Atributos&): bool |
| Alvo | Referência leve ao alvo escolhido (criatura ou herói) | −criatura: Criatura* · −heroi: Heroi* | +Alvo() (nenhum) · +Alvo(Criatura&) · +Alvo(Heroi&) (sobrecarga de construtores) · +receberDano(int): int (dano efetivo) · +curar(int) · +ehCriatura(), ehHeroi(), ehValido(): bool · +descricao(): string · +getCriatura(), getHeroi() |

![Diagrama 4: Carta, Criatura, Feitico, Efeito, Atributos e Alvo](uml/diagramas/4_cartas_e_efeitos.png)

### 3.4 Persistência e utilitários

| Classe | Responsabilidade | Atributos | Métodos principais |
| --- | --- | --- | --- |
| Catalogo | Lê cartas e heróis dos arquivos e monta decks | −modelos: vector<Carta*> · −herois: vector<Heroi> · −CARTAS_NEUTRAS_POR_DECK = 5, CARTAS_DA_CLASSE_POR_DECK = 5 (const) | +Catalogo() · +~Catalogo() (delete dos modelos) · +carregar(const string& cartas, const string& herois): bool · +adicionarModelo(Carta*) (passa a ser o dono) · +adicionarHeroi(const Heroi&) · +montarDeck(Jogador&, ClasseHeroi) (5 neutras + 5 da classe, via clonar()) · +heroiPorNome(string): Heroi · +heroiAleatorio(GeradorAleatorio&): Heroi · +quantidadeModelos(), modeloEm(int), quantidadeHerois(), heroiEm(int) · −Catalogo(const Catalogo&) e −operator= (sem implementação: não copiável) · −carregarCartas(), carregarHerois(), lerCarta(), lerEfeito(), lerClasse(), lerPersonagem() (validam tudo antes do new) |
| Historico | Histórico e estatísticas | −registros: vector<RegistroPartida> | +registrar(const RegistroPartida&) (recusa partida em andamento) · +salvar(const string&): bool const · +carregar(const string&): bool · +vitorias(ClasseHeroi), derrotas(ClasseHeroi): int · +vitorias(const string& personagem), derrotas(const string&): int (sobrecarga) · +quantidade(), registroEm(int) |
| RegistroPartida | Uma partida terminada | −data, heroiJogador, heroiIA: string · −classeJogador: ClasseHeroi · −resultado: ResultadoPartida · −turnos: int · −valido: bool | +RegistroPartida(data, heroiJogador, classeJogador, heroiIA, resultado, turnos) · +RegistroPartida(const string& linha) (lê do arquivo — sobrecarga) · +ehValido(): bool · operator<< (grava a linha) |
| Opcoes | Preferências do jogador | −pausaIA: int (ms) · −relogioLigado: bool · −PAUSA_IA_PADRAO = 1000, PAUSA_IA_MINIMA = 200, PAUSA_IA_MAXIMA = 5000, RELOGIO_LIGADO_PADRAO = true (const) | +carregar(const string&): bool (chave que falta mantém o padrão) · +salvar(const string&): bool const · +getPausaIA() · +setPausaIA(int) (sempre dentro da faixa) · +getPausaIAMinima(), getPausaIAMaxima() · +getRelogioLigado(): bool · +setRelogioLigado(bool) |
| LogPartida | Eventos exibidos no canto esquerdo | −linhas: vector<string> | +registrar(const string&) · +ultimas(int n): vector<string> · +quantidade(): int |
| GeradorAleatorio | Único ponto de aleatoriedade; encapsula o QRandomGenerator — única classe do modelo que inclui um cabeçalho do Qt | −semente: int · −motor: QRandomGenerator | +GeradorAleatorio() (semente aleatória) · +GeradorAleatorio(int semente) (fixa — sobrecarga) · +inteiro(int min, int max): int · +getSemente(): int |

LogPartida e GeradorAleatorio pertencem ao modelo e aparecem no diagrama 3. As quatro classes de persistência estão no diagrama 5:

![Diagrama 5: Catalogo, Historico, RegistroPartida e Opcoes](uml/diagramas/5_persistencia.png)

### 3.5 Funções livres

Quatro cabeçalhos têm funções que não guardam estado, por isso não são classes:

| Cabeçalho | Camada | Funções |
| --- | --- | --- |
| `modelo/Enumeracoes.h` | Modelo | `paraTexto(X)` e `deTexto(const string&, X&): bool`, sobrecarregadas para as 8 enumerações (leitura e gravação dos .txt) |
| `modelo/Tesouro.h` | Modelo | `textoDracmas(int)`: a quantia com singular e plural ("1 Dracma", "2 Dracmas"), usada no log, no texto das cartas e nas telas |
| `persistencia/Campos.h` | Persistência | `separarCampos`, `limparEspacos`, `removerMarcaUtf8`, `linhaIgnoravel`, `lerInteiro` (sem std::stoi, que lançaria exceção), `lerLinhasDoArquivo`, `avisarLinhaIgnorada` e as constantes dos separadores |
| `interface/Estilo.h` | Interface | `corDaClasse` e `nomeDaClasse` (sobrecarga para ClasseCarta e ClasseHeroi), `identidadeDaClasse`, `caminhoArteCarta`, `caminhoArteHeroi`, `folhaDeEstilo`, `estiloDoHeroi` |

## 4. Enumerações

| enum class | Valores | Uso |
| --- | --- | --- |
| ClasseHeroi | Deus, Semideus, Tita | Classe do herói |
| ClasseCarta | Neutra, Deus, Semideus, Tita | A que classe a carta pertence |
| TipoCarta | Criatura, Feitico | Leitura do arquivo e exibição |
| CategoriaCriatura | Monstro, Lacaio | Só visual e balanceamento |
| TipoEfeito | Dano, Cura, ComprarCarta, GanharDracmas, Buff, AumentarRenda, RoubarDracmas, ReduzirRenda | Qual efeito aplicar |
| Gatilho | AoJogar, AoEntrarEmCampo, AoMorrer, EnquantoNaMesa | Quando o efeito dispara |
| TipoAlvo | Escolhido, CriaturaEscolhida, CriaturaAliada, ProprioHeroi, HeroiInimigo, Nenhum | Quem recebe o efeito. CriaturaEscolhida e CriaturaAliada restringem o alvo de T3, D4 e S2 (seção 7.1) |
| ResultadoPartida | EmAndamento, Vitoria, Derrota | Estado final, visto pelo jogador |

As 8 ficam em `src/modelo/Enumeracoes.h`. A interface tem mais duas, que só existem nas telas: `ModoSelecao` e `DestaqueCarta` (seção 6).

![Diagrama 6: as 8 enumerações](uml/diagramas/6_enumeracoes.png)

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
| Criatura, Feitico | Herança | Carta | — | jogar(), podeSerJogada(), tipo(), descricaoTipo() e clonar() polimórficos |
| Carta | Composição | Efeito | 0..* | Efeitos são valores (vector<Efeito>) |
| Criatura | Composição | Atributos | 1 | Ataque/vida base; operator+ aplica buff |
| Tesouro | Composição | ModificadorRenda | 0..* | Efeitos de renda ativos (por N turnos ou enquanto a criatura de origem estiver na mesa) |
| ModificadorRenda | Associação | Criatura | 0..1 | Origem do efeito "enquanto na mesa"; nullptr quando é por turnos |
| Catalogo | Composição | Carta | 20 | Modelos lidos de cartas.txt; o deck recebe cópias via clonar() |
| Historico | Composição | RegistroPartida | 0..* | Uma linha de historico.txt por partida |
| Efeito, Carta, Heroi | Dependência | Alvo | — | Alvo chega como parâmetro; não é guardado |

## 6. Camada de interface (Qt)

| Classe | Herda de | Papel | Membros principais |
| --- | --- | --- | --- |
| JanelaPrincipal | QMainWindow | QStackedWidget com as telas; dona do Catalogo, Historico, Opcoes e da Partida atual (new ao começar, delete ao voltar ao menu) | −telas: QStackedWidget* · −catalogo: Catalogo · −historico: Historico · −opcoes: Opcoes · −partida: Partida* · −semente: int · +JanelaPrincipal(int semente = SEM_SEMENTE) · +dadosCarregados(): bool · slots que trocam de tela, começam e terminam a partida e gravam historico.txt e opcoes.txt |
| TelaMenu | QWidget | Botões Jogar, Regras, Histórico e Sair | sinais jogarPedido(), regrasPedido(), historicoPedido(), sairPedido() |
| TelaRegras | QWidget | "Como jogar": texto fixo da seção 5 do documento de projeto, em seis blocos; os números das classes vêm do Catalogo | −catalogo: const Catalogo& · +TelaRegras(const Catalogo&) · sinal voltarPedido() |
| TelaSelecaoHeroi | QWidget | Lista os 9 personagens com vida, escudo e poder, por classe | +TelaSelecaoHeroi(const Catalogo&) · sinais heroiEscolhido(QString), voltarPedido() |
| TelaMulligan | QWidget | Mostra a mão inicial e permite trocar cartas | −partida: Partida* · +mostrar(Partida*) · +desligar() · sinal mulliganConcluido() |
| TelaPartida | QWidget | Desenha heróis, mesa e mão a partir da Partida; QTimer de 60 s do turno (desligável na aba Opções); QTimer da pausa chama executarProximaAcao(); log e aba Opções no canto esquerdo | −partida: Partida* · −opcoes: Opcoes& · −timerTurno, −timerIA: QTimer* · −modo: ModoSelecao {Nenhum, Carta, Ataque, Poder} · +comecar(Partida*) · +desligar() · slot relogioAlterado(bool) · sinais partidaTerminada(), opcoesAlteradas() |
| WidgetCarta | QFrame | Desenha a carta (arte ou placeholder, custo, ataque/vida, texto) ou o verso; emite um sinal ao ser clicada | −carta: const Carta* · −destaque: DestaqueCarta {Nenhum, Disponivel, Selecionada, AlvoValido} · +setCarta(const Carta*) · +setDestaque(DestaqueCarta) · +setEstado(QString) · sinal clicada() |
| TelaResultado | QWidget | Vitória/Derrota e resumo da partida | −partida: Partida* · +mostrar(Partida*) · +desligar() · sinal voltarAoMenuPedido() |
| TelaHistorico | QWidget | Partidas anteriores e estatísticas por herói e por classe | +TelaHistorico(const Historico&, const Catalogo&) · +atualizar() · sinal voltarPedido() |

As telas guardam apenas ponteiros para a Partida e chamam seus métodos públicos. Antes do delete da Partida, a JanelaPrincipal chama `desligar()` nas telas, que esquecem a Partida e as cartas mostradas. Os widgets seguem a posse por parent do Qt (QObject), um mecanismo separado do new/delete do modelo. Os sinais são ligados a slots nomeados, sem lambdas.

No diagrama 7 do Astah, os membros desta tabela aparecem como atributos e operações. Os demais membros das telas (layouts, rótulos, slots de clique) ficam a critério da implementação.

![Diagrama 7: a camada de interface, com as classes base do Qt](uml/diagramas/7_interface_qt.png)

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

Mudanças feitas no código em relação à modelagem original, aprovadas pelo autor. Elas já estão incorporadas às seções 3 a 6 e ao script do Astah; esta tabela registra o que mudou em cada etapa e por quê.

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
| 1 | Catalogo | Implementado já na Etapa 1 com `+adicionarModelo(Carta*)` e `+adicionarHeroi(const Heroi&)`; `carregar()` fica para a Etapa 2 | A Partida depende do Catalogo; os testes preenchem por código e o `carregar()` usa os mesmos métodos |
| 2 | Enumeracoes | Funções livres sobrecarregadas `paraTexto(X)` e `deTexto(const string&, X&): bool` para as 8 enumerações (`Enumeracoes.cpp`) | Ler e gravar os .txt com os nomes dos valores; `deTexto` usa `paraTexto`, então o texto de cada valor fica em um lugar só |
| 2 | (novo) Campos | Funções livres da persistência (`Campos.h`): `separarCampos`, `limparEspacos`, `lerInteiro`, `lerLinhasDoArquivo`, `avisarLinhaIgnorada` e as constantes dos separadores. Não é uma classe, porque não guarda estado | Evita repetir o mesmo código nas 4 classes. `lerInteiro` confere o texto antes do `std::stoi`, que lançaria exceção com texto inválido (try/catch é proibido) |
| 2 | Carta | `−frase: string` com `+setFrase()`/`+getFrase()`; `+virtual getAtributos(): Atributos` (0/0 na carta genérica; ataque/vida atuais na Criatura) | A frase cômica do catálogo vem do arquivo. `getAtributos()` deixa a interface mostrar ataque/vida de uma carta da mão sem cast |
| 2 | Catalogo | `carregar()` com auxiliares privados (`lerCarta`, `lerEfeito`, `lerClasse`, `lerPersonagem`…). O herois.txt tem linhas `CLASSE` (números) e `PERSONAGEM` (nome e classe) | Valida tudo antes do `new`; uma linha inválida não cria carta. Os personagens usam os números da classe (RN14) |
| 2 | RegistroPartida | `−classeJogador: ClasseHeroi` e `+ehValido(): bool`; o construtor que lê a linha só marca se ela é válida | `Historico::vitorias(ClasseHeroi)` precisa da classe e o registro continua correto se herois.txt mudar. Sem exceções, o construtor não tem como recusar a linha |
| 2 | Historico | Sobrecargas `+vitorias(const string& personagem)`/`+derrotas(...)`, `+quantidade()`, `+registroEm(int)`; `salvar()` é const | Estatísticas por herói (RF15) além de por classe; leitura pela TelaHistorico |
| 2 | Opcoes | `+getPausaIA()`/`+setPausaIA(int)`, com a pausa limitada entre 200 e 5000 ms; `salvar()` é const | Valor fora da faixa no arquivo não quebra a IA |
| 3 | Partida | Consultas const `+podeJogarCarta(int, const Alvo&)`, `+podeAtacar(int, int)`, `+podeAtacar(int)` (sobrecarga, como `atacar`) e `+podeUsarPoder(const Alvo&)`. `jogarCarta`, `atacar` e `usarPoder` chamam essas consultas antes de agir | A TelaPartida destaca as cartas jogáveis e os alvos válidos perguntando ao modelo. A regra continua em um lugar só (DP11), sem cópia na interface |
| 3 | Carta | `+virtual descricaoTipo(): string = 0`. Criatura devolve "Criatura — Monstro/Lacaio", Feitico devolve "Feitiço" | O WidgetCarta mostra a categoria (RN18) sem cast, no mesmo padrão de `getAtributos()` |
| 3 | (novo) Estilo | Funções livres da interface (`Estilo.h`): `corDaClasse` e `nomeDaClasse` (sobrecarga para ClasseCarta e ClasseHeroi), caminhos da arte no .qrc e folhas de estilo | Usadas por várias telas. Não guardam estado, como `Campos.h` |
| 3 | WidgetCarta | `+setCarta(const Carta*)`, `+setDestaque(DestaqueCarta)`, `+setEstado(QString)` e a enumeração `DestaqueCarta {Nenhum, Disponivel, Selecionada, AlvoValido}`. Sem carta (`nullptr`), desenha o verso | Um só widget para mão, mesa, mulligan e mão virada da IA (RN33). A tela reaproveita os widgets em vez de recriá-los a cada jogada |
| 3 | TelaPartida | Enumeração `ModoSelecao {Nenhum, Carta, Ataque, Poder}` (clicar na carta e depois no alvo); sinais `partidaTerminada()` e `opcoesAlteradas()`. A aba Opções tem, além de Desistir, a pausa da IA (RF17) e a semente da partida (RNF08) | Todas as cartas ligam em um slot só; `sender()` comparado com os vetores de widgets dá a zona e a posição, sem cast |
| 3 | TelaMulligan, TelaPartida, TelaResultado | `+mostrar(Partida*)` / `+comecar(Partida*)` e `+desligar()` | A JanelaPrincipal zera o ponteiro das telas antes do delete da Partida: nenhuma tela fica com ponteiro solto |
| 3 | recursos.qrc | Entradas de pasta (`arte/cartas`, `arte/herois`) em vez de um `<file>` por imagem | O rcc recusa um `<file>` inexistente. Com pastas, uma imagem nova entra no build sem editar o .qrc (é preciso rodar o CMake de novo) |
| 4 | Opcoes | `+getPausaIAMinima()` e `+getPausaIAMaxima()` | O campo da pausa na aba Opções usa a mesma faixa do Opcoes, em vez de aceitar valores que depois seriam corrigidos |
| 4 | TelaMulligan, TelaPartida | `desligar()` também tira a carta de cada WidgetCarta (`setCarta(nullptr)`) | Sem isso, os widgets ficavam com ponteiros para cartas já apagadas junto com a Partida |
| v1.1 A | Heroi, Criatura, Alvo | `receberDano(int)` passa a devolver `int`: o dano efetivo (o que saiu do escudo e da vida). A Proteção devolve 0, e o dano além da vida restante não conta | O "dano causado" da tela de resultado (RF14) somava o valor nominal. Cada objeto sabe quanto perdeu de fato (encapsulamento); quem causa o dano só soma o que recebeu de volta |
| v1.1 A | Criatura | `atacar(Criatura& defensor, int& danoSofrido): int` e `atacar(Heroi&): int`. As duas devolvem o dano efetivo causado; no combate entre criaturas, o dano do contra-ataque volta pelo parâmetro por referência | O dano mútuo tem dois valores (causado e sofrido). Um parâmetro por referência evita criar uma classe só para isso. A sobrecarga continua: os parâmetros mudam |
| v1.1 A | Jogador | `+precisaRefazerDeck(): bool` (consulta const), usada por `comprarCarta()` e pela Partida | O Jogador não conhece o log. A Partida pergunta antes da compra e registra "embaralha o descarte, que vira o novo deck"; a regra (RN31) continua num lugar só |
| v1.1 A | Partida | `−nomeComDono(const Criatura&, const Jogador&): string`. O log do ataque e da morte mostra o dono: "Hoplita Estagiário (Você) ataca Hoplita Estagiário (IA)", "… (IA) morre" | Com nomes iguais nos dois lados, o log não dizia de quem era cada criatura. "Morre" não tem marca de gênero, ao contrário de "é destruída" |
| v1.1 A | (novo) `textoDracmas` | Função livre em `Tesouro.h` | Singular e plural ("1 Dracma") em um lugar só, para o modelo e a interface |
| v1.1 C | (nova) TelaRegras | Tela "Como jogar" no QStackedWidget, aberta pelo novo sinal `TelaMenu::regrasPedido()`; a JanelaPrincipal é dona dela, como das outras telas | Item "Tela de Regras" do backlog. O texto é fixo (seção 5 do documento); os números das classes são lidos do Catalogo, para não repetir o `herois.txt` (DP03) |
| v1.1 C | Opcoes | `−relogioLigado: bool` (padrão ligado), com `+getRelogioLigado()` e `+setRelogioLigado(bool)`, gravado como `relogioLigado;1` ou `;0`. Um `opcoes.txt` antigo, sem a chave, mantém o padrão | Item "Tela de Opções completa" do backlog. O Opcoes continua sendo o único lugar das preferências |
| v1.1 C | TelaPartida | Caixa "Relógio de 60 s por turno" na aba Opções e o slot `relogioAlterado(bool)`. Desligado, o timerTurno não corre e o centro mostra "sem limite de tempo"; religado, o turno atual ganha 60 s novos | O relógio sempre foi da interface (timerTurno); a opção só decide se ele corre |
| v1.1 C | Estilo | `identidadeDaClasse(ClasseHeroi)` saiu do `TelaSelecaoHeroi.cpp` para o `Estilo.h` | A seleção de herói e a Tela de Regras usam o mesmo texto, sem repetição |

Regras interpretadas (onde o documento de projeto não fixa o detalhe):

- A renda começa em 0, então o primeiro turno já dá renda 1.
- "Por N turnos" vale nos próximos N inícios de turno do jogador afetado.
- O bônus de 1 ou 2 Dracmas de quem joga em segundo vai para o estoque em `iniciar()`.
- O poder do herói ignora Provocar, como no Hearthstone.
- Um efeito de entrada sem alvo válido em jogo não dispara, mas a criatura entra mesmo assim. Se existe alvo válido, é preciso escolhê-lo.
- Se os dois heróis morrem na mesma ação, vence quem está na vez.
- `turno` soma os turnos dos dois lados.
- O mulligan só vale antes do primeiro turno. A carta nova é comprada antes de a antiga voltar ao deck.
- O relógio de 60 s recomeça a cada turno e, ao zerar, encerra o turno de quem está na vez, humano ou IA. Enquanto a pergunta "Desistir?" está aberta, os dois timers ficam parados.
- Com o relógio desligado na aba Opções, nenhum turno tem limite de tempo: o do humano acaba no botão, e a IA encerra o seu quando não tem mais o que fazer. Religado no meio de um turno, o relógio começa de novo em 60 s.
- Com `--semente N`, todas as partidas daquela execução usam a semente N.
- Uma carta com efeito de entrada que tem alvo válido em jogo exige o segundo clique. Sem alvo válido, ela é jogada direto.

## 8. Rastreabilidade dos conceitos de POO

| Conceito | Onde aparece | Argumento |
| --- | --- | --- |
| Encapsulamento | Todas as classes: atributos privados, regras dentro dos métodos (ex.: Tesouro::pagar() recusa se faltar Dracma) | Ninguém altera vida ou Dracmas por fora |
| Classe abstrata + polimorfismo | Carta::jogar(), podeSerJogada(), tipo(), descricaoTipo() e clonar(); Jogador::executarProximaAcao(), fazerMulligan() e controladoPorIA() | A Partida chama jogar() sem saber se é Criatura ou Feitiço; a TelaPartida chama executarProximaAcao() sem saber que é a IA |
| Herança só com comportamento diferente | Criatura/Feitico; JogadorHumano/JogadorIA | Monstro × Lacaio e as classes de herói diferem só em dados (DP02, DP03) |
| Composição | Jogador com Heroi, Tesouro, 3 PilhaDeCartas e Mesa; Carta com Efeito | A parte nasce e morre com o todo |
| Agregação e ownership | PilhaDeCartas e Mesa só referenciam; o Jogador é o único dono (DP01) | Evita delete duplicado e vazamento quando a carta muda de zona |
| Destrutor virtual | Carta e Jogador | delete por ponteiro da base chama o destrutor da filha |
| Ciclo de vida e cópia | Partida, Jogador e Catalogo têm construtor de cópia e operator= privados e sem implementação | Donos de memória não podem ser copiados: a cópia faria delete duplicado |
| Sobrecarga de métodos | Criatura::atacar(Criatura&, int&) / atacar(Heroi&); Partida::atacar() e podeAtacar(); Historico::vitorias(ClasseHeroi) / vitorias(string); getters const e não const do Jogador | Mesma ação, alvos ou leitores diferentes |
| Parâmetros padrão | PilhaDeCartas(limite = SEM_LIMITE), Atributos(0, 0), Efeito(..., duracao = 0), Efeito::aplicar(..., origem = nullptr), JanelaPrincipal(semente = SEM_SEMENTE) | O caso comum não precisa repetir o valor |
| Sobrecarga de construtores | Alvo, Efeito, ModificadorRenda, RegistroPartida, GeradorAleatorio | Diferentes formas válidas de criar o objeto |
| Sobrecarga de operadores | Atributos + (buff); == (Carta, Atributos); << (Carta, Efeito, RegistroPartida) | Cada operador tem sentido no domínio |
| enum class | As 8 enumerações da seção 4 | Conjuntos fechados, sem números ou textos mágicos |
| std::vector | Cartas, efeitos, criaturas, registros, modificadores | Coleções de tamanho variável |
| Persistência | Catalogo (cartas.txt, herois.txt), Historico (historico.txt), Opcoes (opcoes.txt) | ifstream/ofstream + stringstream, campos separados por ; |
| Biblioteca gráfica | Camada de interface (seção 6) | Qt Widgets, sinais/slots e QTimer |
