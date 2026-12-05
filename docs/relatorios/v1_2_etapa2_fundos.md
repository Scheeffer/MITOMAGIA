# v1.2 · Etapa 2 — `TelaComFundo` e os fundos

| | |
| --- | --- |
| Data | 05/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 2 |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 7; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 05/12/2026, sem ajustes |

## 1. Objetivo

- Os menus mostram uma vista do Monte Olimpo.
- A mulligan e a partida acontecem sobre uma mesa de mármore branco, com o centro livre para as cartas.
- Todo texto continua legível.
- As 7 telas usam as fontes novas (Cinzel e Nunito).
- Os retratos dos heróis ganham a moldura dourada dupla.

## 2. O que foi feito

### 2.1 A classe abstrata `TelaComFundo`

Arquivos novos: [`src/interface/TelaComFundo.h`](../../src/interface/TelaComFundo.h) e [`TelaComFundo.cpp`](../../src/interface/TelaComFundo.cpp). O topo do `.h` tem o bloco para iniciantes, com o papel da classe e os conceitos de POO.

- `class TelaComFundo : public QWidget`, com:
  - `protected: virtual QString caminhoDoFundo() const = 0;`, o método virtual puro ([TelaComFundo.h:39](../../src/interface/TelaComFundo.h#L39));
  - `protected: virtual int opacidadeDoVeu() const;`, que devolve 0 por padrão ([TelaComFundo.h:42](../../src/interface/TelaComFundo.h#L42), corpo em [TelaComFundo.cpp:34](../../src/interface/TelaComFundo.cpp#L34));
  - `paintEvent` e `resizeEvent` sobrescritos (`override`).
- **Carregamento tardio:** a imagem é lida no primeiro `resizeEvent` ou `paintEvent`, nunca no construtor. O comentário em [TelaComFundo.cpp:18](../../src/interface/TelaComFundo.cpp#L18) explica a regra da chamada virtual no construtor (seção 5).
- **Escala "cobrir"** ([TelaComFundo.cpp:84](../../src/interface/TelaComFundo.cpp#L84)):
  - `scaled(..., Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation)`, e o excesso é cortado igualmente dos dois lados (`copy` centralizado);
  - a imagem escalada fica em `escalada` e só é refeita quando o tamanho em pixels muda;
  - o cálculo usa `devicePixelRatioF()`, para ficar nítido com escala de 125% ou 150% no Windows.
- **Sem imagem:** a tela pinta `#1d2333`, a cor da v1.1, e avisa uma vez no console: `[aviso] fundo :/arte/fundos/olimpo.jpg ausente ou invalido: a tela usa a cor solida`. O aviso sai uma vez **por tela**, e não uma vez por arquivo: avisar uma vez só exigiria um contador compartilhado entre as telas, ou seja, `static`, que é proibido (seção 4).
- **As 7 telas herdam de `TelaComFundo`:**
  - `TelaMenu`, `TelaSelecaoHeroi`, `TelaHistorico`, `TelaRegras` e `TelaResultado` sobrescrevem `caminhoDoFundo()` (Olimpo) e `opacidadeDoVeu()` (véu leve);
  - `TelaMulligan` e `TelaPartida` sobrescrevem só `caminhoDoFundo()` (mesa) e ficam com o véu 0 herdado.
- `TelaPartida::mousePressEvent` e `keyPressEvent` passam o evento à classe base direta (`TelaComFundo::...`), e não mais a `QWidget::...`.

### 2.2 Legibilidade: véus e painéis

**Véus:**
- Olimpo: `VEU_OLIMPO = 60`, de 0 a 255, cerca de 24% de preto ([Estilo.h:44](../../src/interface/Estilo.h#L44)). Esquenta pouco a imagem e destaca o painel.
- Mesa: véu 0. O mármore fica branco.

**Painel escuro**, a função `novoPainel()` do `Estilo`:
- é um `QFrame` com o nome de objeto `painel`, pintado pela regra `QFrame#painel` da folha de estilo global;
- as constantes ficam no `Estilo.cpp`:
  - `COR_PAINEL = "#121622"` com `OPACIDADE_PAINEL = 215` (cerca de 84%);
  - borda de 1 px `COR_BORDA_PAINEL = "#c9a13b"` com `OPACIDADE_BORDA_PAINEL = 110`;
  - `RAIO_PAINEL = 12`.

| Tela | Fundo | Onde ficam os painéis | O que fica direto sobre o fundo |
| --- | --- | --- | --- |
| Menu | Olimpo, véu 60 | Um painel central: título, subtítulo e os 4 botões | Nada |
| Seleção de herói | Olimpo, véu 60 | Um painel central: título, dica, cabeçalhos e estilos das classes, 9 botões de herói e Voltar | Nada |
| Histórico | Olimpo, véu 60 | Um painel com margem de 36 px para o Olimpo aparecer em volta: título, resumo, títulos das tabelas, as duas tabelas e Voltar | Nada |
| Regras | Olimpo, véu 60 | Um painel na largura da tela: título, subtítulo, os 6 blocos (opacos, como antes) e Voltar | Nada |
| Resultado | Olimpo, véu 60 | Um painel central: Vitória/Derrota, confronto, resumo e Voltar ao menu | Nada |
| Mulligan | Mesa, sem véu | Painel de cima (título, confronto e quem começa) e painel de baixo (instrução e Confirmar) | As 3 cartas, que têm moldura própria |
| Partida | Mesa, sem véu | Painel lateral (abas Log e Opções; a área das abas ficou opaca, `#262d40`, como a lista do Log); barra da IA (herói, Dracmas, versos); centro (turno, relógio, mensagem, Encerrar turno); barra do jogador (herói, poder, Dracmas); mão | As duas fileiras de criaturas |

**Na partida:**
- O antigo quadro `#262d40` das fileiras de criaturas saiu: o mármore aparece entre as cartas.
- Os painéis das barras e da mão ficam na altura do conteúdo (`QSizePolicy::Maximum`). Com a janela maior, quem cresce são as mesas. Sem isso, maximizada, o centro virava um bloco escuro de 160 px.
- A margem vertical dos painéis das barras é de 2 px (`MARGEM_PAINEL_VERTICAL`), para não aumentar muito a altura mínima da janela (seção 4).

Os únicos textos claros fora de painel são os das próprias cartas, que têm fundo opaco. A caixa "Desistir" é um diálogo com fundo próprio.

### 2.3 Imagens e script

- [`recursos/arte/preparar_arte.ps1`](../../recursos/arte/preparar_arte.ps1) ganhou a função `Converter-Fundo`:
  - mantém a proporção, sem corte (o jogo corta na tela);
  - reduz só se passar de 1920 px de largura;
  - grava em JPG, baixando a qualidade de 90 até 60 até o arquivo ficar abaixo de 500 KB;
  - aceita `-Somente olimpo,mesa`.
- **Resultado:** `recursos/arte/fundos/olimpo.jpg`, com 1376×768 e 230 KB, e `mesa.jpg`, com 1376×768 e 152 KB, os dois com qualidade 90.
- **Correção de um defeito anterior:** chamado com `-File`, o PowerShell 5.1 entrega `-Somente N1,Zeus` como um texto só, e o script não convertia nada, sem avisar. Agora o script separa o texto nas vírgulas. Assim, as duas formas documentadas no `LEIAME.md` funcionam.
- [`recursos/recursos.qrc`](../../recursos/recursos.qrc) ganhou `arte/fundos` e as 5 fontes. As licenças OFL não entram no executável.
- **Documentação:**
  - [`recursos/arte/LEIAME.md`](../../recursos/arte/LEIAME.md): coluna "Fundos" na tabela de formato, regra da escala "cobrir", aviso de que a moldura dos retratos é desenhada pelo jogo, passo do script e seção "Fundos (2)";
  - [`CREDITOS.md`](../../recursos/arte/CREDITOS.md): seção "Fundos" (Gemini Nano Banana 2, 05/12/2026) e o apontador para os créditos das fontes.

### 2.4 Fontes "Olimpo clássico"

- **Registro:** em [`src/main.cpp`](../../src/main.cpp), `registrarFontes()` (linha 72) chama `QFontDatabase::addApplicationFont` para os 5 TTF do `.qrc`, antes de criar a `JanelaPrincipal`. Em seguida, `QApplication::setFont` passa a usar a Nunito, no tamanho padrão do sistema.
- **Conferência da família:** `registrarFonte()` (linha 57) compara a família devolvida com a constante do `Estilo.h` e avisa se for diferente. Se o arquivo não carregar, avisa uma vez, e o Qt usa a fonte do sistema.
- **Nomes devolvidos:** "Cinzel" para a Regular e a Bold, "Cinzel" e "Cinzel Black" para a Black (o arquivo traz os dois nomes), e "Nunito" para a Regular e a Bold. Viraram as constantes `FAMILIA_TITULOS = "Cinzel"`, `FAMILIA_DESTAQUE = "Cinzel Black"` e `FAMILIA_TEXTO = "Nunito"` ([Estilo.h:25](../../src/interface/Estilo.h#L25)). Nenhum aviso de família nas execuções.
- **Papel do texto:** `enum class PapelDaFonte { Titulo, Subtitulo, Destaque, Texto, TextoNegrito }` e duas funções:
  - `fonteDoPapel(papel, pixels)` devolve uma `QFont`, para o `WidgetCarta`;
  - `estiloDaFonte(papel, pixels)` devolve o trecho de folha de estilo, para os rótulos.

  Assim a família e o peso de cada papel ficam num lugar só.

| Papel | Fonte | Onde |
| --- | --- | --- |
| `Titulo` | Cinzel Bold | Título do menu, cabeçalhos das 7 telas, cabeçalhos das classes, títulos das tabelas e dos blocos de regras, abas Log e Opções, "Turno N — sua vez" |
| `Subtitulo` | Cinzel Regular | Subtítulos do menu e das regras |
| `Destaque` | Cinzel Black | Nome e custo na carta, ataque e vida, verso, texto dos botões de herói na partida (nome, vida e escudo) e relógio |
| `Texto` e `TextoNegrito` | Nunito Regular e Bold | Fonte padrão: botões, botões de herói na seleção, efeitos das cartas, regras, log, tabelas e mensagens |

- O `WidgetCarta` não usa mais `font()`. A função auxiliar `fonteProporcional` recebe o papel e monta a fonte com `fonteDoPapel`.
- O texto dos botões do menu passou para 16 px, porque a 9 pt a Nunito ficava pequena nos botões de 48 px de altura.
- **Créditos:** novo [`recursos/fontes/LEIAME.md`](../../recursos/fontes/LEIAME.md), com nome, autores, licença SIL OFL 1.1, origem (Google Fonts e os repositórios oficiais NDISCOVER/Cinzel e googlefonts/nunito) e a tabela de onde cada fonte aparece.

### 2.5 Nomes longos e textos que não cabiam

A Cinzel é bem mais larga que a fonte antiga. A função auxiliar `tamanhoQueCabe` ([WidgetCarta.cpp:78](../../src/interface/WidgetCarta.cpp#L78)) procura o maior tamanho, do proporcional até um mínimo, em que o texto cabe inteiro na área, quebrando entre palavras. Ela é usada em quatro lugares:

| Onde | Mínimo | Se não couber nem no mínimo |
| --- | --- | --- |
| Nome no topo da carta | 9 px (`FONTE_MINIMA_NOME`) | Uma linha com "..."; o nome inteiro já estava na dica (`atualizarDica`) |
| Nome no lugar da arte (placeholder) | 8 px | Desenha no mínimo; o que sobrar é cortado pela faixa (o nome está no topo e na dica) |
| Efeito no pergaminho | 8 px | Desenha no mínimo |
| "MITO MAGIA" no verso | 8 px | Não escreve: o verso de 34 px da mão da IA fica só com a moldura |

No nome, a faixa do topo só tem altura para uma ou duas linhas, então a regra já é "uma linha; se não der, duas; se não der, reticências".

**Teste com as 20 cartas novas do anexo** (que só entram na Etapa 4):
- Montei um programa à parte, fora do repositório, que desenha o próprio `WidgetCarta` com os 20 nomes, nos três tamanhos do jogo: mão (100×150), mesa (100×135) e mulligan (180×270).
- **Mulligan:** os 20 nomes aparecem inteiros, em uma ou duas linhas. "Sandálias Aladas de Segunda Mão" e "Atalanta, Treinadora de Corrida" ficam em duas linhas, perto do mínimo.
- **Mão e mesa (100 px):** quase todos os nomes terminam em "...", com o nome inteiro na dica. Na v1.1 já era assim com os nomes antigos ("Hoplita Est...").
- **Efeito do Ciclope Ferreiro** ("Ao entrar em campo: +2 de ataque em uma criatura aliada"): antes passava do pergaminho na carta de 100 px; agora cabe em 3 linhas.

### 2.6 Moldura dos retratos

- `QPixmap retratoComMoldura(const QString& caminho, int lado)` no `Estilo` ([Estilo.cpp:178](../../src/interface/Estilo.cpp#L178)) desenha com `QPainter` e antialiasing:
  - a arte, reduzida com qualidade e recortada nos cantos arredondados;
  - por fora, a linha escura de 2 px;
  - por dentro, o fio dourado (`#e0b84f`) de `lado × 0,025`: 1,2 px a 48 px e 1,8 px a 72 px.
- **Nitidez:** o pixmap é criado com a maior escala entre os monitores (`qGuiApp->devicePixelRatio()`) e marcado com `setDevicePixelRatio`.
- **Onde é usada:** `TelaPartida::definirArteDoHeroi` (48 px) e `TelaSelecaoHeroi::criarBotaoHeroi` (72 px).
- **Herói sem arte:** a função devolve um pixmap nulo, e o botão fica sem ícone, como antes.
- **Destaque de alvo:** a borda `COR_BORDA_ALVO` continua no botão, sem mudança.

**Largura dos botões de herói.** Medi o texto com `QFontMetrics`:
- **Partida:** a linha "Vida 20/20   Escudo 15" em Cinzel Black 13 px tem 157 px, e o botão de 230 px deixava cerca de 150 px. A largura passou para 250 px.
- **Seleção:** a linha "Poder: 5 de dano (custa 5 Dracmas)" em Nunito Bold 13 px tem 220 px. No botão de 300 px ela era cortada sem reticências, e a 12 px ainda passava. A largura passou para 340 px.

Os elementos continuam na mesma disposição; só a largura mudou.

### 2.7 Arquivos

- **Novos:**
  - `src/interface/TelaComFundo.h` e `.cpp`;
  - `recursos/arte/fundos/olimpo.jpg` e `mesa.jpg`;
  - `recursos/fontes/` (5 TTF, 2 licenças OFL e `LEIAME.md`);
  - este relatório.
- **Alterados:**
  - código: `src/main.cpp`, `src/interface/Estilo.h/.cpp`, `WidgetCarta.cpp`, as 7 telas (`.h` e `.cpp`);
  - build e recursos: `CMakeLists.txt` (fontes da `TelaComFundo` e o comentário do `.qrc`), `recursos/recursos.qrc`, `recursos/arte/preparar_arte.ps1`;
  - documentação: `recursos/arte/LEIAME.md`, `recursos/arte/CREDITOS.md`, `docs/relatorios/LEIAME.md` e `docs/STATUS_E_ROADMAP.md` (linha da Etapa 2).

## 3. Como testar na interface

1. **Abra o Qt Creator** com o kit Debug2 e rode o jogo (Ctrl+R).
2. **Menu, Regras, Histórico e Resultado:**
   - Olimpo ao fundo, com véu leve, e painel escuro no centro;
   - título em Cinzel;
   - botões e textos em Nunito.
3. **Jogar → seleção de herói:**
   - retratos com a moldura dourada;
   - a linha do poder inteira, até "(custa 5 Dracmas)".
4. **Escolha um herói → mulligan:**
   - mesa de mármore;
   - textos em dois painéis;
   - cartas sobre o mármore, com o nome em Cinzel Black em duas linhas quando preciso.
5. **Confirmar → partida:**
   - log, barras, centro e mão em painéis;
   - as fileiras de criaturas no mármore;
   - o herói mostra "Vida 30/30   Escudo 10" inteiro;
   - passe o mouse numa carta com o nome em "..." para ver o nome inteiro na dica.
6. **Janela:**
   - maximize, restaure e arraste a borda em qualquer tela: o fundo cobre a tela sem distorcer e sem travar;
   - na partida maximizada, só as mesas crescem.
7. **Sem os JPG (opcional):**
   - tire os dois arquivos de `recursos/arte/fundos/`, rode o CMake (Compilar → Executar CMake) e compile;
   - as telas ficam com a cor sólida da v1.1, e a Saída da aplicação mostra um aviso por tela;
   - depois devolva os arquivos e rode o CMake de novo.

## 4. Build e testes

| Configuração | Build | Testes | `MITOMAGIA.exe` |
| --- | --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 161 verificações, 0 falhas | 18,9 MB (16 MB na Etapa 1) |
| Release | 0 erros, 0 avisos | 161 verificações, 0 falhas | 6,5 MB (5,4 MB na Etapa 1): as 5 fontes somam 457 KB e os 2 fundos, 382 KB |

**Conferido na interface**, com capturas de janela (`PrintWindow`) e acionando os botões pela automação de interface do Windows:

| Item | Resultado |
| --- | --- |
| 7 telas com o fundo certo | Ok: Olimpo nas 5 dos menus, mesa na mulligan e na partida |
| Maximizar, restaurar, 1144×900 e 1700×727 | Ok: o fundo cobre a tela e corta as sobras dos dois lados, sem distorcer |
| Sem os JPG | Ok: cor sólida `#1d2333` e 5 avisos (um por tela visitada) |
| Fontes | Ok nas 7 telas e no `WidgetCarta`; nenhum aviso de fonte |
| Moldura a 48 e 72 px | Ok, nítida (conferida ampliada 5 a 6 vezes) |
| Release sem console, com a aba Opções e a tela de resultado | Ok |
| `historico.txt` e `opcoes.txt` | Os do Debug2 continuam iguais (md5). No Release, a partida do teste criou um `historico.txt`, que apaguei |

**Tamanho mínimo da janela.** Mudou de 966×685 (layout da v1.1, medido no commit `c824044`) para 1144×703:
- a largura vem da seleção de herói, com os botões de 340 px;
- a altura vem dos painéis da partida.

Ainda cabe num notebook 1366×768 com a barra de tarefas, que deixa uma área útil de cerca de 1366×720.

### Revisão de código (`engineering:code-review`)

**Nenhum problema crítico.** Nenhum recurso proibido: busquei `auto`, `static`, lambdas, `<algorithm>`, `try`/`catch`, `dynamic_cast` e `friend` no diff. Comentários, constantes e posse dos widgets (pai do Qt) seguem o padrão do projeto.

| # | Arquivo | Achado | O que fiz |
| --- | --- | --- | --- |
| 1 | `TelaComFundo.cpp` | O comentário dizia que a chamada virtual pura no construtor "abortaria". O correto é "comportamento indefinido; com o GCC costuma parar com *pure virtual method called*" | Corrigido |
| 2 | `WidgetCarta.cpp` | `tamanhoQueCabe` mede o texto a cada pintura (até cerca de 10 medidas por texto). Nas medições não houve demora perceptível. Guardar o tamanho exigiria mais estado no widget | Mantido, registrado |
| 3 | `TelaComFundo.cpp` | O aviso de fundo ausente sai uma vez por tela, e não uma vez por arquivo | Mantido: a alternativa exigiria `static` (seção 2.1) |
| 4 | `preparar_arte.ps1` | Os `EncoderParameter` das tentativas de qualidade anteriores à última não recebem `Dispose` | Mantido: o script roda e sai, e o coletor do .NET libera |

## 5. O que a `TelaComFundo` mostra de POO

- **Hierarquia em três níveis:** `QWidget → TelaComFundo → TelaMenu`.
  - A `TelaMenu` não sabe desenhar fundo: herda isso da `TelaComFundo`, que por sua vez herda do `QWidget` tudo o que é ser um widget (layout, eventos, `show()`).
  - O `QStackedWidget` da `JanelaPrincipal` continua guardando as telas como `QWidget*` e não precisou mudar nada.
- **Virtual puro × virtual com padrão:**
  - `caminhoDoFundo() const = 0` não tem corpo. Por isso a `TelaComFundo` é **abstrata** (não dá para escrever `new TelaComFundo`), e cada tela concreta é obrigada a dizer o seu fundo. Se esquecer, o compilador recusa.
  - `opacidadeDoVeu()` tem corpo (devolve 0): é um comportamento padrão que a filha **pode** trocar. As 5 telas do Olimpo sobrescrevem; a `TelaMulligan` e a `TelaPartida` ficam com o padrão.
  - É a diferença entre "toda filha precisa responder" e "a filha responde se quiser".
- **Polimorfismo pelos eventos do Qt:** o Qt chama `paintEvent` e `resizeEvent` por um ponteiro de `QWidget`. A versão executada é a da `TelaComFundo`, que por sua vez chama `caminhoDoFundo()` e `opacidadeDoVeu()`, e chega à versão da tela concreta.
- **Chamada virtual no construtor:**
  - enquanto o construtor da `TelaComFundo` roda, a parte `TelaMenu` do objeto ainda não existe, e o objeto se comporta como uma `TelaComFundo`;
  - uma chamada a `caminhoDoFundo()` ali não chegaria à versão da `TelaMenu`; como o método é virtual puro, seria comportamento indefinido;
  - por isso a imagem só é lida no primeiro `resizeEvent` ou `paintEvent`, quando o objeto já está completo.

## 6. Desvios da UML e pendências

### Desvios da UML (para a Etapa 6)

| Classe | Membro | Assinatura exata | Tipo | Motivo |
| --- | --- | --- | --- | --- |
| TelaComFundo (nova) | classe | `class TelaComFundo : public QWidget` (abstrata) | novo | Requisito 1 da Etapa 2: fundo comum das 7 telas |
| TelaComFundo | construtor | `+TelaComFundo(QWidget* parent = nullptr)` | novo | Base das telas |
| TelaComFundo | `caminhoDoFundo` | `#virtual caminhoDoFundo() const: QString = 0` | novo | Cada tela diz o seu fundo (virtual pura) |
| TelaComFundo | `opacidadeDoVeu` | `#virtual opacidadeDoVeu() const: int` (padrão 0) | novo | Véu opcional (virtual com padrão) |
| TelaComFundo | `paintEvent`, `resizeEvent` | `#paintEvent(QPaintEvent*) override`, `#resizeEvent(QResizeEvent*) override` | novo | Desenho e escala do fundo |
| TelaComFundo | atributos | `-original: QPixmap`, `-escalada: QPixmap`, `-fundoProcurado: bool` | novo | Imagem original, escalada e carregamento único |
| TelaComFundo | auxiliares | `-carregarFundo(): void`, `-escalarFundo(): void` | novo | Carregamento tardio e escala "cobrir" |
| TelaMenu, TelaSelecaoHeroi, TelaHistorico, TelaRegras, TelaResultado | classe base | `QWidget` → `TelaComFundo` | alterado | Fundo do Olimpo |
| TelaMenu, TelaSelecaoHeroi, TelaHistorico, TelaRegras, TelaResultado | sobrescritas | `#caminhoDoFundo() const: QString override`, `#opacidadeDoVeu() const: int override` | novo | Olimpo com véu `VEU_OLIMPO` |
| TelaMulligan, TelaPartida | classe base | `QWidget` → `TelaComFundo` | alterado | Fundo da mesa |
| TelaMulligan, TelaPartida | sobrescrita | `#caminhoDoFundo() const: QString override` | novo | Mesa, véu padrão 0 |
| TelaPartida | `criarQuadro` | `-criarQuadro(QHBoxLayout* fileira, int alturaMinima, bool comPainel): QWidget*` (antes `comFundo`) | alterado | Mesmos tipos; agora `true` é o painel escuro da mão, e `false`, as fileiras sem painel, sobre o mármore |
| Estilo (funções livres) | `PapelDaFonte` | `enum class PapelDaFonte { Titulo, Subtitulo, Destaque, Texto, TextoNegrito }` | novo | Família e peso de cada papel num lugar só |
| Estilo | `fonteDoPapel` | `fonteDoPapel(PapelDaFonte papel, int pixels): QFont` | novo | Fonte para o `WidgetCarta` (`QPainter`) |
| Estilo | `estiloDaFonte` | `estiloDaFonte(PapelDaFonte papel, int pixels): QString` | novo | A mesma fonte como folha de estilo |
| Estilo | `novoPainel` | `novoPainel(): QFrame*` | novo | Painel escuro semitransparente |
| Estilo | `retratoComMoldura` | `retratoComMoldura(const QString& caminho, int lado): QPixmap` | novo | Moldura dourada dupla (requisito 10) |
| Estilo | `estiloDoHeroi` | `estiloDoHeroi(ClasseHeroi classe, bool destacado, PapelDaFonte fonte = PapelDaFonte::TextoNegrito): QString` | alterado | Parâmetro com valor padrão: Cinzel Black na partida, Nunito Bold na seleção |
| Estilo | constantes | `FAMILIA_TITULOS`, `FAMILIA_DESTAQUE`, `FAMILIA_TEXTO`, `CAMINHO_FUNDO_OLIMPO`, `CAMINHO_FUNDO_MESA`, `VEU_OLIMPO` | novo | Nomes de família, caminhos dos fundos e véu |
| main.cpp (funções livres) | `registrarFonte`, `registrarFontes` | `registrarFonte(const char* caminho, const char* familiaEsperada): void`, `registrarFontes(QApplication& aplicacao): void` | novo | Registro das fontes antes da janela |

Ficaram de fora da tabela as funções auxiliares internas de um `.cpp`, que não aparecem na UML: `fonteProporcional` (mudou a assinatura) e `tamanhoQueCabe` no `WidgetCarta.cpp`, `painelCom` no `TelaPartida.cpp`, `novoTituloDeTabela` no `TelaHistorico.cpp`, e `familiaDoPapel`, `pesoDoPapel` e `corComOpacidade` no `Estilo.cpp`.

### Links do roteiro que ficaram desatualizados

O [`ROTEIRO_APRESENTACAO.md`](../ROTEIRO_APRESENTACAO.md) aponta duas linhas do `TelaPartida.cpp`, que mudaram com esta etapa. A Etapa 6 corrige:

| Link no roteiro | Agora está em |
| --- | --- |
| `TelaPartida.cpp:349` (`executarAcaoIA`) | `TelaPartida.cpp:374` |
| `TelaPartida.cpp:118` (`connect` com slot nomeado) | `TelaPartida.cpp:143` |

Também ficam para a Etapa 6:
- a estrutura de pastas do `CLAUDE.md` e do README, que não cita `recursos/fontes/` nem `recursos/arte/fundos/`;
- a seção 6 da UML, com as classes base das telas.

### Pendências e observações

1. **Pacote (Etapa 5):** a licença OFL pede que a licença acompanhe as fontes distribuídas. O zip da Etapa 5 deve levar `recursos/fontes/OFL_Cinzel.txt` e `OFL_Nunito.txt`. Não mexi no alvo `pacote` agora, porque o resto do pacote é da Etapa 5.
2. **Sem os JPG:** a aparência é a da v1.1 na cor de fundo, mas os painéis e as fontes novas continuam, e as fileiras de criaturas não têm mais o quadro `#262d40`.
3. **Fio dourado no Zeus:** a 48 px, nos heróis Deus (botão dourado), o fio aparece pouco. Nos azuis e marrons ele se destaca. Se quiser mais contraste, o ajuste é na constante `COR_MOLDURA_DOURADA`.
4. **Ainda da Etapa 1:** conferir o ícone no Alt+Tab.
5. **Arquivos do autor fora deste commit:**
   - `docs/prompts/desenvolvimento/03_anexo_cartas_novas.md` (aprovação do anexo) e a parte das 20 cartas de `docs/prompts/imagem/arte_v1_2_gemini.md` são da Etapa 4;
   - o prompt `03_acabamento_v1_2.md`, com o texto novo das Etapas 2 e 3, entra neste commit, por ser a fonte desta etapa.

## 7. Commit sugerido

```
Etapa 2 da v1.2: TelaComFundo, fundos do Olimpo e da mesa, fontes e moldura dos retratos

- TelaComFundo (abstrata): caminhoDoFundo() virtual pura, opacidadeDoVeu()
  virtual com padrão 0, escala "cobrir" carregada só no primeiro
  resize/paint; as 7 telas herdam dela (Olimpo nos menus, mármore na mulligan
  e na partida), com painéis escuros para todo texto sobre o fundo
- Fontes Cinzel e Nunito (SIL OFL 1.1) embutidas e registradas no main.cpp;
  PapelDaFonte, fonteDoPapel e estiloDaFonte no Estilo
- Nomes longos, efeitos e verso encolhem até caber; abaixo do mínimo, o nome
  ganha reticências e fica inteiro na dica
- Moldura dourada dupla nos retratos (retratoComMoldura), nítida com escala
  de tela; botões de herói mais largos para o texto novo
- preparar_arte.ps1 gera os fundos em JPG (até 1920 px, menos de 500 KB) e
  aceita -Somente com vírgulas
```
