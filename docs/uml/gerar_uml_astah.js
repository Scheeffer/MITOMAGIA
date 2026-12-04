// ------------------- MITOMAGIA - GERADOR DO MODELO UML NO ASTAH --- //
// Uso: Astah UML > Tools > Script Editor (ECMAScript), com um projeto NOVO e vazio aberto:
//   load('<pasta do repositorio>/docs/uml/gerar_uml_astah.js');
// Fonte da verdade: docs/MODELAGEM_UML.md. Se a modelagem mudar, atualize os dados
// abaixo e rode de novo em um projeto vazio (o script nao apaga nada).

var TM = Java.type('com.change_vision.jude.api.inf.editor.TransactionManager');
var projeto = astah.getProject();
var ed = astah.getModelEditorFactory().getBasicModelEditor();
var de = astah.getDiagramEditorFactory().getClassDiagramEditor();

var avisos = [];
var VIS = { '-': 'private', '+': 'public', '#': 'protected', '~': 'package' };
var PAC = {};
var C = {};
var RELACOES = [];

/* Executa f e registra o erro em avisos, sem abortar a transacao */
function tenta(descricao, f) {
  try { return f(); } catch (e) { avisos.push(descricao + ': ' + e); return null; }
}

function ponto(x, y) { return new java.awt.geom.Point2D.Double(x, y); }

// ------------------- DADOS: PACOTES E CLASSES EXTERNAS --- //

var PACOTES = ['interface', 'modelo', 'persistencia', 'std', 'Qt'];
var EXTERNAS = [
  ['std', 'ostream'],
  ['Qt', 'QMainWindow'], ['Qt', 'QWidget'], ['Qt', 'QFrame'],
  ['Qt', 'QStackedWidget'], ['Qt', 'QTimer'], ['Qt', 'QRandomGenerator']
];

// ------------------- DADOS: ENUMERACOES (secao 4) --- //

var ENUMS = [
  ['ClasseHeroi', 'Classe do her\u00f3i', ['Deus', 'Semideus', 'Tita']],
  ['ClasseCarta', 'A que classe a carta pertence', ['Neutra', 'Deus', 'Semideus', 'Tita']],
  ['TipoCarta', 'Leitura do arquivo e exibi\u00e7\u00e3o', ['Criatura', 'Feitico']],
  ['CategoriaCriatura', 'S\u00f3 visual e balanceamento (DP02)', ['Monstro', 'Lacaio']],
  ['TipoEfeito', 'Qual efeito aplicar', ['Dano', 'Cura', 'ComprarCarta', 'GanharDracmas', 'Buff', 'AumentarRenda', 'RoubarDracmas', 'ReduzirRenda']],
  ['Gatilho', 'Quando o efeito dispara', ['AoJogar', 'AoEntrarEmCampo', 'AoMorrer', 'EnquantoNaMesa']],
  ['TipoAlvo', 'Quem recebe o efeito', ['Escolhido', 'CriaturaEscolhida', 'CriaturaAliada', 'ProprioHeroi', 'HeroiInimigo', 'Nenhum']],
  ['ResultadoPartida', 'Estado final, visto pelo jogador', ['EmAndamento', 'Vitoria', 'Derrota']]
];

// ------------------- DADOS: CLASSES (secoes 3 e 6) --- //
// Atributo: "vis nome: tipo [= valor] [{const}]"
// Operacao: "[<<estereotipo>> ...] vis nome(param: tipo [= padrao], ...)[: retorno] [{abstract}]"
// {abstract} = virtual pura (= 0); <<virtual>> = virtual com corpo; <<livre>> = funcao nao membro.

var CLASSES = [
  // ---------- modelo: partida e jogadores ----------
  { pac: 'modelo', nome: 'Partida', def: 'Controla turnos, aplica as regras e decide o fim; única porta de entrada das ações',
    at: ['-humano: Jogador*', '-ia: Jogador*', '-daVez: int', '-turno: int', '-resultado: ResultadoPartida',
         '-log: LogPartida', '-gerador: GeradorAleatorio', '-catalogo: Catalogo&',
         '-CARTAS_INICIAIS: int = 3 {const}', '-BONUS_SEGUNDO_MINIMO: int = 1 {const}', '-BONUS_SEGUNDO_MAXIMO: int = 2 {const}',
         '-INDICE_HUMANO: int = 0 {const}', '-INDICE_IA: int = 1 {const}'],
    op: ['+Partida(catalogo: Catalogo&, personagem: const string&)',
         '+Partida(catalogo: Catalogo&, personagem: const string&, semente: int)', '+~Partida()', '+iniciar(): void',
         '+trocarCartasMulligan(jogador: Jogador&, indice: int): void', '+iniciarTurno(): void', '+encerrarTurno(): void',
         '+desistir(): void', '+jogarCarta(indiceMao: int, alvo: const Alvo&): bool',
         '+atacar(atacante: int, defensor: int): bool', '+atacar(atacante: int): bool', '+usarPoder(alvo: const Alvo&): bool',
         '+comprarCarta(jogador: Jogador&): void',
         '+podeJogarCarta(indiceMao: int, alvo: const Alvo&): bool', '+podeAtacar(atacante: int, defensor: int): bool',
         '+podeAtacar(atacante: int): bool', '+podeUsarPoder(alvo: const Alvo&): bool',
         '+jogadorDaVez(): Jogador&', '+adversarioDe(jogador: const Jogador&): Jogador&',
         '+alvoEstaEmJogo(alvo: const Alvo&): bool', '+ehVezDoHumano(): bool', '+terminou(): bool',
         '-Partida(outra: const Partida&)', '-operator=(outra: const Partida&): Partida&',
         '-criarJogadores(personagem: const string&): void', '-resolverMortes(): void',
         '-resolverMortesDe(jogador: Jogador&): bool',
         '-nomeComDono(criatura: const Criatura&, dono: const Jogador&): string', '-verificarFim(): void'] },
  { pac: 'modelo', nome: 'Jogador', abstrata: true, def: 'Estado de um lado da mesa; dono de todas as suas cartas (DP01)',
    at: ['-nome: string', '-heroi: Heroi', '-tesouro: Tesouro', '-deck: PilhaDeCartas', '-mao: PilhaDeCartas',
         '-descarte: PilhaDeCartas', '-mesa: Mesa', '-cartas: vector<Carta*>', '-danoCausado: int', '-cartasJogadas: int',
         '-LIMITE_MAO: int = 10 {const}'],
    op: ['+Jogador(nome: const string&, heroi: const Heroi&)', '«virtual» +~Jogador()', '+receberCarta(carta: Carta*): void',
         '+comprarCarta(gerador: GeradorAleatorio&): void', '+precisaRefazerDeck(): bool', '+estaDerrotado(): bool',
         '+executarProximaAcao(partida: Partida&): bool {abstract}', '+fazerMulligan(partida: Partida&): void {abstract}',
         '+controladoPorIA(): bool {abstract}', '+registrarDanoCausado(dano: int): void', '+registrarCartaJogada(): void',
         '+quantidadeCartas(): int', '-Jogador(outro: const Jogador&)', '-operator=(outro: const Jogador&): Jogador&'] },
  { pac: 'modelo', nome: 'JogadorHumano', def: 'Lado controlado pela interface (ações vêm dos cliques)',
    at: [],
    op: ['+JogadorHumano(nome: const string&, heroi: const Heroi&)',
         '«override» +executarProximaAcao(partida: Partida&): bool', '«override» +fazerMulligan(partida: Partida&): void',
         '«override» +controladoPorIA(): bool'] },
  { pac: 'modelo', nome: 'JogadorIA', def: 'Decide jogadas por regras fixas, uma ação por chamada (DP05)',
    at: ['-CUSTO_MINIMO_TROCA: int = 5 {const}', '-ATAQUE_AO_HEROI: int = -1 {const}', '-NENHUMA: int = -1 {const}'],
    op: ['+JogadorIA(nome: const string&, heroi: const Heroi&)',
         '«override» +executarProximaAcao(partida: Partida&): bool', '«override» +fazerMulligan(partida: Partida&): void',
         '«override» +controladoPorIA(): bool',
         '-escolherCarta(partida: Partida&, alvoEscolhido: Alvo&): int', '-escolherAlvo(partida: Partida&, carta: const Carta&): Alvo',
         '-escolherAtaque(partida: Partida&, atacante: int&, defensor: int&): bool',
         '-alvoParaDano(inimigo: Jogador&, dano: int, podeSerHeroi: bool): Alvo', '-alvoParaCura(): Alvo', '-alvoParaBuff(): Alvo',
         '-provocarMaisFraco(mesaInimiga: const Mesa&): int', '-trocaVantajosa(atacante: const Criatura&, mesaInimiga: const Mesa&): int',
         '-morreCom(criatura: const Criatura&, dano: int): bool'] },
  { pac: 'modelo', nome: 'Heroi', def: 'Personagem com vida, escudo e poder (classes de herói por dados, DP03)',
    at: ['-personagem: string', '-classe: ClasseHeroi', '-vida: int', '-vidaMaxima: int', '-escudo: int',
         '-danoPoder: int', '-custoPoder: int', '-poderUsado: bool'],
    op: ['+Heroi(personagem: const string&, classe: ClasseHeroi, vida: int, escudo: int, danoPoder: int, custoPoder: int)',
         '+receberDano(dano: int): int', '+curar(quantidade: int): void', '+podeUsarPoder(dracmas: int): bool',
         '+marcarPoderUsado(): void', '+novoTurno(): void', '+estaVivo(): bool'] },
  // ---------- modelo: recursos e zonas ----------
  { pac: 'modelo', nome: 'Tesouro', def: 'Dracmas: estoque, renda e modificadores (DP09)',
    at: ['-estoque: int', '-renda: int', '-RENDA_MAXIMA: int = 6 {const}', '-RENDA_MINIMA: int = 1 {const}',
         '-ESTOQUE_MAXIMO: int = 10 {const}', '-modificadores: vector<ModificadorRenda>'],
    op: ['+Tesouro()', '+iniciarTurno(): void', '+pagar(valor: int): bool', '+receber(valor: int): void', '+retirar(valor: int): int',
         '+adicionarModificador(modificador: const ModificadorRenda&): void',
         '+removerModificadoresDe(origem: const Criatura*): void', '+rendaEfetiva(): int',
         '«livre» +textoDracmas(quantidade: int): string'] },
  { pac: 'modelo', nome: 'ModificadorRenda', def: 'Um efeito de renda ativo (por N turnos ou enquanto a criatura de origem estiver na mesa)',
    at: ['-valor: int', '-turnosRestantes: int', '-origem: const Criatura*'],
    op: ['+ModificadorRenda(valor: int, turnos: int)', '+ModificadorRenda(valor: int, origem: const Criatura*)',
         '+passarTurno(): bool', '+ehEnquantoNaMesa(): bool'] },
  { pac: 'modelo', nome: 'PilhaDeCartas', def: 'Sequência de cartas com limite opcional: deck, mão e descarte (DP04)',
    at: ['-cartas: vector<Carta*>', '-limite: int'],
    op: ['+PilhaDeCartas(limite: int = SEM_LIMITE)', '+adicionar(carta: Carta*): bool', '+retirarTopo(): Carta*',
         '+remover(indice: int): Carta*', '+substituir(indice: int, nova: Carta*): Carta*',
         '+embaralhar(gerador: GeradorAleatorio&): void', '+transferirTudoPara(destino: PilhaDeCartas&): void',
         '+quantidade(): int', '+cartaEm(indice: int): Carta*', '+contem(carta: const Carta*): bool',
         '+estaVazia(): bool', '+estaCheia(): bool', '-indiceValido(indice: int): bool'] },
  { pac: 'modelo', nome: 'Mesa', def: 'Criaturas em campo (até 7)',
    at: ['-criaturas: vector<Criatura*>', '-LIMITE: int = 7 {const}'],
    op: ['+adicionar(criatura: Criatura*): bool', '+remover(indice: int): Criatura*', '+novoTurno(): void',
         '+temProvocar(): bool', '+estaCheia(): bool', '+estaVazia(): bool', '+quantidade(): int',
         '+criaturaEm(indice: int): Criatura*', '+contem(criatura: const Criatura*): bool'] },
  // ---------- modelo: cartas e efeitos ----------
  { pac: 'modelo', nome: 'Carta', abstrata: true, def: 'Dados e comportamento comuns de toda carta',
    at: ['-id: string', '-nome: string', '-caminhoArte: string', '-frase: string', '-custo: int', '-classe: ClasseCarta',
         '-efeitos: vector<Efeito>'],
    op: ['+Carta(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)',
         '«virtual» +~Carta()',
         '+jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void {abstract}',
         '+podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool {abstract}',
         '+tipo(): TipoCarta {abstract}', '+descricaoTipo(): string {abstract}', '+clonar(): Carta* {abstract}',
         '«virtual» +texto(): string', '«virtual» +getAtributos(): Atributos',
         '+adicionarEfeito(efeito: const Efeito&): void', '+precisaDeAlvo(gatilho: Gatilho): bool',
         '+setFrase(novaFrase: const string&): void',
         '+operator==(outra: const Carta&): bool', '«livre» +operator<<(saida: ostream&, carta: const Carta&): ostream&'] },
  { pac: 'modelo', nome: 'Criatura', def: 'Carta que fica na mesa e combate (Monstro ou Lacaio por categoria, DP02)',
    at: ['-categoria: CategoriaCriatura', '-base: Atributos', '-ataque: int', '-vida: int', '-vidaMaxima: int',
         '-provocar: bool', '-investida: bool', '-protecao: bool', '-protecaoAtiva: bool', '-jaAtacou: bool',
         '-entrouNesteTurno: bool'],
    op: ['+Criatura(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&, categoria: CategoriaCriatura, base: const Atributos&, provocar: bool, investida: bool, protecao: bool)',
         '«override» +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void',
         '«override» +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool',
         '«override» +tipo(): TipoCarta', '«override» +descricaoTipo(): string', '«override» +clonar(): Carta*',
         '«override» +texto(): string', '«override» +getAtributos(): Atributos',
         '+atacar(defensor: Criatura&, danoSofrido: int&): int', '+atacar(heroi: Heroi&): int',
         '+receberDano(dano: int): int', '+curar(quantidade: int): void', '+aplicarBuff(bonus: const Atributos&): void',
         '+podeAtacar(): bool', '+estaViva(): bool', '+estaProtegida(): bool', '+novoTurno(): void', '+reiniciar(): void'] },
  { pac: 'modelo', nome: 'Feitico', def: 'Carta de efeito imediato; vai para o descarte depois de jogada',
    at: [],
    op: ['+Feitico(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)',
         '«override» +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void',
         '«override» +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool',
         '«override» +tipo(): TipoCarta', '«override» +descricaoTipo(): string', '«override» +clonar(): Carta*',
         '+precisaDeAlvo(): bool'] },
  { pac: 'modelo', nome: 'Efeito', def: 'Um efeito de carta como valor (DP08)',
    at: ['-tipo: TipoEfeito', '-valor: int', '-bonus: Atributos', '-gatilho: Gatilho', '-alvo: TipoAlvo', '-duracao: int'],
    op: ['+Efeito(tipo: TipoEfeito, valor: int, gatilho: Gatilho, alvo: TipoAlvo, duracao: int = 0)',
         '+Efeito(bonus: const Atributos&, gatilho: Gatilho, alvo: TipoAlvo)',
         '+aplicar(partida: Partida&, dono: Jogador&, alvoEscolhido: const Alvo&, origem: const Criatura* = nullptr): void',
         '+precisaDeAlvo(): bool', '+alvoEhValido(partida: const Partida&, dono: const Jogador&, alvoEscolhido: const Alvo&): bool',
         '+existeAlvoValido(partida: const Partida&, dono: const Jogador&): bool', '+texto(): string',
         '«livre» +operator<<(saida: ostream&, efeito: const Efeito&): ostream&'] },
  { pac: 'modelo', nome: 'Atributos', def: 'Par ataque/vida; operator+ aplica buff',
    at: ['-ataque: int', '-vida: int'],
    op: ['+Atributos(ataque: int = 0, vida: int = 0)', '+operator+(outro: const Atributos&): Atributos',
         '+operator==(outro: const Atributos&): bool'] },
  { pac: 'modelo', nome: 'Alvo', def: 'Referência leve ao alvo escolhido: criatura ou herói (DP07)',
    at: ['-criatura: Criatura*', '-heroi: Heroi*'],
    op: ['+Alvo()', '+Alvo(criatura: Criatura&)', '+Alvo(heroi: Heroi&)', '+receberDano(dano: int): int',
         '+curar(quantidade: int): void', '+ehCriatura(): bool', '+ehHeroi(): bool', '+ehValido(): bool',
         '+descricao(): string', '+getCriatura(): Criatura*', '+getHeroi(): Heroi*'] },
  { pac: 'modelo', nome: 'LogPartida', def: 'Eventos exibidos no canto esquerdo da tela da partida',
    at: ['-linhas: vector<string>'],
    op: ['+registrar(linha: const string&): void', '+ultimas(n: int): vector<string>', '+quantidade(): int'] },
  { pac: 'modelo', nome: 'GeradorAleatorio', def: 'Único ponto de aleatoriedade; encapsula o QRandomGenerator (DP06)',
    at: ['-semente: int', '-motor: QRandomGenerator'],
    op: ['+GeradorAleatorio()', '+GeradorAleatorio(semente: int)', '+inteiro(minimo: int, maximo: int): int', '+getSemente(): int'] },
  // ---------- persistencia ----------
  { pac: 'persistencia', nome: 'Catalogo', def: 'Lê cartas e heróis dos arquivos e monta decks (5 neutras + 5 da classe, via clonar())',
    at: ['-modelos: vector<Carta*>', '-herois: vector<Heroi>', '-CARTAS_NEUTRAS_POR_DECK: int = 5 {const}',
         '-CARTAS_DA_CLASSE_POR_DECK: int = 5 {const}'],
    op: ['+Catalogo()', '+~Catalogo()', '+carregar(arquivoCartas: const string&, arquivoHerois: const string&): bool',
         '+adicionarModelo(modelo: Carta*): void', '+adicionarHeroi(heroi: const Heroi&): void',
         '+montarDeck(jogador: Jogador&, classe: ClasseHeroi): void', '+heroiPorNome(personagem: const string&): Heroi',
         '+heroiAleatorio(gerador: GeradorAleatorio&): Heroi', '+quantidadeModelos(): int', '+modeloEm(indice: int): const Carta*',
         '+quantidadeHerois(): int', '+heroiEm(indice: int): const Heroi&',
         '-Catalogo(outro: const Catalogo&)', '-operator=(outro: const Catalogo&): Catalogo&',
         '-carregarCartas(arquivo: const string&): bool', '-carregarHerois(arquivo: const string&): bool',
         '-lerCarta(campos: const vector<string>&, motivo: string&): Carta*'] },
  { pac: 'persistencia', nome: 'Historico', def: 'Histórico de partidas e estatísticas por classe e por herói',
    at: ['-registros: vector<RegistroPartida>'],
    op: ['+registrar(registro: const RegistroPartida&): void', '+salvar(caminho: const string&): bool',
         '+carregar(caminho: const string&): bool', '+vitorias(classe: ClasseHeroi): int',
         '+derrotas(classe: ClasseHeroi): int', '+vitorias(personagem: const string&): int',
         '+derrotas(personagem: const string&): int', '+quantidade(): int', '+registroEm(indice: int): const RegistroPartida&'] },
  { pac: 'persistencia', nome: 'RegistroPartida', def: 'Uma partida terminada (uma linha de historico.txt)',
    at: ['-data: string', '-heroiJogador: string', '-classeJogador: ClasseHeroi', '-heroiIA: string',
         '-resultado: ResultadoPartida', '-turnos: int', '-valido: bool'],
    op: ['+RegistroPartida(data: const string&, heroiJogador: const string&, classeJogador: ClasseHeroi, heroiIA: const string&, resultado: ResultadoPartida, turnos: int)',
         '+RegistroPartida(linha: const string&)', '+ehValido(): bool',
         '«livre» +operator<<(saida: ostream&, registro: const RegistroPartida&): ostream&'] },
  { pac: 'persistencia', nome: 'Opcoes', def: 'Preferências do jogador (opcoes.txt)',
    at: ['-pausaIA: int', '-PAUSA_IA_PADRAO: int = 1000 {const}', '-PAUSA_IA_MINIMA: int = 200 {const}',
         '-PAUSA_IA_MAXIMA: int = 5000 {const}', '-relogioLigado: bool', '-RELOGIO_LIGADO_PADRAO: bool = true {const}'],
    op: ['+Opcoes()', '+carregar(caminho: const string&): bool', '+salvar(caminho: const string&): bool',
         '+getPausaIA(): int', '+setPausaIA(milissegundos: int): void', '+getPausaIAMinima(): int', '+getPausaIAMaxima(): int',
         '+getRelogioLigado(): bool', '+setRelogioLigado(ligado: bool): void'] },
  // ---------- interface (Qt) ----------
  { pac: 'interface', nome: 'JanelaPrincipal', def: 'QStackedWidget com as telas; dona do Catalogo, Historico, Opcoes e da Partida atual',
    at: ['-telas: QStackedWidget*', '-catalogo: Catalogo', '-historico: Historico', '-opcoes: Opcoes', '-partida: Partida*',
         '-semente: int'],
    op: ['+JanelaPrincipal(semente: int = SEM_SEMENTE, parent: QWidget* = nullptr)', '+~JanelaPrincipal()',
         '+dadosCarregados(): bool', '«slot» -comecarPartida(personagem: const QString&): void',
         '«slot» -comecarTurnos(): void', '«slot» -terminarPartida(): void', '«slot» -voltarAoMenu(): void',
         '-liberarPartida(): void'] },
  { pac: 'interface', nome: 'TelaMenu', def: 'Botões Jogar, Regras, Histórico e Sair', at: [],
    op: ['«signal» +jogarPedido(): void', '«signal» +regrasPedido(): void', '«signal» +historicoPedido(): void',
         '«signal» +sairPedido(): void'] },
  { pac: 'interface', nome: 'TelaRegras', def: 'Como jogar: texto fixo do documento de projeto; os números das classes vêm do Catalogo',
    at: ['-catalogo: const Catalogo&'],
    op: ['+TelaRegras(catalogo: const Catalogo&, parent: QWidget* = nullptr)', '«signal» +voltarPedido(): void'] },
  { pac: 'interface', nome: 'TelaSelecaoHeroi', def: 'Lista os 9 personagens com vida, escudo e poder', at: [],
    op: ['+TelaSelecaoHeroi(catalogo: const Catalogo&, parent: QWidget* = nullptr)',
         '«signal» +heroiEscolhido(personagem: const QString&): void', '«signal» +voltarPedido(): void'] },
  { pac: 'interface', nome: 'TelaMulligan', def: 'Mostra a mão inicial e permite trocar cartas',
    at: ['-partida: Partida*'],
    op: ['+mostrar(novaPartida: Partida*): void', '+desligar(): void', '«signal» +mulliganConcluido(): void'] },
  { pac: 'interface', nome: 'TelaPartida', def: 'Desenha heróis, mesa e mão; QTimer de 60 s do turno (desligável nas Opções); QTimer da pausa da IA; log',
    at: ['-partida: Partida*', '-opcoes: Opcoes&', '-timerTurno: QTimer*', '-timerIA: QTimer*', '-modo: ModoSelecao'],
    op: ['+TelaPartida(opcoes: Opcoes&, parent: QWidget* = nullptr)', '+comecar(novaPartida: Partida*): void', '+desligar(): void',
         '«signal» +partidaTerminada(): void', '«signal» +opcoesAlteradas(): void',
         '«slot» -cartaClicada(): void', '«slot» -relogioAlterado(ligado: bool): void', '«slot» -segundoPassou(): void',
         '«slot» -executarAcaoIA(): void'] },
  { pac: 'interface', nome: 'TelaResultado', def: 'Vitória/Derrota e resumo da partida',
    at: ['-partida: Partida*'],
    op: ['+mostrar(novaPartida: Partida*): void', '+desligar(): void', '«signal» +voltarAoMenuPedido(): void'] },
  { pac: 'interface', nome: 'TelaHistorico', def: 'Partidas anteriores e estatísticas por herói e por classe', at: [],
    op: ['+TelaHistorico(historico: const Historico&, catalogo: const Catalogo&, parent: QWidget* = nullptr)',
         '+atualizar(): void', '«signal» +voltarPedido(): void'] },
  { pac: 'interface', nome: 'WidgetCarta', def: 'Arte (ou placeholder), custo, ataque/vida e texto; sem carta, o verso; emite um sinal ao ser clicada',
    at: ['-carta: const Carta*', '-destaque: DestaqueCarta', '-estado: QString'],
    op: ['+WidgetCarta(carta: const Carta* = nullptr, parent: QWidget* = nullptr)', '+setCarta(novaCarta: const Carta*): void',
         '+setDestaque(novoDestaque: DestaqueCarta): void', '+setEstado(novoEstado: const QString&): void',
         '«signal» +clicada(): void'] }
];

// ------------------- DADOS: RELACIONAMENTOS (secoes 5 e 6) --- //
// [tipo, a, b, multiplicidade em b, nome, grupo]  (a = todo/cliente/filha; b = parte/fornecedor/mae)
// tipo: comp | agreg | assoc | heranca | uso ; grupo: M (modelo) | I (interface)

var DADOS_RELACOES = [
  ['comp', 'Partida', 'Jogador', '2', 'humano, ia', 'M'],
  ['comp', 'Partida', 'LogPartida', '1', '', 'M'],
  ['comp', 'Partida', 'GeradorAleatorio', '1', '', 'M'],
  ['assoc', 'Partida', 'Catalogo', '1', 'usa', 'M'],
  ['heranca', 'JogadorHumano', 'Jogador', '', '', 'M'],
  ['heranca', 'JogadorIA', 'Jogador', '', '', 'M'],
  ['comp', 'Jogador', 'Heroi', '1', '', 'M'],
  ['comp', 'Jogador', 'Tesouro', '1', '', 'M'],
  ['comp', 'Jogador', 'PilhaDeCartas', '3', 'deck, mao, descarte', 'M'],
  ['comp', 'Jogador', 'Mesa', '1', '', 'M'],
  ['comp', 'Jogador', 'Carta', '0..*', 'dono (new/delete)', 'M'],
  ['agreg', 'PilhaDeCartas', 'Carta', '0..*', '', 'M'],
  ['agreg', 'Mesa', 'Criatura', '0..7', '', 'M'],
  ['heranca', 'Criatura', 'Carta', '', '', 'M'],
  ['heranca', 'Feitico', 'Carta', '', '', 'M'],
  ['comp', 'Carta', 'Efeito', '0..*', '', 'M'],
  ['comp', 'Criatura', 'Atributos', '1', '', 'M'],
  ['comp', 'Tesouro', 'ModificadorRenda', '0..*', '', 'M'],
  ['assoc', 'ModificadorRenda', 'Criatura', '0..1', 'origem', 'M'],
  ['comp', 'Catalogo', 'Carta', '20', '', 'M'],
  ['comp', 'Historico', 'RegistroPartida', '0..*', '', 'M'],
  ['uso', 'Efeito', 'Alvo', '', '', 'M'],
  ['uso', 'Carta', 'Alvo', '', '', 'M'],
  ['uso', 'Heroi', 'Alvo', '', '', 'M'],
  // interface
  ['heranca', 'JanelaPrincipal', 'QMainWindow', '', '', 'I'],
  ['heranca', 'TelaMenu', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaSelecaoHeroi', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaMulligan', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaPartida', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaResultado', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaHistorico', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaRegras', 'QWidget', '', '', 'I'],
  ['heranca', 'WidgetCarta', 'QFrame', '', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Catalogo', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Historico', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Opcoes', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Partida', '0..1', 'partida atual', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaMenu', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaSelecaoHeroi', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaMulligan', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaPartida', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaResultado', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaHistorico', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaRegras', '1', '', 'I'],
  ['comp', 'TelaPartida', 'WidgetCarta', '0..*', '', 'I'],
  ['comp', 'TelaMulligan', 'WidgetCarta', '0..*', '', 'I'],
  ['assoc', 'TelaPartida', 'Partida', '0..1', '', 'I'],
  ['assoc', 'TelaMulligan', 'Partida', '0..1', '', 'I'],
  ['assoc', 'TelaResultado', 'Partida', '0..1', '', 'I'],
  ['assoc', 'WidgetCarta', 'Carta', '0..1', 'exibe', 'I'],
  ['assoc', 'TelaPartida', 'Opcoes', '1', 'pausa da IA e relógio', 'I'],
  ['uso', 'TelaPartida', 'Jogador', '', 'executarProximaAcao() (polimorfismo)', 'I']
];

// ------------------- DADOS: DEPENDENCIAS ENTRE PACOTES (secao 1) --- //

var DEP_PACOTES = [
  ['interface', 'modelo', ''], ['interface', 'persistencia', ''], ['interface', 'Qt', 'Qt Widgets'],
  ['persistencia', 'modelo', 'Carta, Heroi'], ['modelo', 'Qt', 's\u00f3 GeradorAleatorio'],
  ['modelo', 'std', ''], ['persistencia', 'std', 'fstream, sstream']
];

// ------------------- CRIACAO DO MODELO --- //

/* Separa "const Tipo&" em tipo base, modificador C++ e classe do modelo (se houver) */
function tipo(texto) {
  var t = ('' + texto).trim();
  var constante = false;
  if (t.indexOf('const ') == 0) { constante = true; t = t.substring(6).trim(); }
  var mod = '';
  while (t.length > 0 && (t.charAt(t.length - 1) == '*' || t.charAt(t.length - 1) == '&')) {
    mod = t.charAt(t.length - 1) + mod;
    t = t.substring(0, t.length - 1).trim();
  }
  if (constante) mod = ' const' + mod;
  return { base: t, mod: mod, cls: (C.hasOwnProperty(t) ? C[t] : null) };
}

function criaAtributo(c, texto) {
  var t0 = texto;
  var somenteLeitura = texto.indexOf('{const}') >= 0;
  texto = texto.replace('{const}', '').trim();
  var vis = VIS[texto.charAt(0)];
  var resto = texto.substring(1).trim();
  var inicial = null;
  var iq = resto.indexOf(' = ');
  if (iq >= 0) { inicial = resto.substring(iq + 3).trim(); resto = resto.substring(0, iq); }
  var ic = resto.indexOf(':');
  var nome = resto.substring(0, ic).trim();
  var t = tipo(resto.substring(ic + 1));
  var a = tenta('atributo ' + c.getName() + '.' + t0, function () {
    return t.cls ? ed.createAttribute(c, nome, t.cls) : ed.createAttribute(c, nome, t.base);
  });
  if (a == null) return;
  if (t.mod) tenta('modificador ' + nome, function () { a.setTypeModifier(t.mod); });
  a.setVisibility(vis);
  if (inicial != null) tenta('valor inicial ' + nome, function () { a.setInitialValue(inicial); });
  if (somenteLeitura) tenta('const ' + nome, function () { a.setChangeable(false); });
}

function criaOperacao(c, texto) {
  var t0 = texto;
  var estereotipos = [];
  while (texto.charAt(0) == '\u00ab') {
    var f = texto.indexOf('\u00bb');
    estereotipos.push(texto.substring(1, f));
    texto = texto.substring(f + 1).trim();
  }
  var abstrata = texto.indexOf('{abstract}') >= 0;
  texto = texto.replace('{abstract}', '').trim();
  var vis = VIS[texto.charAt(0)];
  texto = texto.substring(1).trim();
  var ab = texto.indexOf('(');
  var fe = texto.lastIndexOf(')');
  var nome = texto.substring(0, ab).trim();
  var params = texto.substring(ab + 1, fe).trim();
  var resto = texto.substring(fe + 1).trim();
  var ret = (resto.indexOf(':') == 0) ? tipo(resto.substring(1)) : null;
  var op = tenta('operacao ' + c.getName() + '.' + t0, function () {
    if (ret == null) return ed.createOperation(c, nome, '');
    return ret.cls ? ed.createOperation(c, nome, ret.cls) : ed.createOperation(c, nome, ret.base);
  });
  if (op == null) return;
  if (ret != null && ret.mod) tenta('retorno ' + nome, function () { op.setTypeModifier(ret.mod); });
  op.setVisibility(vis);
  if (abstrata) op.setAbstract(true);
  for (var i = 0; i < estereotipos.length; i++) op.addStereotype(estereotipos[i]);
  if (params.length == 0) return;
  var lista = params.split(',');
  for (var k = 0; k < lista.length; k++) {
    var p = lista[k].trim();
    var padrao = null;
    var iq = p.indexOf(' = ');
    if (iq >= 0) { padrao = p.substring(iq + 3).trim(); p = p.substring(0, iq); }
    var ic = p.indexOf(':');
    var pn = p.substring(0, ic).trim();
    var pt = tipo(p.substring(ic + 1));
    var pr = tenta('parametro ' + nome + '.' + pn, function () {
      return pt.cls ? ed.createParameter(op, pn, pt.cls) : ed.createParameter(op, pn, pt.base);
    });
    if (pr == null) continue;
    // A API do Astah nao expoe valor padrao de parametro: o " = valor" vai anexado ao
    // modificador de tipo apenas para exibir a notacao UML "nome : tipo = valor".
    var modP = pt.mod + (padrao != null ? ' = ' + padrao : '');
    if (modP) tenta('modificador ' + pn, function () { pr.setTypeModifier(modP); });
  }
}

function criaRelacao(d) {
  var tipoRel = d[0], a = C[d[1]], b = C[d[2]], mult = d[3], nome = d[4];
  var modelo = tenta('relacao ' + d[1] + '-' + d[2], function () {
    if (tipoRel == 'heranca') return ed.createGeneralization(a, b, '');
    if (tipoRel == 'uso') return ed.createUsage(a, b, nome);
    var as = ed.createAssociation(a, b, nome, '', '');
    var e = as.getMemberEnds();
    if (tipoRel == 'comp') e[0].setComposite();
    if (tipoRel == 'agreg') e[0].setAggregation();
    if (mult) e[1].setMultiplicityString(mult);
    e[1].setNavigability('Navigable');
    return as;
  });
  if (modelo != null) RELACOES.push({ modelo: modelo, a: d[1], b: d[2], grupo: d[5] });
}

// ------------------- DIAGRAMAS --- //

/* Largura de uma caixa ja criada no diagrama */
function largura(ps, n) { return ps[n].getWidth(); }

/* Segmentos de uma linha: { nomes, ancora } ou { segs: [ ... ] } */
function segmentos(linha) { return linha.segs ? linha.segs : [linha]; }

/* Posiciona as caixas linha a linha pelo tamanho real de cada uma.
   ancora [a, b, fa, fb, desloc]: o ponto a.esq + fa*a.larg + desloc fica alinhado a b.esq + fb*b.larg */
function organiza(ps, linhas, ordemX, gx, gy, x0, y0) {
  var X = {};
  for (var k = 0; k < ordemX.length; k++) {
    var segs = segmentos(linhas[ordemX[k]]);
    for (var s = 0; s < segs.length; s++) {
      var L = segs[s];
      var pos = {};
      var x = 0;
      for (var i = 0; i < L.nomes.length; i++) { pos[L.nomes[i]] = x; x += largura(ps, L.nomes[i]) + gx; }
      var desloc = 0;
      if (L.ancora) {
        var an = L.ancora;
        var fa = an.length > 2 ? an[2] : 0.5, fb = an.length > 3 ? an[3] : 0.5, off = an.length > 4 ? an[4] : 0;
        desloc = (X[an[1]] + fb * largura(ps, an[1])) - (pos[an[0]] + fa * largura(ps, an[0]) + off);
      }
      for (var n in pos) X[n] = pos[n] + desloc;
    }
  }
  var minX = 1e9;
  for (var n2 in X) if (X[n2] < minX) minX = X[n2];
  var y = y0;
  for (var r = 0; r < linhas.length; r++) {
    var h = 0;
    var segs2 = segmentos(linhas[r]);
    for (var s2 = 0; s2 < segs2.length; s2++) {
      for (var j = 0; j < segs2[s2].nomes.length; j++) {
        var nm = segs2[s2].nomes[j];
        ps[nm].setLocation(ponto(X[nm] - minX + x0, y));
        if (ps[nm].getHeight() > h) h = ps[nm].getHeight();
      }
    }
    y += h + gy;
  }
  return y;
}

function elemento(nome) { return C.hasOwnProperty(nome) ? C[nome] : PAC[nome]; }

/* cfg: { linhas, ordemX, grupos, gx, gy, nota, compactas } \u2014 compactas mostra so o nome */
function criaDiagrama(titulo, cfg) {
  var d = de.createClassDiagram(projeto, titulo);
  var ps = {};
  var compactas = cfg.compactas || [];
  // Cria tudo empilhado no canto (para o quadro do diagrama nao crescer) e depois organiza
  for (var r = 0; r < cfg.linhas.length; r++) {
    var segs = segmentos(cfg.linhas[r]);
    for (var s = 0; s < segs.length; s++) {
      for (var i = 0; i < segs[s].nomes.length; i++) {
        var n = segs[s].nomes[i];
        ps[n] = de.createNodePresentation(elemento(n), ponto(40, 40));
        if (compactas == 'todas' || compactas.indexOf(n) >= 0) {
          tenta('compacta ' + n, function () {
            ps[n].setProperty('attribute_compartment_visibility', 'false');
            ps[n].setProperty('operation_compartment_visibility', 'false');
          });
        }
      }
    }
  }
  var yFim = organiza(ps, cfg.linhas, cfg.ordemX, cfg.gx, cfg.gy, 40, 40);
  for (var k = 0; k < RELACOES.length; k++) {
    var rel = RELACOES[k];
    if (cfg.grupos.indexOf(rel.grupo) < 0 || !ps[rel.a] || !ps[rel.b]) continue;
    tenta('linha ' + rel.a + '-' + rel.b, function () { de.createLinkPresentation(rel.modelo, ps[rel.a], ps[rel.b]); });
  }
  if (cfg.nota) tenta('nota ' + titulo, function () { de.createNote(cfg.nota, ponto(40, yFim - cfg.gy + 60)); });
  return d;
}

var LEGENDA_CPP =
  'Conven\u00e7\u00f5es C++ dos diagramas detalhados\n' +
  '\u2022 It\u00e1lico: classe abstrata / fun\u00e7\u00e3o virtual pura (= 0)\n' +
  '\u2022 \u00abvirtual\u00bb: virtual com corpo \u00b7 \u00aboverride\u00bb: sobrescreve a base\n' +
  '\u2022 \u00ablivre\u00bb: fun\u00e7\u00e3o n\u00e3o membro declarada no cabe\u00e7alho da classe\n' +
  '\u2022 Membro const com valor inicial = constante da classe; getters simples omitidos\n' +
  '\u2022 Composi\u00e7\u00e3o (losango cheio): o todo cria e destr\u00f3i a parte (valor ou new/delete)\n' +
  '\u2022 Agrega\u00e7\u00e3o (losango vazio): s\u00f3 guarda ponteiro, n\u00e3o \u00e9 dona (DP01)\n' +
  '\u2022 Tracejada com seta aberta (uso): recebe como par\u00e2metro e n\u00e3o guarda';

// ------------------- EXECUCAO --- //

TM.beginTransaction();
try {
  for (var i = 0; i < PACOTES.length; i++) PAC[PACOTES[i]] = ed.createPackage(projeto, PACOTES[i]);
  for (var i2 = 0; i2 < EXTERNAS.length; i2++) C[EXTERNAS[i2][1]] = ed.createClass(PAC[EXTERNAS[i2][0]], EXTERNAS[i2][1]);
  for (var e1 = 0; e1 < ENUMS.length; e1++) {
    var en = ed.createEnumeration(PAC.modelo, ENUMS[e1][0]);
    en.setDefinition(ENUMS[e1][1]);
    for (var l = 0; l < ENUMS[e1][2].length; l++) ed.createEnumerationLiteral(en, ENUMS[e1][2][l]);
    C[ENUMS[e1][0]] = en;
  }
  for (var c1 = 0; c1 < CLASSES.length; c1++) {
    var dc = CLASSES[c1];
    var cl = ed.createClass(PAC[dc.pac], dc.nome);
    cl.setDefinition(dc.def);
    if (dc.abstrata) cl.setAbstract(true);
    C[dc.nome] = cl;
  }
  for (var c2 = 0; c2 < CLASSES.length; c2++) {
    var dc2 = CLASSES[c2];
    for (var a1 = 0; a1 < dc2.at.length; a1++) criaAtributo(C[dc2.nome], dc2.at[a1]);
    for (var o1 = 0; o1 < dc2.op.length; o1++) criaOperacao(C[dc2.nome], dc2.op[o1]);
  }
  for (var r1 = 0; r1 < DADOS_RELACOES.length; r1++) criaRelacao(DADOS_RELACOES[r1]);
  for (var p1 = 0; p1 < DEP_PACOTES.length; p1++) {
    var dp = DEP_PACOTES[p1];
    var dep = tenta('dependencia ' + dp[0] + '-' + dp[1], function () { return ed.createDependency(PAC[dp[1]], PAC[dp[0]], dp[2]); });
    if (dep != null) RELACOES.push({ modelo: dep, a: dp[0], b: dp[1], grupo: 'P' });
  }

  criaDiagrama('1. Vis\u00e3o geral das camadas', {
    linhas: [ { nomes: ['interface'], ancora: ['interface', 'modelo'] },
              { nomes: ['persistencia', 'modelo', 'Qt'] },
              { nomes: ['std'], ancora: ['std', 'persistencia', 0.5, 1.0, -70] } ],
    ordemX: [1, 0, 2], grupos: ['P'], gx: 140, gy: 140,
    nota: 'A interface depende do modelo e da persist\u00eancia; o modelo n\u00e3o conhece a interface.\n' +
          '\u00danica depend\u00eancia do modelo com o Qt: GeradorAleatorio (QRandomGenerator, DP06).' });

  criaDiagrama('2. Vis\u00e3o geral do modelo', {
    linhas: [ { nomes: ['LogPartida', 'GeradorAleatorio'], ancora: ['LogPartida', 'Partida', 1.0, 0.5, 60] },
              { segs: [ { nomes: ['Catalogo', 'Partida'], ancora: ['Partida', 'Jogador'] },
                        { nomes: ['Opcoes', 'Historico', 'RegistroPartida'], ancora: ['RegistroPartida', 'Catalogo', 1.0, 0.0, 160] } ] },
              { nomes: ['Heroi', 'Jogador', 'Tesouro'] },
              { segs: [ { nomes: ['Alvo', 'PilhaDeCartas', 'JogadorHumano'], ancora: ['JogadorHumano', 'Jogador', 1.0, 0.5, 150] },
                        { nomes: ['JogadorIA', 'Mesa', 'ModificadorRenda'], ancora: ['JogadorIA', 'Jogador', 0.0, 0.5, -150] } ] },
              { nomes: ['Efeito', 'Carta'], ancora: ['Carta', 'Jogador'] },
              { nomes: ['Feitico', 'Criatura', 'Atributos'], ancora: ['Feitico', 'Carta', 1.0, 0.5, 60] } ],
    ordemX: [2, 1, 0, 3, 4, 5], grupos: ['M'], gx: 120, gy: 130, compactas: 'todas',
    nota: 'Vis\u00e3o geral: s\u00f3 os nomes das classes. Atributos e m\u00e9todos est\u00e3o nos diagramas\n' +
          '3 (Partida e jogadores), 4 (Cartas e efeitos) e 5 (Persist\u00eancia).\n' +
          'Losango cheio: composi\u00e7\u00e3o (dono) \u00b7 losango vazio: agrega\u00e7\u00e3o (s\u00f3 ponteiro, DP01)\n' +
          'Seta vazada: heran\u00e7a \u00b7 tracejada com seta aberta: uso (recebe como par\u00e2metro e n\u00e3o guarda)' });

  criaDiagrama('3. Partida e jogadores', {
    linhas: [ { nomes: ['LogPartida', 'Partida', 'GeradorAleatorio'], ancora: ['Partida', 'Jogador'] },
              { nomes: ['Heroi', 'Jogador', 'Tesouro', 'ModificadorRenda'] },
              { nomes: ['PilhaDeCartas', 'JogadorHumano', 'JogadorIA', 'Mesa'], ancora: ['JogadorHumano', 'Jogador', 1.0, 0.5, 45] } ],
    ordemX: [1, 0, 2], grupos: ['M'], gx: 90, gy: 200, nota: LEGENDA_CPP });

  criaDiagrama('4. Cartas e efeitos', {
    linhas: [ { nomes: ['Alvo', 'Heroi'], ancora: ['Alvo', 'Carta', 0.5, 0.0, 45] },
              { nomes: ['Efeito', 'Carta'] },
              { nomes: ['Criatura', 'Feitico'], ancora: ['Criatura', 'Carta', 1.0, 0.5, 45] },
              { nomes: ['Atributos'], ancora: ['Atributos', 'Criatura'] } ],
    ordemX: [1, 0, 2, 3], grupos: ['M'], gx: 90, gy: 160, compactas: ['Heroi'], nota: LEGENDA_CPP });

  criaDiagrama('5. Persist\u00eancia', {
    linhas: [ { nomes: ['Catalogo', 'Opcoes', 'Historico', 'RegistroPartida'] },
              { nomes: ['Carta', 'Partida'], ancora: ['Carta', 'Catalogo', 0.5, 0.3] } ],
    ordemX: [0, 1], grupos: ['M'], gx: 90, gy: 160, compactas: ['Carta', 'Partida'],
    nota: 'Arquivos de texto com campos separados por ; (ifstream/ofstream + stringstream).\n' +
          'Catalogo: dados/cartas.txt e dados/herois.txt \u00b7 Historico: historico.txt \u00b7 Opcoes: opcoes.txt' });

  criaDiagrama('6. Enumera\u00e7\u00f5es (enum class)', {
    linhas: [ { nomes: ['ClasseHeroi', 'ClasseCarta', 'TipoCarta', 'CategoriaCriatura'] },
              { nomes: ['TipoEfeito', 'Gatilho', 'TipoAlvo', 'ResultadoPartida'] } ],
    ordemX: [0, 1], grupos: [], gx: 90, gy: 120,
    nota: 'Todas declaradas em src/modelo/Enumeracoes.h como enum class.' });

  criaDiagrama('7. Interface (Qt Widgets)', {
    linhas: [ { nomes: ['Historico', 'QMainWindow', 'Opcoes'], ancora: ['QMainWindow', 'JanelaPrincipal'] },
              { nomes: ['Catalogo', 'JanelaPrincipal', 'Partida'], ancora: ['JanelaPrincipal', 'TelaHistorico', 0.5, 1.0, -45] },
              { nomes: ['TelaMenu', 'TelaRegras', 'TelaSelecaoHeroi', 'TelaHistorico', 'TelaResultado', 'TelaMulligan', 'TelaPartida'] },
              { segs: [ { nomes: ['QWidget'], ancora: ['QWidget', 'TelaHistorico', 0.5, 1.0, -45] },
                        { nomes: ['WidgetCarta', 'Jogador'], ancora: ['WidgetCarta', 'TelaPartida'] } ] },
              { nomes: ['QFrame', 'Carta'], ancora: ['QFrame', 'WidgetCarta', 1.0, 0.5, 45] } ],
    ordemX: [2, 1, 0, 3, 4], grupos: ['I'], gx: 90, gy: 160,
    compactas: ['Catalogo', 'Opcoes', 'Historico', 'Partida', 'Jogador', 'Carta', 'QWidget', 'QMainWindow', 'QFrame'],
    nota: 'Widgets seguem a posse por parent do Qt (QObject), separada do new/delete do modelo.\n' +
          'As telas guardam s\u00f3 ponteiros para a Partida e chamam seus m\u00e9todos p\u00fablicos (DP11).' });

  TM.endTransaction();
  print('OK: ' + CLASSES.length + ' classes, ' + ENUMS.length + ' enums, ' + RELACOES.length + ' relacoes.');
} catch (ex) {
  TM.abortTransaction();
  print('ERRO (transacao desfeita): ' + ex);
}
print('Avisos: ' + avisos.length);
for (var w = 0; w < avisos.length; w++) print('  ' + avisos[w]);
