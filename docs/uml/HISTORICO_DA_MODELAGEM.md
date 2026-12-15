# MITOMAGIA — Histórico da modelagem

Este arquivo guarda **o que mudou na modelagem e por quê**, etapa por etapa. A [Modelagem UML](../MODELAGEM_UML.md) descreve só o estado atual; aqui fica a história, para quem quiser entender como o projeto chegou até ele.

A modelagem original é de 28/11/2026. Cada linha abaixo é um desvio feito durante a implementação e aprovado pelo autor. Os relatórios de cada etapa, com os detalhes, estão em [`docs/relatorios/`](../relatorios/LEIAME.md).

## v1 (Etapas 1 a 4 do desenvolvimento)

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

## v1.1

| Etapa | Classe | Mudança | Justificativa |
| --- | --- | --- | --- |
| A | Heroi, Criatura, Alvo | `receberDano(int)` passa a devolver `int`: o dano efetivo (o que saiu do escudo e da vida). A Proteção devolve 0, e o dano além da vida restante não conta | O "dano causado" da tela de resultado (RF14) somava o valor nominal. Cada objeto sabe quanto perdeu de fato (encapsulamento); quem causa o dano só soma o que recebeu de volta |
| A | Criatura | `atacar(Criatura& defensor, int& danoSofrido): int` e `atacar(Heroi&): int`. As duas devolvem o dano efetivo causado; no combate entre criaturas, o dano do contra-ataque volta pelo parâmetro por referência | O dano mútuo tem dois valores (causado e sofrido). Um parâmetro por referência evita criar uma classe só para isso. A sobrecarga continua: os parâmetros mudam |
| A | Jogador | `+precisaRefazerDeck(): bool` (consulta const), usada por `comprarCarta()` e pela Partida | O Jogador não conhece o log. A Partida pergunta antes da compra e registra "embaralha o descarte, que vira o novo deck"; a regra (RN31) continua num lugar só |
| A | Partida | `−nomeComDono(const Criatura&, const Jogador&): string`. O log do ataque e da morte mostra o dono: "Hoplita Estagiário (Você) ataca Hoplita Estagiário (IA)", "… (IA) morre" | Com nomes iguais nos dois lados, o log não dizia de quem era cada criatura. "Morre" não tem marca de gênero, ao contrário de "é destruída" |
| A | (novo) `textoDracmas` | Função livre em `Tesouro.h` | Singular e plural ("1 Dracma") em um lugar só, para o modelo e a interface |
| C | (nova) TelaRegras | Tela "Como jogar" no QStackedWidget, aberta pelo novo sinal `TelaMenu::regrasPedido()`; a JanelaPrincipal é dona dela, como das outras telas | Item "Tela de Regras" do backlog. O texto é fixo (seção 5 do documento); os números das classes são lidos do Catalogo, para não repetir o `herois.txt` (DP03) |
| C | Opcoes | `−relogioLigado: bool` (padrão ligado), com `+getRelogioLigado()` e `+setRelogioLigado(bool)`, gravado como `relogioLigado;1` ou `;0`. Um `opcoes.txt` antigo, sem a chave, mantém o padrão | Item "Tela de Opções completa" do backlog. O Opcoes continua sendo o único lugar das preferências |
| C | TelaPartida | Caixa "Relógio de 60 s por turno" na aba Opções e o slot `relogioAlterado(bool)`. Desligado, o timerTurno não corre e o centro mostra "sem limite de tempo"; religado, o turno atual ganha 60 s novos | O relógio sempre foi da interface (timerTurno); a opção só decide se ele corre |
| C | Estilo | `identidadeDaClasse(ClasseHeroi)` saiu do `TelaSelecaoHeroi.cpp` para o `Estilo.h` | A seleção de herói e a Tela de Regras usam o mesmo texto, sem repetição |

## v1.2

| Etapa | Classe | Mudança | Justificativa |
| --- | --- | --- | --- |
| 1 | — | Nenhuma classe mudou (ícone, versão e executável sem console) | — |
| 2 | (nova) `TelaComFundo` | Classe abstrata `TelaComFundo : QWidget`: `+TelaComFundo(parent: QWidget* = nullptr)`, `#caminhoDoFundo(): QString {abstract}`, `«virtual» #opacidadeDoVeu(): int` (padrão 0), `«override» #paintEvent`, `«override» #resizeEvent`, `-original: QPixmap`, `-escalada: QPixmap`, `-fundoProcurado: bool`, `-carregarFundo()`, `-escalarFundo()` | Fundo comum das 7 telas num lugar só (DP12). A imagem é lida no primeiro desenho, nunca no construtor |
| 2 | As 7 telas | Classe mãe `QWidget` → `TelaComFundo`. Menu, Seleção de herói, Histórico, Regras e Resultado sobrescrevem `caminhoDoFundo()` (Olimpo) e `opacidadeDoVeu()`; Mulligan e Partida sobrescrevem só `caminhoDoFundo()` (mesa) | Cada tela só diz o seu fundo |
| 2 | `TelaPartida` | `-criarQuadro(fileira: QHBoxLayout*, alturaMinima: int, comPainel: bool): QWidget*` (o parâmetro era `comFundo`) | Agora `true` é o painel escuro da mão; `false`, as fileiras sobre o mármore |
| 2 | `Estilo` (funções livres) | `enum class PapelDaFonte { Titulo, Subtitulo, Destaque, Texto, TextoNegrito }`, `fonteDoPapel`, `estiloDaFonte`, `novoPainel`, `retratoComMoldura`; `estiloDoHeroi` ganhou o parâmetro padrão `fonte`; constantes das famílias, dos fundos e do véu | Fontes, painéis e moldura dos retratos num lugar só |
| 2 | `main.cpp` (funções livres) | `registrarFonte(caminho: const char*, familiaEsperada: const char*)`, `registrarFontes(aplicacao: QApplication&)` | Registra as fontes antes de abrir a janela |
| 3 | `Partida` | `+executarAcaoAutomatica(): bool`; a tela não chama mais o `Jogador` | A tela só conversa com a `Partida`; a chamada polimórfica `executarProximaAcao` passou para dentro do modelo (DP05) |
| 3 | `Partida` | `+causarDano(autor: Jogador&, alvo: const Alvo&, dano: int): int`, `+curar(alvo: const Alvo&, quantidade: int): int`, `+aplicarBuff(criatura: Criatura&, bonus: const Atributos&): void`, `-registrarDano(...)`, `-pertenceA(...)` | Único caminho para mudar vida, escudo e bônus (DP13). O "dano causado" passou a somar só o dano no adversário (antes, o dano em si mesmo também contava) |
| 3 | `Partida` | `-eventos: vector<EventoBatalha>` e `+consumirEventos(): vector<EventoBatalha>` | A tela busca os eventos depois de cada ação |
| 3 | (nova) `EventoBatalha` e `enum class TipoEventoBatalha` | Classe de valor com dois construtores (número ou bônus), getters e `texto()`; `paraTexto(TipoEventoBatalha)` | Os balões de dano, cura, bônus e Proteção perdida |
| 3 | `Alvo` | `+vidaAtual(): int`, `+escudoAtual(): int`, `+estaProtegido(): bool` | Ler o estado antes e depois do golpe |
| 3 | DP07 | O `Alvo` passa a ser guardado dentro do `EventoBatalha` | Ajuste registrado com alternativas no relatório da Etapa 3 |
| 3 | `Efeito` | Saiu `-vidaDoAlvo(alvoEscolhido: const Alvo&): int` | A cura usa o valor devolvido por `Partida::curar` |
| 3 | `Feitico` | `precisaDeAlvo()` → `precisaDeAlvoAoJogar()` | O nome igual escondia o `Carta::precisaDeAlvo(Gatilho)` da mãe (ocultação de nome) |
| 3 | (novas) `BalaoDeValor`, `BalaoDeFala`, `RotuloClicavel`, `DialogoManual` | Classes da interface que herdam de `QLabel`, `QWidget`, `QLabel` e `QDialog` | Balões de batalha e os easter eggs (Manual, relógio do Cronos) |
| 3 | `TelaMenu`, `TelaResultado`, `TelaPartida` | Slot `abrirManual()`; `-fraseEspecial: QLabel*`; `rotuloTempo` virou `RotuloClicavel*`, `-falaDoCronos: BalaoDeFala*`, `-cartasAntes`, `-posicoesAntes`, slot `relogioClicado()`, `guardarPosicoes()`, `mostrarEventos()`, `posicaoDoAlvo()`, `apagarBaloes()` | Balões sobre as cartas e easter eggs |
| 3 | `Estilo` | `corDoEvento(tipo: TipoEventoBatalha): QColor` | Cor dos balões e da legenda |
| 4 | `Catalogo` | `-TAMANHO_DECK: int = 20` (nova); `-CARTAS_NEUTRAS_POR_DECK` passou de 5 para 10 e `-CARTAS_DA_CLASSE_POR_DECK`, de 5 para `TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK` | Deck de 20 cartas (RN02). As 20 cartas novas são só dados: nenhuma classe nova (DP03 e DP08) |
| 5 | `Historico` | `+podeGravar(caminho: const string&): bool` (const) | Saber se a pasta permite gravar antes da primeira partida. A persistência só responde; quem avisa é a janela |
| 5 | `JanelaPrincipal` | `+conferirGravacao(): void`, chamada pelo `main.cpp`; `-avisarSemGravacao(): void`; `-avisouSemGravacao: bool` | Um aviso por execução, com a solução. Antes, as opções falhavam em silêncio e o histórico só avisava no fim de cada partida |

## v1.2 — suporte ao Linux

| Etapa | Classe | Mudança | Justificativa |
| --- | --- | --- | --- |
| Linux | `main.cpp` (funções livres) | `definirPastaDeTrabalho(): bool` substitui a chamada direta a `QDir::setCurrent`; `usarPastaDoUsuario(pastaExecutavel: const QString&): bool`, só no Linux | Instalado pelo `.deb`, o executável fica em `/usr/bin`, sem `dados/` ao lado e sem permissão de gravar. O jogo passa a trabalhar em `~/.local/share/mitomagia`, com `dados/` ligado a `/usr/share/mitomagia/dados`. No Windows e nas cópias portáteis nada muda. Nenhuma classe mudou |

## Correções na reestruturação da v1.2

Ao reestruturar este documento (v1.2, Etapa 6), a modelagem foi conferida contra o código, e estes erros da versão anterior foram corrigidos:

| O que estava | O que ficou | Por quê |
| --- | --- | --- |
| Dependência `Heroi` ⇢ `Alvo` | Removida; entraram as associações `Alvo` → `Criatura` (0..1) e `Alvo` → `Heroi` (0..1) | O `Heroi` não recebe `Alvo`; quem aponta é o `Alvo` |
| `Catalogo` ◆ `Carta` com multiplicidade `20` | `0..*` | O número de cartas vem do arquivo |
| Faltava `Catalogo` ◆ `Heroi` | Incluída (`0..*`) | O `Catalogo` guarda `vector<Heroi>` |
| Faltava `Efeito` ◆ `Atributos` | Incluída (`bonus`) | O `Efeito` guarda o bônus por valor |
| `TelaPartida` ⇢ `Jogador` («executarProximaAcao») | Removida; `Jogador` ⇢ `Partida` e a seção 3.2 explicam a chamada | Desde a Etapa 3 a tela chama `Partida::executarAcaoAutomatica()` |
| Faltava `TelaPartida` — `Carta` (`cartasAntes`) | Incluída (associação, `0..*`) | A tela guarda ponteiros para as cartas, sem posse, para posicionar os balões |
| Os três `operator<<` não apareciam na lista de funções livres | Incluídos na seção 5.3 | São funções fora das classes |
| As telas herdavam de `QWidget` | Herdam de `TelaComFundo` | Etapa 2 |
| Getters simples omitidos do dicionário | Todas as fichas listam todos os membros públicos; os diagramas continuam sem os getters simples | Conferência completa contra o código |
| 7 diagramas, alguns com muitas classes | 10 diagramas menores, cada um com um assunto | Leitura por quem está começando em POO |
| 21 classes de modelo e persistência, 9 de interface, 8 enumerações | 22, 14 e 12 (9 do modelo e 3 da interface) | Classes das Etapas 2 e 3 |

## Regras interpretadas na implementação

Onde o Documento de Projeto não fixava o detalhe, o código seguiu uma interpretação. Como são regras do jogo, e não de classes, a lista fica na [seção 5.9 do Documento de Projeto](../DOCUMENTO_DE_PROJETO.md#59-regras-interpretadas).
