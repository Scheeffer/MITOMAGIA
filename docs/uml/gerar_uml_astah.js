// ------------------- MITOMAGIA - GERADOR DO MODELO UML NO ASTAH (v1.2) --- //
// Uso: Astah UML > Tools > Script Editor (ECMAScript), com um projeto NOVO e vazio aberto:
//   load('<pasta do repositorio>/docs/uml/gerar_uml_astah.js');
// Fonte da verdade: docs/MODELAGEM_UML.md. Se a modelagem mudar, atualize os dados
// abaixo e rode de novo em um projeto vazio (o script nao apaga nada).
// Os diagramas mostram os membros sem os getters simples; a lista completa esta nas fichas (secao 4).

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
  ['Qt', 'QMainWindow'], ['Qt', 'QWidget'], ['Qt', 'QFrame'], ['Qt', 'QLabel'], ['Qt', 'QDialog'],
  ['Qt', 'QStackedWidget'], ['Qt', 'QTimer'], ['Qt', 'QRandomGenerator']
];

// ------------------- DADOS: ENUMERACOES (secao 5) --- //
// [nome, definicao, valores, pacote]

var ENUMS = [
  ['ClasseHeroi', 'Classe do her\u00f3i (DP03)', ['Deus', 'Semideus', 'Tita'], 'modelo'],
  ['ClasseCarta', 'A que classe a carta pertence', ['Neutra', 'Deus', 'Semideus', 'Tita'], 'modelo'],
  ['TipoCarta', 'Criatura ou feiti\u00e7o', ['Criatura', 'Feitico'], 'modelo'],
  ['CategoriaCriatura', 'S\u00f3 visual e equil\u00edbrio (DP02)', ['Monstro', 'Lacaio'], 'modelo'],
  ['TipoEfeito', 'O que o efeito faz (DP08)', ['Dano', 'Cura', 'ComprarCarta', 'GanharDracmas', 'Buff', 'AumentarRenda', 'RoubarDracmas', 'ReduzirRenda'], 'modelo'],
  ['Gatilho', 'Quando o efeito dispara', ['AoJogar', 'AoEntrarEmCampo', 'AoMorrer', 'EnquantoNaMesa'], 'modelo'],
  ['TipoAlvo', 'Quem pode receber o efeito', ['Escolhido', 'CriaturaEscolhida', 'CriaturaAliada', 'ProprioHeroi', 'HeroiInimigo', 'Nenhum'], 'modelo'],
  ['ResultadoPartida', 'Como a partida terminou, visto pelo jogador', ['EmAndamento', 'Vitoria', 'Derrota'], 'modelo'],
  ['TipoEventoBatalha', 'O tipo do bal\u00e3o de um EventoBatalha', ['DanoVida', 'DanoEscudo', 'Cura', 'Bonus', 'ProtecaoPerdida'], 'modelo'],
  ['PapelDaFonte', 'Fam\u00edlia e peso da fonte (Estilo.h)', ['Titulo', 'Subtitulo', 'Destaque', 'Texto', 'TextoNegrito'], 'interface'],
  ['ModoSelecao', 'O que o pr\u00f3ximo clique escolhe (TelaPartida.h)', ['Nenhum', 'Carta', 'Ataque', 'Poder'], 'interface'],
  ['DestaqueCarta', 'Destaque da moldura da carta (WidgetCarta.h)', ['Nenhum', 'Disponivel', 'Selecionada', 'AlvoValido'], 'interface']
];

// ------------------- DADOS: CLASSES (secao 4) --- //
// Atributo: "vis nome: tipo [= valor] [{const}]"
// Operacao: "[<<estereotipo>> ...] vis nome(param: tipo [= padrao], ...)[: retorno] [{abstract}]"
// {abstract} = virtual pura (= 0); <<virtual>> = virtual com corpo; <<livre>> = funcao nao membro.

var CLASSES = [
  { pac: 'modelo', nome: 'Partida', def: 'O juiz do jogo',
    at: ['-CARTAS_INICIAIS: int = 3 {const}', '-BONUS_SEGUNDO_MINIMO: int = 1 {const}', '-BONUS_SEGUNDO_MAXIMO: int = 2 {const}', '-INDICE_HUMANO: int = 0 {const}', '-INDICE_IA: int = 1 {const}', '-humano: Jogador*', '-ia: Jogador*', '-daVez: int', '-turno: int', '-resultado: ResultadoPartida', '-log: LogPartida', '-gerador: GeradorAleatorio', '-catalogo: Catalogo&', '-eventos: vector<EventoBatalha>'],
    op: ['+Partida(catalogo: Catalogo&, personagem: const string&)',
         '+Partida(catalogo: Catalogo&, personagem: const string&, semente: int)',
         '+~Partida()',
         '+iniciar(): void',
         '+trocarCartasMulligan(jogador: Jogador&, indice: int): void',
         '+iniciarTurno(): void',
         '+encerrarTurno(): void',
         '+desistir(): void',
         '+jogarCarta(indiceMao: int, alvo: const Alvo&): bool',
         '+atacar(atacante: int, defensor: int): bool',
         '+atacar(atacante: int): bool',
         '+usarPoder(alvo: const Alvo&): bool',
         '+comprarCarta(jogador: Jogador&): void',
         '+executarAcaoAutomatica(): bool',
         '+causarDano(autor: Jogador&, alvo: const Alvo&, dano: int): int',
         '+curar(alvo: const Alvo&, quantidade: int): int',
         '+aplicarBuff(criatura: Criatura&, bonus: const Atributos&): void',
         '+consumirEventos(): vector<EventoBatalha>',
         '+podeJogarCarta(indiceMao: int, alvo: const Alvo&): bool',
         '+podeAtacar(atacante: int, defensor: int): bool',
         '+podeAtacar(atacante: int): bool',
         '+podeUsarPoder(alvo: const Alvo&): bool',
         '+jogadorDaVez(): Jogador&',
         '+adversarioDe(jogador: const Jogador&): Jogador&',
         '+alvoEstaEmJogo(alvo: const Alvo&): bool',
         '+ehVezDoHumano(): bool',
         '+terminou(): bool',
         '-Partida(outra: const Partida&)',
         '-operator=(outra: const Partida&): Partida&',
         '-criarJogadores(personagem: const string&): void',
         '-resolverMortes(): void',
         '-resolverMortesDe(jogador: Jogador&): bool',
         '-nomeComDono(criatura: const Criatura&, dono: const Jogador&): string',
         '-verificarFim(): void',
         '-registrarDano(alvo: const Alvo&, vidaAntes: int, escudoAntes: int, protegidoAntes: bool): void',
         '-pertenceA(alvo: const Alvo&, jogador: const Jogador&): bool'] },
  { pac: 'modelo', nome: 'Jogador', abstrata: true, def: 'Tudo o que pertence a um lado da mesa: her\u00f3i, Dracmas, deck, m\u00e3o, descarte e mesa',
    at: ['-LIMITE_MAO: int = 10 {const}', '-nome: string', '-heroi: Heroi', '-tesouro: Tesouro', '-deck: PilhaDeCartas', '-mao: PilhaDeCartas', '-descarte: PilhaDeCartas', '-mesa: Mesa', '-cartas: vector<Carta*>', '-danoCausado: int', '-cartasJogadas: int'],
    op: ['+Jogador(nome: const string&, heroi: const Heroi&)',
         '\u00abvirtual\u00bb +~Jogador()',
         '+receberCarta(carta: Carta*): void',
         '+comprarCarta(gerador: GeradorAleatorio&): void',
         '+precisaRefazerDeck(): bool',
         '+estaDerrotado(): bool',
         '+executarProximaAcao(partida: Partida&): bool {abstract}',
         '+fazerMulligan(partida: Partida&): void {abstract}',
         '+controladoPorIA(): bool {abstract}',
         '+registrarDanoCausado(dano: int): void',
         '+registrarCartaJogada(): void',
         '+quantidadeCartas(): int',
         '-Jogador(outro: const Jogador&)',
         '-operator=(outro: const Jogador&): Jogador&'] },
  { pac: 'modelo', nome: 'JogadorHumano', def: 'O lado de quem est\u00e1 jogando',
    at: [],
    op: ['+JogadorHumano(nome: const string&, heroi: const Heroi&)',
         '\u00aboverride\u00bb +executarProximaAcao(partida: Partida&): bool',
         '\u00aboverride\u00bb +fazerMulligan(partida: Partida&): void',
         '\u00aboverride\u00bb +controladoPorIA(): bool'] },
  { pac: 'modelo', nome: 'JogadorIA', def: 'O advers\u00e1rio controlado pelo computador',
    at: ['-CUSTO_MINIMO_TROCA: int = 5 {const}', '-ATAQUE_AO_HEROI: int = -1 {const}', '-NENHUMA: int = -1 {const}'],
    op: ['+JogadorIA(nome: const string&, heroi: const Heroi&)',
         '\u00aboverride\u00bb +executarProximaAcao(partida: Partida&): bool',
         '\u00aboverride\u00bb +fazerMulligan(partida: Partida&): void',
         '\u00aboverride\u00bb +controladoPorIA(): bool',
         '-escolherCarta(partida: Partida&, alvoEscolhido: Alvo&): int',
         '-escolherAlvo(partida: Partida&, carta: const Carta&): Alvo',
         '-escolherAtaque(partida: Partida&, atacante: int&, defensor: int&): bool',
         '-alvoParaDano(inimigo: Jogador&, dano: int, podeSerHeroi: bool): Alvo',
         '-alvoParaCura(): Alvo',
         '-alvoParaBuff(): Alvo',
         '-provocarMaisFraco(mesaInimiga: const Mesa&): int',
         '-trocaVantajosa(atacante: const Criatura&, mesaInimiga: const Mesa&): int',
         '-morreCom(criatura: const Criatura&, dano: int): bool'] },
  { pac: 'modelo', nome: 'LogPartida', def: 'A lista de frases do que aconteceu ("Zeus joga Raio"), mostrada no canto da tela da partida',
    at: ['-linhas: vector<string>'],
    op: ['+registrar(linha: const string&): void',
         '+ultimas(n: int): vector<string>',
         '+quantidade(): int'] },
  { pac: 'modelo', nome: 'GeradorAleatorio', def: 'O \u00fanico lugar do jogo que sorteia n\u00fameros',
    at: ['-semente: int', '-motor: QRandomGenerator'],
    op: ['+GeradorAleatorio()',
         '+GeradorAleatorio(semente: int)',
         '+inteiro(minimo: int, maximo: int): int'] },
  { pac: 'modelo', nome: 'EventoBatalha', def: 'Uma mudan\u00e7a de n\u00famero que a tela deve mostrar num bal\u00e3o: dano na vida ou no escudo, cura, b\u00f4nus ou Prote\u00e7\u00e3o perdida',
    at: ['-alvo: Alvo', '-tipo: TipoEventoBatalha', '-quantidade: int', '-bonus: Atributos'],
    op: ['+EventoBatalha(alvo: const Alvo&, tipo: TipoEventoBatalha, quantidade: int)',
         '+EventoBatalha(alvo: const Alvo&, bonus: const Atributos&)',
         '+texto(): string'] },
  { pac: 'modelo', nome: 'Heroi', def: 'O personagem do jogador (Zeus, H\u00e9rcules, Cronos\u2026), com vida, escudo e poder',
    at: ['-personagem: string', '-classe: ClasseHeroi', '-vida: int', '-vidaMaxima: int', '-escudo: int', '-danoPoder: int', '-custoPoder: int', '-poderUsado: bool'],
    op: ['+Heroi(personagem: const string&, classe: ClasseHeroi, vida: int, escudo: int, danoPoder: int, custoPoder: int)',
         '+receberDano(dano: int): int',
         '+curar(quantidade: int): void',
         '+podeUsarPoder(dracmas: int): bool',
         '+marcarPoderUsado(): void',
         '+novoTurno(): void',
         '+estaVivo(): bool',
         '+foiPoderUsado(): bool'] },
  { pac: 'modelo', nome: 'Tesouro', def: 'As Dracmas de um jogador: estoque, renda por turno e os efeitos que aumentam ou reduzem a renda',
    at: ['-RENDA_MAXIMA: int = 6 {const}', '-RENDA_MINIMA: int = 1 {const}', '-ESTOQUE_MAXIMO: int = 10 {const}', '-estoque: int', '-renda: int', '-modificadores: vector<ModificadorRenda>'],
    op: ['+Tesouro()',
         '+iniciarTurno(): void',
         '+pagar(valor: int): bool',
         '+receber(valor: int): void',
         '+retirar(valor: int): int',
         '+adicionarModificador(modificador: const ModificadorRenda&): void',
         '+removerModificadoresDe(origem: const Criatura*): void',
         '+rendaEfetiva(): int',
         '\u00ablivre\u00bb +textoDracmas(quantidade: int): string'] },
  { pac: 'modelo', nome: 'ModificadorRenda', def: 'Um efeito de renda ativo: +1 ou \u22121 Dracma por N turnos, ou enquanto uma criatura estiver na mesa',
    at: ['-valor: int', '-turnosRestantes: int', '-origem: const Criatura*'],
    op: ['+ModificadorRenda(valor: int, turnos: int)',
         '+ModificadorRenda(valor: int, origem: const Criatura*)',
         '+passarTurno(): bool',
         '+ehEnquantoNaMesa(): bool'] },
  { pac: 'modelo', nome: 'PilhaDeCartas', def: 'Uma sequ\u00eancia de cartas com limite opcional',
    at: ['-cartas: vector<Carta*>', '-limite: int'],
    op: ['+PilhaDeCartas(limite: int = SEM_LIMITE)',
         '+adicionar(carta: Carta*): bool',
         '+retirarTopo(): Carta*',
         '+remover(indice: int): Carta*',
         '+substituir(indice: int, nova: Carta*): Carta*',
         '+embaralhar(gerador: GeradorAleatorio&): void',
         '+transferirTudoPara(destino: PilhaDeCartas&): void',
         '+quantidade(): int',
         '+cartaEm(indice: int): Carta*',
         '+contem(carta: const Carta*): bool',
         '+estaVazia(): bool',
         '+estaCheia(): bool',
         '-indiceValido(indice: int): bool'] },
  { pac: 'modelo', nome: 'Mesa', def: 'As criaturas em campo de um jogador, at\u00e9 7',
    at: ['-LIMITE: int = 7 {const}', '-criaturas: vector<Criatura*>'],
    op: ['+Mesa()',
         '+adicionar(criatura: Criatura*): bool',
         '+remover(indice: int): Criatura*',
         '+novoTurno(): void',
         '+temProvocar(): bool',
         '+estaCheia(): bool',
         '+estaVazia(): bool',
         '+quantidade(): int',
         '+criaturaEm(indice: int): Criatura*',
         '+contem(criatura: const Criatura*): bool'] },
  { pac: 'modelo', nome: 'Carta', abstrata: true, def: 'O que toda carta tem: id, nome, custo, classe, arte, frase e efeitos',
    at: ['-id: string', '-nome: string', '-caminhoArte: string', '-frase: string', '-custo: int', '-classe: ClasseCarta', '-efeitos: vector<Efeito>'],
    op: ['+Carta(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)',
         '\u00abvirtual\u00bb +~Carta()',
         '+jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void {abstract}',
         '+podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool {abstract}',
         '+tipo(): TipoCarta {abstract}',
         '+descricaoTipo(): string {abstract}',
         '+clonar(): Carta* {abstract}',
         '\u00abvirtual\u00bb +texto(): string',
         '+setFrase(novaFrase: const string&): void',
         '+adicionarEfeito(efeito: const Efeito&): void',
         '+precisaDeAlvo(gatilho: Gatilho): bool',
         '+operator==(outra: const Carta&): bool',
         '\u00ablivre\u00bb +operator<<(saida: ostream&, carta: const Carta&): ostream&'] },
  { pac: 'modelo', nome: 'Criatura', def: 'Carta que vai para a mesa, ataca e recebe dano',
    at: ['-categoria: CategoriaCriatura', '-base: Atributos', '-ataque: int', '-vida: int', '-vidaMaxima: int', '-provocar: bool', '-investida: bool', '-protecao: bool', '-protecaoAtiva: bool', '-jaAtacou: bool', '-entrouNesteTurno: bool'],
    op: ['+Criatura(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&, categoria: CategoriaCriatura, base: const Atributos&, provocar: bool, investida: bool, protecao: bool)',
         '\u00aboverride\u00bb +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void',
         '\u00aboverride\u00bb +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool',
         '\u00aboverride\u00bb +tipo(): TipoCarta',
         '\u00aboverride\u00bb +descricaoTipo(): string',
         '\u00aboverride\u00bb +clonar(): Carta*',
         '\u00aboverride\u00bb +texto(): string',
         '+atacar(defensor: Criatura&, danoSofrido: int&): int',
         '+atacar(heroi: Heroi&): int',
         '+receberDano(dano: int): int',
         '+curar(quantidade: int): void',
         '+aplicarBuff(bonus: const Atributos&): void',
         '+podeAtacar(): bool',
         '+estaViva(): bool',
         '+novoTurno(): void',
         '+reiniciar(): void',
         '+temProvocar(): bool',
         '+temInvestida(): bool',
         '+temProtecao(): bool',
         '+estaProtegida(): bool'] },
  { pac: 'modelo', nome: 'Feitico', def: 'Carta de efeito imediato: aplica os efeitos e vai para o descarte',
    at: [],
    op: ['+Feitico(id: const string&, nome: const string&, custo: int, classe: ClasseCarta, caminhoArte: const string&)',
         '\u00aboverride\u00bb +jogar(partida: Partida&, dono: Jogador&, alvo: const Alvo&): void',
         '\u00aboverride\u00bb +podeSerJogada(partida: const Partida&, dono: const Jogador&, alvo: const Alvo&): bool',
         '\u00aboverride\u00bb +tipo(): TipoCarta',
         '\u00aboverride\u00bb +descricaoTipo(): string',
         '\u00aboverride\u00bb +clonar(): Carta*',
         '+precisaDeAlvoAoJogar(): bool'] },
  { pac: 'modelo', nome: 'Atributos', def: 'Um par ataque/vida',
    at: ['-ataque: int', '-vida: int'],
    op: ['+Atributos(ataque: int = 0, vida: int = 0)',
         '+operator+(outro: const Atributos&): Atributos',
         '+operator==(outro: const Atributos&): bool'] },
  { pac: 'modelo', nome: 'Efeito', def: 'Um efeito de carta (dano, cura, comprar carta, Dracmas, b\u00f4nus, renda), com o gatilho (quando dispara) e o tipo de alvo',
    at: ['-tipo: TipoEfeito', '-valor: int', '-bonus: Atributos', '-gatilho: Gatilho', '-alvo: TipoAlvo', '-duracao: int'],
    op: ['+Efeito(tipo: TipoEfeito, valor: int, gatilho: Gatilho, alvo: TipoAlvo, duracao: int = 0)',
         '+Efeito(bonus: const Atributos&, gatilho: Gatilho, alvo: TipoAlvo)',
         '+aplicar(partida: Partida&, dono: Jogador&, alvoEscolhido: const Alvo&, origem: const Criatura* = nullptr): void',
         '+precisaDeAlvo(): bool',
         '+alvoEhValido(partida: const Partida&, dono: const Jogador&, alvoEscolhido: const Alvo&): bool',
         '+existeAlvoValido(partida: const Partida&, dono: const Jogador&): bool',
         '+texto(): string',
         '-textoDoAlvo(): string',
         '-textoDoGatilho(): string',
         '\u00ablivre\u00bb +operator<<(saida: ostream&, efeito: const Efeito&): ostream&'] },
  { pac: 'modelo', nome: 'Alvo', def: 'Quem recebe uma a\u00e7\u00e3o: uma criatura ou um her\u00f3i (ou nenhum)',
    at: ['-criatura: Criatura*', '-heroi: Heroi*'],
    op: ['+Alvo()',
         '+Alvo(criatura: Criatura&)',
         '+Alvo(heroi: Heroi&)',
         '+receberDano(dano: int): int',
         '+curar(quantidade: int): void',
         '+ehCriatura(): bool',
         '+ehHeroi(): bool',
         '+ehValido(): bool',
         '+vidaAtual(): int',
         '+escudoAtual(): int',
         '+estaProtegido(): bool',
         '+descricao(): string'] },
  { pac: 'persistencia', nome: 'Catalogo', def: 'L\u00ea dados/cartas.txt e dados/herois.txt e monta o deck de cada jogador com c\u00f3pias das cartas (clonar())',
    at: ['-TAMANHO_DECK: int = 20 {const}', '-CARTAS_NEUTRAS_POR_DECK: int = 10 {const}', '-CARTAS_DA_CLASSE_POR_DECK: int = TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK {const}', '-modelos: vector<Carta*>', '-herois: vector<Heroi>'],
    op: ['+Catalogo()',
         '+~Catalogo()',
         '+carregar(arquivoCartas: const string&, arquivoHerois: const string&): bool',
         '+adicionarModelo(modelo: Carta*): void',
         '+adicionarHeroi(heroi: const Heroi&): void',
         '+montarDeck(jogador: Jogador&, classe: ClasseHeroi): void',
         '+heroiPorNome(personagem: const string&): Heroi',
         '+heroiAleatorio(gerador: GeradorAleatorio&): Heroi',
         '+quantidadeModelos(): int',
         '+modeloEm(indice: int): const Carta*',
         '+quantidadeHerois(): int',
         '+heroiEm(indice: int): const Heroi&',
         '-Catalogo(outro: const Catalogo&)',
         '-operator=(outro: const Catalogo&): Catalogo&',
         '-classeDasCartas(classe: ClasseHeroi): ClasseCarta',
         '-heroiVazio(): Heroi',
         '-carregarCartas(arquivo: const string&): bool',
         '-carregarHerois(arquivo: const string&): bool',
         '-lerCarta(campos: const vector<string>&, motivo: string&): Carta*',
         '-lerPalavrasChave(campo: const string&, provocar: bool&, investida: bool&, protecao: bool&, motivo: string&): bool',
         '-lerEfeitos(campo: const string&, tipo: TipoCarta, efeitos: vector<Efeito>&, motivo: string&): bool',
         '-lerEfeito(texto: const string&, tipo: TipoCarta, efeitos: vector<Efeito>&, motivo: string&): bool',
         '-lerClasse(campos: const vector<string>&, classes: vector<Heroi>&, motivo: string&): bool',
         '-lerPersonagem(campos: const vector<string>&, classes: const vector<Heroi>&, motivo: string&): bool',
         '-existeModelo(id: const string&): bool',
         '-existeHeroi(personagem: const string&): bool'] },
  { pac: 'persistencia', nome: 'Historico', def: 'As partidas j\u00e1 jogadas (historico.txt) e as estat\u00edsticas por classe e por her\u00f3i',
    at: ['-registros: vector<RegistroPartida>'],
    op: ['+registrar(registro: const RegistroPartida&): void',
         '+salvar(caminho: const string&): bool',
         '+carregar(caminho: const string&): bool',
         '+vitorias(classe: ClasseHeroi): int',
         '+derrotas(classe: ClasseHeroi): int',
         '+vitorias(personagem: const string&): int',
         '+derrotas(personagem: const string&): int',
         '+podeGravar(caminho: const string&): bool',
         '+quantidade(): int',
         '+registroEm(indice: int): const RegistroPartida&'] },
  { pac: 'persistencia', nome: 'RegistroPartida', def: 'Uma partida terminada: data, her\u00f3is, resultado e turnos',
    at: ['-data: string', '-heroiJogador: string', '-classeJogador: ClasseHeroi', '-heroiIA: string', '-resultado: ResultadoPartida', '-turnos: int', '-valido: bool'],
    op: ['+RegistroPartida(data: const string&, heroiJogador: const string&, classeJogador: ClasseHeroi, heroiIA: const string&, resultado: ResultadoPartida, turnos: int)',
         '+RegistroPartida(linha: const string&)',
         '+ehValido(): bool',
         '\u00ablivre\u00bb +operator<<(saida: ostream&, registro: const RegistroPartida&): ostream&'] },
  { pac: 'persistencia', nome: 'Opcoes', def: 'As prefer\u00eancias do jogador (opcoes.txt): pausa da IA e rel\u00f3gio de 60 s ligado ou n\u00e3o',
    at: ['-PAUSA_IA_PADRAO: int = 1000 {const}', '-PAUSA_IA_MINIMA: int = 200 {const}', '-PAUSA_IA_MAXIMA: int = 5000 {const}', '-RELOGIO_LIGADO_PADRAO: bool = true {const}', '-pausaIA: int', '-relogioLigado: bool'],
    op: ['+Opcoes()',
         '+carregar(caminho: const string&): bool',
         '+salvar(caminho: const string&): bool',
         '+setPausaIA(milissegundos: int): void',
         '+setRelogioLigado(ligado: bool): void'] },
  { pac: 'interface', nome: 'JanelaPrincipal', def: 'A janela do jogo',
    at: ['-LARGURA_JANELA: int = 1366 {const}', '-ALTURA_JANELA: int = 768 {const}', '-catalogo: Catalogo', '-historico: Historico', '-opcoes: Opcoes', '-partida: Partida*', '-semente: int', '-carregou: bool', '-avisouSemGravacao: bool', '-telas: QStackedWidget*'],
    op: ['+JanelaPrincipal(semente: int = SEM_SEMENTE, parent: QWidget* = nullptr)',
         '\u00aboverride\u00bb +~JanelaPrincipal()',
         '+dadosCarregados(): bool',
         '+conferirGravacao(): void',
         '\u00abslot\u00bb -mostrarMenu(): void',
         '\u00abslot\u00bb -mostrarSelecaoHeroi(): void',
         '\u00abslot\u00bb -mostrarRegras(): void',
         '\u00abslot\u00bb -mostrarHistorico(): void',
         '\u00abslot\u00bb -comecarPartida(personagem: const QString&): void',
         '\u00abslot\u00bb -comecarTurnos(): void',
         '\u00abslot\u00bb -terminarPartida(): void',
         '\u00abslot\u00bb -voltarAoMenu(): void',
         '\u00abslot\u00bb -salvarOpcoes(): void',
         '-criarTelas(): void',
         '-registrarNoHistorico(): void',
         '-avisarSemGravacao(): void',
         '-liberarPartida(): void'] },
  { pac: 'interface', nome: 'TelaComFundo', abstrata: true, def: 'A base de todas as telas: desenha a imagem de fundo (Olimpo ou mesa de m\u00e1rmore) com um v\u00e9u escuro opcional',
    at: ['-original: QPixmap', '-escalada: QPixmap', '-fundoProcurado: bool'],
    op: ['+TelaComFundo(parent: QWidget* = nullptr)',
         '#caminhoDoFundo(): QString {abstract}',
         '\u00abvirtual\u00bb #opacidadeDoVeu(): int',
         '\u00aboverride\u00bb #paintEvent(evento: QPaintEvent*): void',
         '\u00aboverride\u00bb #resizeEvent(evento: QResizeEvent*): void',
         '-carregarFundo(): void',
         '-escalarFundo(): void'] },
  { pac: 'interface', nome: 'TelaMenu', def: 'O menu inicial: Jogar, Regras, Hist\u00f3rico e Sair',
    at: [],
    op: ['+TelaMenu(parent: QWidget* = nullptr)',
         '\u00absignal\u00bb +jogarPedido(): void',
         '\u00absignal\u00bb +regrasPedido(): void',
         '\u00absignal\u00bb +historicoPedido(): void',
         '\u00absignal\u00bb +sairPedido(): void',
         '\u00abslot\u00bb -abrirManual(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #opacidadeDoVeu(): int'] },
  { pac: 'interface', nome: 'TelaRegras', def: '"Como jogar": o resumo das regras, a legenda dos bal\u00f5es e os n\u00fameros das classes, lidos do Catalogo',
    at: ['-catalogo: const Catalogo&'],
    op: ['+TelaRegras(catalogo: const Catalogo&, parent: QWidget* = nullptr)',
         '\u00absignal\u00bb +voltarPedido(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #opacidadeDoVeu(): int'] },
  { pac: 'interface', nome: 'TelaSelecaoHeroi', def: 'A escolha do her\u00f3i: os 9 personagens, com vida, escudo e poder, por classe',
    at: ['-catalogo: const Catalogo&'],
    op: ['+TelaSelecaoHeroi(catalogo: const Catalogo&, parent: QWidget* = nullptr)',
         '\u00absignal\u00bb +heroiEscolhido(personagem: const QString&): void',
         '\u00absignal\u00bb +voltarPedido(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #opacidadeDoVeu(): int',
         '\u00abslot\u00bb -heroiClicado(indice: int): void'] },
  { pac: 'interface', nome: 'TelaMulligan', def: 'A m\u00e3o inicial: o jogador marca as cartas que quer trocar antes do primeiro turno',
    at: ['-partida: Partida*', '-marcadas: vector<bool>'],
    op: ['+TelaMulligan(parent: QWidget* = nullptr)',
         '+mostrar(novaPartida: Partida*): void',
         '+desligar(): void',
         '\u00absignal\u00bb +mulliganConcluido(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00abslot\u00bb -cartaClicada(): void',
         '\u00abslot\u00bb -confirmarClicado(): void'] },
  { pac: 'interface', nome: 'TelaPartida', def: 'A mesa do jogo: her\u00f3is, mesas, m\u00e3os, log, rel\u00f3gio do turno e a aba Op\u00e7\u00f5es',
    at: ['-SEGUNDOS_POR_TURNO: int = 60 {const}', '-UM_SEGUNDO_MS: int = 1000 {const}', '-NENHUM: int = -1 {const}', '-partida: Partida*', '-opcoes: Opcoes&', '-timerTurno: QTimer*', '-timerIA: QTimer*', '-segundosRestantes: int', '-modo: ModoSelecao', '-indiceSelecionado: int', '-linhasDoLog: int', '-fimAvisado: bool'],
    op: ['+TelaPartida(opcoes: Opcoes&, parent: QWidget* = nullptr)',
         '+comecar(novaPartida: Partida*): void',
         '+desligar(): void',
         '\u00absignal\u00bb +partidaTerminada(): void',
         '\u00absignal\u00bb +opcoesAlteradas(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #mousePressEvent(evento: QMouseEvent*): void',
         '\u00aboverride\u00bb #keyPressEvent(evento: QKeyEvent*): void',
         '\u00abslot\u00bb -cartaClicada(): void',
         '\u00abslot\u00bb -relogioAlterado(ligado: bool): void',
         '\u00abslot\u00bb -segundoPassou(): void',
         '\u00abslot\u00bb -executarAcaoIA(): void',
         '\u00abslot\u00bb -relogioClicado(): void',
         '-guardarPosicoes(): void',
         '-mostrarEventos(): void'] },
  { pac: 'interface', nome: 'TelaResultado', def: 'Vit\u00f3ria ou derrota, o resumo da partida e as frases especiais (Aquiles e \u00cdcaro)',
    at: ['-partida: Partida*'],
    op: ['+TelaResultado(parent: QWidget* = nullptr)',
         '+mostrar(novaPartida: Partida*): void',
         '+desligar(): void',
         '\u00absignal\u00bb +voltarAoMenuPedido(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #opacidadeDoVeu(): int'] },
  { pac: 'interface', nome: 'TelaHistorico', def: 'As partidas anteriores e as estat\u00edsticas por her\u00f3i e por classe',
    at: ['-historico: const Historico&', '-catalogo: const Catalogo&'],
    op: ['+TelaHistorico(historico: const Historico&, catalogo: const Catalogo&, parent: QWidget* = nullptr)',
         '+atualizar(): void',
         '\u00absignal\u00bb +voltarPedido(): void',
         '\u00aboverride\u00bb #caminhoDoFundo(): QString',
         '\u00aboverride\u00bb #opacidadeDoVeu(): int'] },
  { pac: 'interface', nome: 'WidgetCarta', def: 'Desenha uma carta (arte ou placeholder, custo, ataque/vida, texto) ou o verso, e avisa quando \u00e9 clicada',
    at: ['-carta: const Carta*', '-arte: QPixmap', '-destaque: DestaqueCarta', '-estado: QString'],
    op: ['+WidgetCarta(carta: const Carta* = nullptr, parent: QWidget* = nullptr)',
         '+setCarta(novaCarta: const Carta*): void',
         '+setDestaque(novoDestaque: DestaqueCarta): void',
         '+setEstado(novoEstado: const QString&): void',
         '\u00absignal\u00bb +clicada(): void',
         '\u00aboverride\u00bb #paintEvent(evento: QPaintEvent*): void',
         '\u00aboverride\u00bb #mousePressEvent(evento: QMouseEvent*): void'] },
  { pac: 'interface', nome: 'BalaoDeValor', def: 'O bal\u00e3o que sobe e some sobre uma carta ou her\u00f3i ("\u22123", "+2/+0", "\u2212Prote\u00e7\u00e3o")',
    at: [],
    op: ['+BalaoDeValor(texto: const QString&, cor: const QColor&, centro: const QPoint&, atrasoMs: int, parent: QWidget*)',
         '\u00abslot\u00bb -comecar(): void',
         '\u00abslot\u00bb -terminar(): void'] },
  { pac: 'interface', nome: 'BalaoDeFala', def: 'O bal\u00e3o de fala do Cronos (easter egg do rel\u00f3gio)',
    at: ['-fala: QString', '-temporizador: QTimer*'],
    op: ['+BalaoDeFala(fala: const QString&, parent: QWidget*)',
         '+falarEm(ponta: const QPoint&): void',
         '+estaFalando(): bool',
         '\u00abslot\u00bb +calar(): void',
         '\u00aboverride\u00bb #paintEvent(evento: QPaintEvent*): void'] },
  { pac: 'interface', nome: 'RotuloClicavel', def: 'Um texto que emite um sinal quando clicado (subt\u00edtulo do menu e rel\u00f3gio da partida)',
    at: [],
    op: ['+RotuloClicavel(texto: const QString& = QString(), parent: QWidget* = nullptr)',
         '\u00absignal\u00bb +clicado(): void',
         '\u00aboverride\u00bb #mousePressEvent(evento: QMouseEvent*): void'] },
  { pac: 'interface', nome: 'DialogoManual', def: 'A janela de "O Manual": pergaminho c\u00f4mico, cr\u00e9ditos e vers\u00edculo (easter egg do subt\u00edtulo)',
    at: [],
    op: ['+DialogoManual(parent: QWidget* = nullptr)'] }
];

// ------------------- DADOS: RELACIONAMENTOS (secao 6) --- //
// [tipo, a, b, multiplicidade em b, nome, grupo]  (a = todo/cliente/filha; b = parte/fornecedor/mae)
// tipo: comp | agreg | assoc | heranca | uso ; grupo: M (modelo e persistencia) | I (interface)

var DADOS_RELACOES = [
  ['comp', 'Partida', 'Jogador', '2', 'humano, ia', 'M'],
  ['comp', 'Partida', 'LogPartida', '1', '', 'M'],
  ['comp', 'Partida', 'GeradorAleatorio', '1', '', 'M'],
  ['comp', 'Partida', 'EventoBatalha', '0..*', 'eventos', 'M'],
  ['assoc', 'Partida', 'Catalogo', '1', 'usa', 'M'],
  ['heranca', 'JogadorHumano', 'Jogador', '', '', 'M'],
  ['heranca', 'JogadorIA', 'Jogador', '', '', 'M'],
  ['uso', 'Jogador', 'Partida', '', 'executarProximaAcao(Partida&)', 'M'],
  ['comp', 'Jogador', 'Heroi', '1', '', 'M'],
  ['comp', 'Jogador', 'Tesouro', '1', '', 'M'],
  ['comp', 'Jogador', 'PilhaDeCartas', '3', 'deck, mao, descarte', 'M'],
  ['comp', 'Jogador', 'Mesa', '1', '', 'M'],
  ['comp', 'Jogador', 'Carta', '0..*', 'cartas (dono)', 'M'],
  ['agreg', 'PilhaDeCartas', 'Carta', '0..*', '', 'M'],
  ['uso', 'PilhaDeCartas', 'GeradorAleatorio', '', 'embaralhar', 'M'],
  ['agreg', 'Mesa', 'Criatura', '0..7', '', 'M'],
  ['comp', 'Tesouro', 'ModificadorRenda', '0..*', '', 'M'],
  ['assoc', 'ModificadorRenda', 'Criatura', '0..1', 'origem', 'M'],
  ['heranca', 'Criatura', 'Carta', '', '', 'M'],
  ['heranca', 'Feitico', 'Carta', '', '', 'M'],
  ['comp', 'Carta', 'Efeito', '0..*', '', 'M'],
  ['uso', 'Carta', 'Alvo', '', 'jogar(..., alvo)', 'M'],
  ['comp', 'Criatura', 'Atributos', '1', 'base', 'M'],
  ['comp', 'Efeito', 'Atributos', '1', 'bonus', 'M'],
  ['uso', 'Efeito', 'Alvo', '', 'aplicar(..., alvo)', 'M'],
  ['assoc', 'Alvo', 'Criatura', '0..1', '', 'M'],
  ['assoc', 'Alvo', 'Heroi', '0..1', '', 'M'],
  ['comp', 'EventoBatalha', 'Alvo', '1', '', 'M'],
  ['comp', 'EventoBatalha', 'Atributos', '1', 'bonus', 'M'],
  ['comp', 'Catalogo', 'Carta', '0..*', 'modelos', 'M'],
  ['comp', 'Catalogo', 'Heroi', '0..*', 'herois', 'M'],
  ['comp', 'Historico', 'RegistroPartida', '0..*', '', 'M'],
  ['heranca', 'JanelaPrincipal', 'QMainWindow', '', '', 'I'],
  ['heranca', 'TelaComFundo', 'QWidget', '', '', 'I'],
  ['heranca', 'TelaMenu', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaRegras', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaSelecaoHeroi', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaHistorico', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaResultado', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaMulligan', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'TelaPartida', 'TelaComFundo', '', '', 'I'],
  ['heranca', 'WidgetCarta', 'QFrame', '', '', 'I'],
  ['heranca', 'BalaoDeValor', 'QLabel', '', '', 'I'],
  ['heranca', 'BalaoDeFala', 'QWidget', '', '', 'I'],
  ['heranca', 'RotuloClicavel', 'QLabel', '', '', 'I'],
  ['heranca', 'DialogoManual', 'QDialog', '', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Catalogo', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Historico', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Opcoes', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'Partida', '0..1', 'partida atual', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaMenu', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaRegras', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaSelecaoHeroi', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaMulligan', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaPartida', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaResultado', '1', '', 'I'],
  ['comp', 'JanelaPrincipal', 'TelaHistorico', '1', '', 'I'],
  ['comp', 'TelaMenu', 'RotuloClicavel', '1', 'subtitulo', 'I'],
  ['uso', 'TelaMenu', 'DialogoManual', '', 'abre', 'I'],
  ['assoc', 'TelaRegras', 'Catalogo', '1', '', 'I'],
  ['assoc', 'TelaSelecaoHeroi', 'Catalogo', '1', '', 'I'],
  ['assoc', 'TelaHistorico', 'Historico', '1', '', 'I'],
  ['assoc', 'TelaHistorico', 'Catalogo', '1', '', 'I'],
  ['assoc', 'TelaMulligan', 'Partida', '0..1', '', 'I'],
  ['comp', 'TelaMulligan', 'WidgetCarta', '0..*', '', 'I'],
  ['assoc', 'TelaPartida', 'Partida', '0..1', '', 'I'],
  ['assoc', 'TelaPartida', 'Opcoes', '1', 'pausa e relogio', 'I'],
  ['comp', 'TelaPartida', 'WidgetCarta', '0..*', '', 'I'],
  ['assoc', 'TelaPartida', 'Carta', '0..*', 'cartasAntes', 'I'],
  ['comp', 'TelaPartida', 'RotuloClicavel', '1', 'relogio', 'I'],
  ['comp', 'TelaPartida', 'BalaoDeFala', '1', 'falaDoCronos', 'I'],
  ['uso', 'TelaPartida', 'EventoBatalha', '', 'consumirEventos()', 'I'],
  ['uso', 'TelaPartida', 'BalaoDeValor', '', 'cria', 'I'],
  ['assoc', 'TelaResultado', 'Partida', '0..1', '', 'I'],
  ['assoc', 'WidgetCarta', 'Carta', '0..1', 'mostra', 'I']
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
  if (modelo != null) RELACOES.push({ modelo: modelo, tipo: tipoRel, a: d[1], b: d[2], grupo: d[5] });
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

/* Ponto [caixa, fx, fy, dx, dy]: canto da caixa + fracao da largura e da altura + deslocamento */
function pontoNaCaixa(ps, p) {
  var b = ps[p[0]];
  return ponto(b.getLocation().getX() + p[1] * b.getWidth() + (p[3] || 0),
               b.getLocation().getY() + p[2] * b.getHeight() + (p[4] || 0));
}

/* Leva a linha pelos pontos dados (de A ate B), para ela contornar as caixas do caminho.
   Na heranca e no uso, o Astah guarda a linha de B para A: a lista e invertida */
function dobra(linha, ps, pontos, tipoRel) {
  var lista = [];
  for (var i = 0; i < pontos.length; i++) lista.push(pontoNaCaixa(ps, pontos[i]));
  if (tipoRel == 'heranca' || tipoRel == 'uso') lista.reverse();
  linha.setPoints(Java.to(lista, 'java.awt.geom.Point2D[]'));
}

/* cfg: { linhas, ordemX, grupos, gx, gy, nota, compactas, dobras, posicoes, notaEm }
   compactas: caixas que mostram so o nome; dobras: 'A-B' -> pontos por onde a linha passa;
   posicoes: caixa -> [x, y] escolhido a mao no Astah, no lugar da posicao calculada;
   notaEm: [x, y] da nota (sem isso, ela fica embaixo do diagrama) */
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
  for (var nome in (cfg.posicoes || {})) ps[nome].setLocation(ponto(cfg.posicoes[nome][0], cfg.posicoes[nome][1]));
  for (var k = 0; k < RELACOES.length; k++) {
    var rel = RELACOES[k];
    if (cfg.grupos.indexOf(rel.grupo) < 0 || !ps[rel.a] || !ps[rel.b]) continue;
    tenta('linha ' + rel.a + '-' + rel.b, function () {
      var linha = de.createLinkPresentation(rel.modelo, ps[rel.a], ps[rel.b]);
      var pontos = cfg.dobras ? cfg.dobras[rel.a + '-' + rel.b] : null;
      if (pontos) dobra(linha, ps, pontos, rel.tipo);
    });
  }
  var notaEm = cfg.notaEm || [40, yFim - cfg.gy + 60];
  if (cfg.nota) tenta('nota ' + titulo, function () { de.createNote(cfg.nota, ponto(notaEm[0], notaEm[1])); });
  return d;
}

var LEGENDA_CPP =
  'Conven\u00e7\u00f5es C++ dos diagramas detalhados\n' +
  '\u2022 It\u00e1lico: classe abstrata / fun\u00e7\u00e3o virtual pura (= 0)\n' +
  '\u2022 \u00abvirtual\u00bb: virtual com corpo \u00b7 \u00aboverride\u00bb: sobrescreve a base\n' +
  '\u2022 \u00ablivre\u00bb: fun\u00e7\u00e3o n\u00e3o membro declarada no cabe\u00e7alho da classe\n' +
  '\u2022 Membro const com valor inicial = constante da classe; getters simples omitidos (lista completa nas fichas)\n' +
  '\u2022 \u00absignal\u00bb / \u00abslot\u00bb: sinal e slot do Qt\n' +
  '\u2022 Composi\u00e7\u00e3o (losango cheio): o todo cria e destr\u00f3i a parte (valor ou new/delete)\n' +
  '\u2022 Agrega\u00e7\u00e3o (losango vazio): s\u00f3 guarda ponteiro, n\u00e3o \u00e9 dona (DP01)\n' +
  '\u2022 Tracejada com seta aberta (uso): recebe como par\u00e2metro e n\u00e3o guarda';

// ------------------- EXECUCAO --- //

TM.beginTransaction();
try {
  for (var i = 0; i < PACOTES.length; i++) PAC[PACOTES[i]] = ed.createPackage(projeto, PACOTES[i]);
  for (var i2 = 0; i2 < EXTERNAS.length; i2++) C[EXTERNAS[i2][1]] = ed.createClass(PAC[EXTERNAS[i2][0]], EXTERNAS[i2][1]);
  for (var e1 = 0; e1 < ENUMS.length; e1++) {
    var en = ed.createEnumeration(PAC[ENUMS[e1][3]], ENUMS[e1][0]);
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

  criaDiagrama('1. Camadas', {
    linhas: [ { nomes: ['interface'], ancora: ['interface', 'modelo'] },
              { nomes: ['persistencia', 'modelo', 'Qt'] },
              { nomes: ['std'], ancora: ['std', 'persistencia', 0.5, 1.0, -70] } ],
    ordemX: [1, 0, 2], grupos: ['P'], gx: 140, gy: 140,
    nota: 'A interface depende do modelo e da persist\u00eancia; o modelo n\u00e3o conhece a interface (DP11).\n' +
          '\u00danica depend\u00eancia do modelo com o Qt: GeradorAleatorio (QRandomGenerator, DP06).' });

  criaDiagrama('2. Mapa do modelo', {
    linhas: [ { nomes: ['LogPartida', 'GeradorAleatorio'], ancora: ['LogPartida', 'Partida', 1.0, 0.5, 60] },
              { segs: [ { nomes: ['Catalogo', 'Partida'], ancora: ['Partida', 'Jogador'] },
                        { nomes: ['Opcoes', 'Historico', 'RegistroPartida'], ancora: ['RegistroPartida', 'Catalogo', 1.0, 0.0, 160] } ] },
              { segs: [ { nomes: ['Heroi', 'Jogador', 'Tesouro'] },
                        { nomes: ['EventoBatalha'], ancora: ['EventoBatalha', 'Jogador', 1.0, 0.5, 640] } ] },
              { segs: [ { nomes: ['Alvo', 'PilhaDeCartas', 'JogadorHumano'], ancora: ['JogadorHumano', 'Jogador', 1.0, 0.5, 150] },
                        { nomes: ['JogadorIA', 'Mesa', 'ModificadorRenda'], ancora: ['JogadorIA', 'Jogador', 0.0, 0.5, -150] } ] },
              { nomes: ['Efeito', 'Carta'], ancora: ['Carta', 'Jogador'] },
              { nomes: ['Atributos', 'Criatura', 'Feitico'], ancora: ['Criatura', 'Carta'] } ],
    ordemX: [2, 1, 0, 3, 4, 5], grupos: ['M'], gx: 120, gy: 130, compactas: 'todas', notaEm: [1016, 126],
    dobras: { 'PilhaDeCartas-GeradorAleatorio': [['PilhaDeCartas', 0.6, 0], ['Catalogo', 0, 0, -100, -55], ['GeradorAleatorio', 0, 0.6]],
              'Jogador-Partida': [['Jogador', 0.9, 0], ['Jogador', 1, 0, 110, -65], ['Partida', 0.95, 1]],
              'EventoBatalha-Atributos': [['EventoBatalha', 0.3, 1], ['Alvo', 0, 1, -25, 200], ['Atributos', 0, 0.4]] },
    nota: 'Mapa: s\u00f3 os nomes das 22 classes de modelo e persist\u00eancia e todas as liga\u00e7\u00f5es.\n' +
          'Os membros est\u00e3o nos diagramas 3 a 7 e nas fichas da se\u00e7\u00e3o 4 da MODELAGEM_UML.md.\n' +
          'Losango cheio: composi\u00e7\u00e3o (dono) \u00b7 losango vazio: agrega\u00e7\u00e3o (s\u00f3 ponteiro, DP01)\n' +
          'Seta vazada: heran\u00e7a \u00b7 tracejada com seta aberta: uso (recebe como par\u00e2metro e n\u00e3o guarda)' });

  criaDiagrama('3. A partida', {
    linhas: [ { nomes: ['Catalogo', 'Partida', 'GeradorAleatorio'], ancora: ['Partida', 'Jogador'] },
              { nomes: ['EventoBatalha', 'Jogador', 'LogPartida'] },
              { nomes: ['JogadorHumano', 'JogadorIA'], ancora: ['JogadorHumano', 'Jogador', 1.0, 0.5, -45] } ],
    ordemX: [1, 0, 2], grupos: ['M'], gx: 90, gy: 160, compactas: ['Catalogo', 'EventoBatalha'],
    posicoes: { Partida: [40, 223], Catalogo: [864, 273], GeradorAleatorio: [825, 438], EventoBatalha: [810, 674],
                LogPartida: [676, 1040], Jogador: [138, 1107], JogadorIA: [696, 1243], JogadorHumano: [138, 1629] },
    dobras: { 'Jogador-Partida': [['Jogador', 0.92, 0], ['Partida', 0.742, 1]] },
    nota: LEGENDA_CPP, notaEm: [158, 40] });

  criaDiagrama('4. O lado de um jogador', {
    linhas: [ { nomes: ['Heroi', 'Jogador', 'Tesouro'] },
              { nomes: ['PilhaDeCartas', 'Mesa', 'ModificadorRenda'], ancora: ['Mesa', 'Jogador', 0.0, 0.5, -45] },
              { segs: [ { nomes: ['Carta'], ancora: ['Carta', 'Jogador'] },
                        { nomes: ['Criatura'], ancora: ['Criatura', 'Mesa'] } ] } ],
    ordemX: [0, 1, 2], grupos: ['M'], gx: 90, gy: 160, compactas: ['Jogador', 'Carta', 'Criatura'],
    nota: 'O Jogador comp\u00f5e (losango cheio) as partes e \u00e9 o \u00fanico dono das cartas.\n' +
          'PilhaDeCartas (deck, m\u00e3o, descarte) e Mesa s\u00f3 guardam ponteiros: agrega\u00e7\u00e3o (losango vazio, DP01).' });

  criaDiagrama('5. As cartas', {
    linhas: [ { nomes: ['Atributos', 'Alvo', 'Efeito'], ancora: ['Alvo', 'Carta', 1.0, 0.0, 60] },
              { nomes: ['Carta'] },
              { nomes: ['Criatura', 'Feitico'], ancora: ['Criatura', 'Carta', 1.0, 0.5, -45] } ],
    ordemX: [1, 0, 2], grupos: ['M'], gx: 90, gy: 160, compactas: ['Efeito', 'Alvo'],
    dobras: { 'Efeito-Atributos': [['Efeito', 0.3, 1], ['Alvo', 1, 1, 30, 40], ['Atributos', 1, 0.8]] },
    nota: LEGENDA_CPP });

  criaDiagrama('6. Efeitos, alvos e eventos', {
    linhas: [ { nomes: ['Efeito', 'EventoBatalha'] },
              { nomes: ['Atributos', 'Alvo'], ancora: ['Atributos', 'Efeito', 0.5, 1.0, 45] },
              { nomes: ['Criatura', 'Heroi'], ancora: ['Criatura', 'Alvo', 1.0, 0.5, -45] } ],
    ordemX: [0, 1, 2], grupos: ['M'], gx: 90, gy: 160, compactas: ['Criatura', 'Heroi'],
    nota: 'Classes de valor: copiadas como um int, sem new/delete.\n' +
          'O Alvo aponta para uma criatura ou um her\u00f3i, sem posse (DP07); o EventoBatalha guarda uma c\u00f3pia dele.' });

  criaDiagrama('7. Persist\u00eancia', {
    linhas: [ { nomes: ['Catalogo', 'Opcoes', 'Historico', 'RegistroPartida'] },
              { nomes: ['Partida', 'Carta', 'Heroi'], ancora: ['Carta', 'Catalogo'] } ],
    ordemX: [0, 1], grupos: ['M'], gx: 90, gy: 160, compactas: ['Carta', 'Heroi', 'Partida'],
    nota: 'Arquivos de texto com campos separados por ; (ifstream/ofstream e stringstream).\n' +
          'Catalogo: dados/cartas.txt e dados/herois.txt \u00b7 Historico: historico.txt \u00b7 Opcoes: opcoes.txt' });

  criaDiagrama('8. Enumera\u00e7\u00f5es', {
    linhas: [ { nomes: ['ClasseHeroi', 'ClasseCarta', 'TipoCarta', 'CategoriaCriatura', 'ResultadoPartida'] },
              { nomes: ['TipoEfeito', 'Gatilho', 'TipoAlvo', 'TipoEventoBatalha'] } ],
    ordemX: [0, 1], grupos: [], gx: 90, gy: 120,
    nota: 'As 9 enum class do modelo, em src/modelo/Enumeracoes.h.\n' +
          'As 3 da interface (PapelDaFonte, ModoSelecao, DestaqueCarta) est\u00e3o no pacote interface.' });

  criaDiagrama('9. Janela e telas', {
    linhas: [ { nomes: ['QWidget'], ancora: ['QWidget', 'TelaComFundo'] },
              { nomes: ['TelaComFundo'], ancora: ['TelaComFundo', 'TelaHistorico'] },
              { nomes: ['TelaMenu', 'TelaRegras', 'TelaSelecaoHeroi', 'TelaHistorico', 'TelaPartida', 'TelaResultado', 'TelaMulligan'] },
              { nomes: ['Historico', 'Catalogo', 'JanelaPrincipal', 'Partida'], ancora: ['JanelaPrincipal', 'TelaHistorico'] },
              { nomes: ['QMainWindow', 'Opcoes'], ancora: ['QMainWindow', 'JanelaPrincipal'] } ],
    ordemX: [2, 1, 0, 3, 4], grupos: ['I'], gx: 70, gy: 160, notaEm: [458, 313],
    compactas: ['QWidget', 'QMainWindow', 'Catalogo', 'Partida', 'Historico', 'Opcoes', 'TelaPartida'],
    dobras: { 'TelaMenu-TelaComFundo': [['TelaMenu', 0.5, 0], ['TelaComFundo', 0, 0.6]],
              'TelaMulligan-TelaComFundo': [['TelaMulligan', 0.5, 0], ['TelaComFundo', 1, 0.6]],
              'JanelaPrincipal-TelaMenu': [['JanelaPrincipal', 0, 0.65], ['TelaMenu', 1, 0.8]],
              'JanelaPrincipal-TelaRegras': [['JanelaPrincipal', 0, 0.55], ['TelaRegras', 0.8, 1]],
              'JanelaPrincipal-TelaResultado': [['JanelaPrincipal', 1, 0.35], ['TelaResultado', 0.4, 1]],
              'TelaPartida-Opcoes': [['TelaPartida', 0.7, 1], ['Partida', 1, 1, 50, 0], ['JanelaPrincipal', 1, 1, 60, 0], ['Opcoes', 0.8, 0]] },
    nota: 'TelaComFundo \u00e9 abstrata: cada tela s\u00f3 diz o seu fundo (caminhoDoFundo(), virtual pura, DP12).\n' +
          'Heran\u00e7a em tr\u00eas n\u00edveis: TelaMenu -> TelaComFundo -> QWidget. A TelaPartida est\u00e1 detalhada no diagrama 10.\n' +
          'As telas guardam s\u00f3 ponteiros para a Partida e chamam seus m\u00e9todos p\u00fablicos (DP11).' });

  criaDiagrama('10. Componentes da interface', {
    linhas: [ { nomes: ['TelaMenu', 'TelaPartida', 'TelaMulligan'], ancora: ['TelaPartida', 'BalaoDeFala'] },
              { nomes: ['DialogoManual', 'RotuloClicavel', 'BalaoDeValor', 'BalaoDeFala', 'WidgetCarta', 'EventoBatalha'] },
              { segs: [ { nomes: ['QDialog'], ancora: ['QDialog', 'DialogoManual'] },
                        { nomes: ['QLabel'], ancora: ['QLabel', 'RotuloClicavel', 0.5, 1.0, 0] },
                        { nomes: ['QWidget'], ancora: ['QWidget', 'BalaoDeFala'] },
                        { nomes: ['QFrame'], ancora: ['QFrame', 'WidgetCarta', 0.5, 0.3] },
                        { nomes: ['Carta'], ancora: ['Carta', 'WidgetCarta', 0.5, 1.0, -35] } ] } ],
    ordemX: [1, 0, 2], grupos: ['I'], gx: 70, gy: 160,
    compactas: ['TelaMenu', 'TelaMulligan', 'EventoBatalha', 'QDialog', 'QLabel', 'QWidget', 'QFrame', 'Carta'],
    dobras: { 'TelaPartida-Carta': [['TelaPartida', 1, 0.9], ['WidgetCarta', 1, 0, 35, -30], ['WidgetCarta', 1, 1, 35, 0], ['Carta', 0.5, 0]] },
    nota: 'Widgets seguem a posse por parent do Qt (QObject), separada do new/delete do modelo.\n' +
          'O BalaoDeValor apaga a si mesmo no fim da anima\u00e7\u00e3o (deleteLater). Sinais e slots nomeados, sem lambdas.' });

  TM.endTransaction();
  print('OK: ' + CLASSES.length + ' classes, ' + ENUMS.length + ' enums, ' + RELACOES.length + ' relacoes.');
} catch (ex) {
  TM.abortTransaction();
  print('ERRO (transacao desfeita): ' + ex);
}
print('Avisos: ' + avisos.length);
for (var w = 0; w < avisos.length; w++) print('  ' + avisos[w]);
