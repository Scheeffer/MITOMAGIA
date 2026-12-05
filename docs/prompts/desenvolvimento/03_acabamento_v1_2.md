# Prompt de acabamento — v1.2 do MITOMAGIA (prazo: quarta, 09/12/2026)

> **Como usar:** com o Qt Creator aberto (uma única janela, projeto carregado), abra o Claude Code na pasta do repositório e envie **uma etapa por vez**:
> **"Leia docs/prompts/desenvolvimento/03_acabamento_v1_2.md e execute a Etapa N."**
> Cada etapa termina com um relatório e espera a minha aprovação.

---

## Objetivo

Até **quarta, 09/12**, deixar o jogo pronto para a apresentação de 11/12 e para ser distribuído a qualquer pessoa:

1. **Acabamento visual:** ícone, fundos (Olimpo nos menus, mesa de mármore branco na partida) e balões que mostram dano, cura, bônus e perda de Proteção.
2. **Mais conteúdo:** deck de 20 cartas e 20 cartas novas, com o equilíbrio medido de novo.
3. **Distribuição:** um zip que a pessoa extrai e abre com dois cliques em `MITOMAGIA.exe`, sem instalar nada.
4. **Documentação:** UML e documentos iguais ao código final.

Este prompt cobre as **Etapas 1 a 7**. As Etapas 0 (preparação) e 8 (varredura final do repositório) são feitas pelo autor com o Claude no chat; na Etapa 8 você pode receber prompts curtos de correção.

## Contexto

- Leia o `CLAUDE.md` inteiro. Depois leia:
  - `docs/STATUS_E_ROADMAP.md`: o plano da v1.2, o cronograma e o corte;
  - `docs/relatorios/v1_1_etapaF_fechamento.md` e `docs/relatorios/v1_1_etapaB_equilibrio.md`;
  - `docs/ROTEIRO_APRESENTACAO.md`;
  - as seções 5, 6 e 12 do `docs/DOCUMENTO_DE_PROJETO.md` e o `dados/FORMATO.md`.
- **Ponto de partida:** v1.1 concluída. O build não tem avisos e o `mitomagia_testes` passa com 161 verificações e 0 falhas.
- **Servidor `qtcreator`:** confirme a conexão antes de tudo. Build, execução, testes, busca de símbolos e renomear símbolo passam por ele.
- **Este prompt é o pedido explícito** para os itens do backlog "Deck maior" (só o deck de 20; o de 30 continua no backlog) e para os balões, os fundos e o ícone. Nenhum outro item do backlog está autorizado.
- **Arquivos que o autor (ou o Claude do chat) coloca no repositório entre as etapas.** Não estranhe; eles entram no commit da etapa que os usa:
  - `recursos/icone/mitomagia.ico` (16 a 256 px; de 16 a 32 px a arte é só a carta com o raio) e `recursos/icone/mitomagia.png` (256 px): já estão no repositório;
  - `docs/STATUS_E_ROADMAP.md` atualizado e este prompt;
  - os originais dos fundos, `arte_originais/fundos/olimpo` e `arte_originais/fundos/mesa` (JPG ou PNG, 16:9, fora do git), antes da Etapa 2;
  - as fontes em `recursos/fontes/` (Cinzel Regular, Bold e Black; Nunito Regular e Bold, em TTF estático, com as licenças `OFL_Cinzel.txt` e `OFL_Nunito.txt`), antes da Etapa 2;
  - `docs/prompts/desenvolvimento/03_anexo_cartas_novas.md` (as 20 cartas aprovadas) e as artes novas em `arte_originais/cartas/`, antes da Etapa 4;
  - `docs/uml/rascunho_v1_2/` (rascunho da UML nova), antes da Etapa 6;
  - `docs/prompts/imagem/arte_v1_2_gemini.md`, com os prompts das imagens da v1.2.

## Regras para todas as etapas

- **Uma etapa por pedido.** Ao fim, pare e entregue o relatório no modelo de sempre:
  1. objetivo da etapa e data;
  2. o que foi feito, com os arquivos alterados;
  3. como eu testo na interface;
  4. o resultado do build (Debug, e Release a partir da Etapa 1) e dos testes;
  5. desvios da UML e pendências;
  6. mensagem de commit sugerida.
- Salve o relatório como `docs/relatorios/v1_2_etapaN_<nome>.md` e acrescente uma seção **v1.2** no índice `docs/relatorios/LEIAME.md` **antes** de pedir a aprovação.
- **Commit só quando eu escrever "pode commitar"**, com a mensagem sugerida. **Nunca faça push** nem crie tag.
- **UML nas Etapas 1 a 5:** não edite o `docs/MODELAGEM_UML.md` nem o `docs/uml/gerar_uml_astah.js`. Registre cada desvio no relatório, numa tabela com: classe, membro, assinatura exata, tipo de mudança (novo, alterado, removido) e motivo. A Etapa 6 junta tudo de uma vez. Para um desvio que seja uma decisão de projeto (como o ajuste do DP07 na Etapa 3), use a skill `engineering:architecture` e registre as alternativas e a justificativa.
- **Restrições do `CLAUDE.md` valem em todo código novo**, inclusive na interface. Em especial: sem lambdas (nem em `connect`), sem `static`, sem `auto` para esconder tipos, sem `<algorithm>`, sem `try`/`catch`.
- **Comentários para iniciantes:** o repositório será usado por futuros alunos da disciplina. Toda classe nova tem um bloco no topo explicando o papel dela e o conceito de POO que ela mostra, no estilo dos arquivos existentes.
- **Skills:**
  - `engineering:testing-strategy` antes de implementar as Etapas 3 e 4;
  - `engineering:code-review` no fim de cada etapa, antes do relatório;
  - `engineering:documentation` na Etapa 6.
- **Pergunte em vez de inventar** quando uma regra estiver ambígua ou quando a solução exigir mudar regra do jogo, número de carta antiga ou de herói.
- **Linhas citadas no roteiro:** o `ROTEIRO_APRESENTACAO.md` aponta para `arquivo:linha`. Toda etapa que mexer num arquivo citado anota no relatório quais links ficaram desatualizados; a Etapa 6 corrige todos.

---

### Etapa 1 — Ícone, executável sem console e versão 1.2

**Objetivo:** o jogo tem cara de programa pronto: ícone na janela, na barra de tarefas, no Alt+Tab e no arquivo `MITOMAGIA.exe`; a versão 1.2 aparece nas Propriedades do executável; o build Release abre sem a janela preta de console.

**Contexto:**
- `CMakeLists.txt`: `project(MITOMAGIA VERSION 1.0 LANGUAGES CXX)` e `add_executable(mitomagia src/main.cpp ${FONTES_INTERFACE})`, sem `WIN32_EXECUTABLE`.
- `recursos/recursos.qrc` embute `recursos/arte/`; o ícone está em `recursos/icone/`.
- `src/main.cpp` cria o `QApplication` e a `JanelaPrincipal`.
- O alvo `pacote` copia `$<TARGET_FILE:mitomagia>` e chama o `windeployqt` com o caminho fixo `mitomagia.exe`; `pacote/demo_semente_251.bat` abre `mitomagia.exe`.

**Requisitos:**
1. `project(... VERSION 1.2 ...)`. A versão tem **uma única fonte**: o `project()`. Tudo o que mostra versão (recurso do Windows, título ou texto do jogo, se houver) vem dela.
2. Nome do arquivo de saída: `MITOMAGIA.exe`. O nome do alvo continua `mitomagia`.
3. Ícone da janela: `QApplication::setWindowIcon` com `recursos/icone/mitomagia.png`, embutido pelo `.qrc`.
4. Ícone do `.exe` e dados de versão: um arquivo de recurso do Windows (`.rc`, gerado a partir da versão do `project()`) com o `mitomagia.ico` e um `VERSIONINFO`: nome do produto "MITOMAGIA", descrição "MITOMAGIA — jogo de cartas (projeto de POO, IFSC)", versão 1.2.0 e o autor no copyright. Só no Windows; precisa funcionar com o MinGW (windres).
5. **Release sem console; Debug com console.** Hoje uma linha inválida em `cartas.txt` é avisada no console (`dados/FORMATO.md`). O autor precisa continuar vendo esses avisos quando roda pelo Qt Creator. Escolha a forma, explique no relatório onde os avisos aparecem e atualize o `FORMATO.md`.
6. Atualize o alvo `pacote` e o `.bat` para o nome novo. O resto do pacote fica para a Etapa 5.

**Fora de escopo:** layout, cores e telas; o modelo e a persistência.

**Critério de aceite:**
- Debug e Release compilam sem avisos; 161 verificações passam.
- Na barra de título, na barra de tarefas e no Alt+Tab aparece o ícone novo.
- No Explorer, `MITOMAGIA.exe` mostra o ícone; em Propriedades → Detalhes aparece a versão 1.2.0.
- O Release abre sem console. No Debug, uma linha inválida de teste em `cartas.txt` continua avisada (desfaça a linha depois).
- `cmake --build <build> --target pacote` ainda gera a pasta, e o `.bat` abre o jogo.

**Liberdade:** livre na forma do `.rc` e na separação Debug/Release, desde que funcione no kit MinGW do Qt Creator.

---

### Etapa 2 — `TelaComFundo` e os fundos

**Objetivo:** os menus mostram uma vista do Monte Olimpo e a partida acontece sobre uma mesa de mármore branco, estilo Grécia antiga, com o centro livre para as cartas. Todas as telas usam as fontes novas, e os retratos dos heróis ganham moldura. Todo texto continua legível.

**Contexto:**
- As 7 telas: `TelaMenu`, `TelaSelecaoHeroi`, `TelaHistorico`, `TelaRegras`, `TelaResultado`, `TelaMulligan` e `TelaPartida`, trocadas pelo `QStackedWidget` da `JanelaPrincipal`.
- `src/interface/Estilo.cpp`: a folha de estilo global pinta o fundo de `#1d2333` e **todo `QLabel` com texto claro (`#f3ead7`)**. Sobre o mármore branco, esse texto some.
- Imagens: os originais (JPG ou PNG, como o Gemini baixa) ficam em `arte_originais/fundos/olimpo` e `arte_originais/fundos/mesa`, em 16:9 (o Gemini entrega cerca de 1376×768). No jogo, entram como `recursos/arte/fundos/olimpo.jpg` e `recursos/arte/fundos/mesa.jpg`. A janela tem 1366×768 e pode ser redimensionada.

**Requisitos:**
1. **Classe abstrata `TelaComFundo : public QWidget`** (`src/interface/TelaComFundo.h/.cpp`):
   - `protected: virtual QString caminhoDoFundo() const = 0;`: cada tela diz o seu fundo;
   - `protected: virtual int opacidadeDoVeu() const;`, com implementação padrão que devolve 0: um véu escuro opcional por cima do fundo. Assim a classe mostra lado a lado um método virtual puro e um virtual com implementação padrão;
   - sobrescreve `paintEvent` (desenha o fundo e o véu) e `resizeEvent` (refaz a escala).
2. **A imagem é carregada na primeira vez que a tela é redimensionada ou pintada, nunca no construtor.** Explique num comentário curto: durante o construtor da classe base, a chamada virtual não chega à versão da classe filha.
3. **Escala "cobrir":** mantém a proporção, preenche a tela toda e corta as sobras igualmente dos dois lados (o centro da mesa continua no centro). A imagem escalada fica guardada e só é refeita quando o tamanho muda.
4. **Sem imagem** (arquivo ausente ou inválido): a tela pinta a cor sólida de hoje (`#1d2333`) e avisa uma vez no console. O jogo fica como na v1.1. É a mesma ideia do placeholder das cartas.
5. **As 7 telas passam a herdar de `TelaComFundo`:** Olimpo nas 5 primeiras da lista acima; mármore em `TelaMulligan` e `TelaPartida`.
6. **Legibilidade no mármore branco, sem acinzentar a mesa:**
   - véu 0 na mesa;
   - todo texto e todo controle que hoje fica direto sobre o fundo vai para **painéis escuros semitransparentes**, com cantos arredondados: heróis, mão, log, botões, avisos, relógio, Dracmas e aba Opções;
   - as fileiras de criaturas ficam sem painel, mostrando o mármore; as cartas já têm moldura própria;
   - nos menus, título, subtítulo e botões ficam num painel central escuro. No Olimpo pode haver véu leve; informe o valor escolhido;
   - cor e opacidade dos painéis e dos véus são **constantes nomeadas** em `Estilo` (ou na própria tela), fáceis de ajustar.
7. **Tamanho:** estenda o `recursos/arte/preparar_arte.ps1` para gerar `recursos/arte/fundos/olimpo.jpg` e `mesa.jpg` a partir de `arte_originais/fundos/` (o script já aceita `.png`, `.jpg` e `.jpeg`): largura máxima de 1920 px, cada JPG com menos de 500 KB. Documente em `recursos/arte/LEIAME.md`.
8. Inclua `arte/fundos/` no `.qrc`.
9. **Fontes novas em todas as telas** (escolha do autor: combinação "Olimpo clássico"):

   | Papel | Fonte | Onde |
   | --- | --- | --- |
   | Títulos | **Cinzel Bold** (Cinzel Regular para subtítulos, se precisar) | Título do menu, cabeçalhos das telas, título do log, nomes das abas |
   | Nomes de carta, números e balões | **Cinzel Black** | Nome e custo na carta, ataque/vida, valores dos heróis, balões da Etapa 3 |
   | Texto | **Nunito Regular** e **Nunito Bold** | Efeitos das cartas, regras, log, botões, tabelas, mensagens |

   - Os TTF e as licenças já estão em `recursos/fontes/`. Embuta-os pelo `.qrc` e registre-os com `QFontDatabase::addApplicationFont` no `main.cpp`, antes de criar a `JanelaPrincipal`. Use os nomes de família que essa função devolve (a Cinzel Black pode vir como família própria, "Cinzel Black"), em constantes nomeadas no `Estilo`.
   - Fonte padrão do programa: `QApplication::setFont` com a Nunito. A folha de estilo global e cada lugar que cria uma `QFont` própria passam a usar as constantes. O `WidgetCarta` desenha o texto com `QFont` própria e **não** recebe a fonte padrão sozinho.
   - **Nomes longos:** a Cinzel é cerca de 30% mais larga que a fonte atual. "Sandálias Aladas de Segunda Mão" mede ~300 px a 16 px. Nenhum nome pode ser cortado sem aviso: reduza o tamanho até um mínimo legível e, abaixo dele, quebre em duas linhas ou abrevie com reticências e mostre o nome inteiro na dica (tooltip). Teste com os nomes das cartas novas do anexo, mesmo que elas só entrem na Etapa 4.
   - Se a fonte não carregar, o jogo usa a fonte do sistema e avisa uma vez no console.
   - Registre as fontes no `recursos/arte/CREDITOS.md` (ou num `recursos/fontes/LEIAME.md`): nome, autores, licença SIL OFL 1.1 e origem (repositórios oficiais do Google Fonts e da Cinzel).
10. **Moldura nos retratos dos heróis** (pedido do autor; estilo escolhido por ele em 05/12/2026, entre 3 simulações: **moldura dourada dupla**, igual para todas as classes):
    - por fora, uma linha escura de ~2 px; por dentro, um contorno dourado de ~1 px (a 48 px) a ~2 px (a 72 px); cantos levemente arredondados;
    - o retrato é um ícone de `QPushButton` (`TelaPartida::definirArteDoHeroi`, 48 px, e `TelaSelecaoHeroi`, 72 px), e a borda da folha de estilo pega o botão, não a imagem. Desenhe a moldura no próprio `QPixmap` com `QPainter` (antialiasing), numa função do `Estilo`, por exemplo `QPixmap retratoComMoldura(const QString& caminho, int lado)`, e use-a nas telas que mostram retrato;
    - respeite a escala da tela (`devicePixelRatio`), para a moldura não ficar borrada;
    - o destaque de alvo válido (`COR_BORDA_ALVO` no botão) continua igual;
    - herói sem arte continua com o placeholder, sem moldura.

**Fora de escopo:** mudar a disposição dos elementos da partida, criar telas, mexer no modelo.

**Critério de aceite:**
- As 7 telas com o fundo certo.
- Maximizar, restaurar e redimensionar a janela não distorce a imagem nem trava a interface.
- Sem os JPG, a aparência é a da v1.1.
- Nenhum texto claro sobre área clara: liste no relatório cada tela e onde ficam os painéis.
- As 7 telas com as fontes novas, inclusive o texto desenhado pelo `WidgetCarta`; nenhum nome de carta cortado sem reticências e dica.
- Retratos com moldura nítida na seleção de herói e na partida.
- Build sem avisos; testes passam.
- No relatório, uma seção curta "O que a `TelaComFundo` mostra de POO": a hierarquia `QWidget → TelaComFundo → TelaMenu`, o virtual puro comparado ao virtual com padrão, e a regra da chamada virtual no construtor.

**Liberdade:** livre no visual dos painéis, dentro das constantes; a hierarquia e os nomes do item 1 são fixos.

---

### Etapa 3 — Balões de batalha e dois achados de código

#### Parte A — Achados (correção mínima)

1. **A tela chama o `Jogador` direto.** `src/interface/TelaPartida.cpp`, em `executarAcaoIA()`: `partida->jogadorDaVez().executarProximaAcao(*partida)`. O `CLAUDE.md` diz que a interface só chama métodos públicos da `Partida`.
   - Crie `bool Partida::executarAcaoAutomatica()`: se a partida não terminou, pede a quem está na vez a próxima ação (`jogadorDaVez().executarProximaAcao(*this)`, pela referência de `Jogador`) e devolve o resultado. A tela passa a chamar só esse método.
   - **O exemplo de polimorfismo do roteiro continua valendo:** a `Partida` não sabe que quem está na vez é a IA e não usa `dynamic_cast`. Mantenha o comentário que explica isso no lugar novo.
   - As ações da IA passam a gerar balões pelo mesmo caminho do jogador.
2. **Ocultação de nome em `Feitico`.** `Feitico::precisaDeAlvo()` (sem parâmetro) esconde `Carta::precisaDeAlvo(Gatilho)` da classe base. Renomeie o de `Feitico` para `precisaDeAlvoAoJogar()` com a ferramenta de renomear do `qtcreator`. Não use `using`, que não foi visto no semestre. Explique a ocultação em um comentário de uma linha.

3. **Estatística de dano causado.** Pela regra do Hearthstone, que o autor decidiu manter, o poder e os feitiços com alvo "Escolhido" podem acertar o próprio herói ou as próprias criaturas. Mas hoje esse dano entra como "dano causado" no resumo: `Partida.cpp:195` (poder) e `Efeito.cpp:64` (feitiços).
   - Passe a somar **só o dano efetivo no herói e nas criaturas do adversário**.
   - Acrescente um teste que mira o próprio herói e confere que a estatística não muda.
   - As restrições de alvo (o poder só em inimigos, alvos por tipo de efeito, confirmação na tela) **não** entram agora: a Etapa 6 registra essas opções como possíveis melhorias.

**Não pode quebrar:** as 161 verificações e o comportamento da IA (mesmas jogadas com a mesma semente).

#### Parte B — Balões

**Objetivo:** toda mudança de número numa criatura ou num herói aparece por um instante sobre ele, e a perda de Proteção também. O jogador entende o combate sem ler o log.

**Os 5 tipos que existem com as mecânicas atuais:**

| Tipo | Texto | Cor (constante) | Quando |
| --- | --- | --- | --- |
| Dano na vida | `−3` | vermelho `#ff5a5a` | Vida perdida de fato (criatura ou herói) |
| Dano no escudo | `−2` | azul-claro `#6fd0ff` | Escudo perdido pelo herói (RN15) |
| Cura | `+2` | verde `#5ee07a` | Vida recuperada de fato; cura que não recupera nada não gera balão |
| Bônus | `+2/+0` | roxo-claro `#c69cff` | Buff de ataque/vida, sempre com os dois números |
| Proteção perdida | `−Proteção` | amarelo `#ffd166` | A Proteção absorveu o golpe (só esse balão, sem `−0`) |

- Golpe que tira escudo e vida do herói: **dois balões**, o do escudo primeiro.
- Escudo ganho, Proteção ganha e bônus negativo não existem hoje. O desenho deve permitir acrescentar um tipo com um valor novo no enum e um caso novo, nada mais.

**Casos que precisam funcionar:**
- dano mútuo (RN23): um balão em cada criatura;
- criatura que morre: o balão aparece onde ela estava;
- efeito "Ao morrer" (ex.: D5 Cérbero): o balão dele sai depois do balão da morte;
- feitiço com dois efeitos (T3, T4);
- poder do herói;
- ações da IA;
- **mais de um evento no mesmo alvo:** em fila, na ordem em que aconteceram, com 0,15 s de intervalo.

**Modelo:**
- **`enum class TipoEventoBatalha { DanoVida, DanoEscudo, Cura, Bonus, ProtecaoPerdida }`** em `Enumeracoes.h`, com `paraTexto` como os outros enums.
- **Classe de valor `EventoBatalha`** (`src/modelo/EventoBatalha.h/.cpp`) com dois construtores, sobrecarga como no `Efeito`:
  - `EventoBatalha(const Alvo& alvo, TipoEventoBatalha tipo, int quantidade)`;
  - `EventoBatalha(const Alvo& alvo, const Atributos& bonus)`, que é o do tipo `Bonus`;
  - getters `const`.
- **Na `Partida`:**
  - `std::vector<EventoBatalha> eventos` (composição por valor);
  - `std::vector<EventoBatalha> consumirEventos()`, que devolve os eventos da última ação e esvazia a lista;
  - ação recusada (`false`) não gera evento.
- **Um único lugar registra os eventos.** As mudanças de vida, escudo, buff e Proteção acontecem hoje em seis pontos:
  - `Efeito.cpp`: Dano (~linha 64), Cura (~71) e Buff (~91);
  - `Partida.cpp`: `atacar` criatura contra criatura (~158; o `Criatura::atacar` aplica os dois danos por dentro), `atacar` o herói (~177) e `usarPoder` (~195).
- **Abordagem recomendada:** a `Partida` ganha métodos que aplicam a mudança e registram o evento, por exemplo `causarDano(const Alvo&, int)`, `curar(const Alvo&, int)` e `aplicarBuff(Criatura&, const Atributos&)`, e os seis pontos passam a usá-los.
  - Escudo, vida e Proteção são lidos antes e depois de aplicar a mudança: `Heroi::getEscudo/getVida` e `Criatura::estaProtegida/getVida`.
  - A estatística de dano causado continua somando só o dano efetivo (regra da Etapa A da v1.1).
  - **Alternativa aceita:** comparar o estado antes e depois de cada ação pública, desde que a ordem dos eventos seja preservada e a criatura morta saia certa. Justifique a escolha no relatório.
- **Criatura morta:** `Criatura::reiniciar()` restaura os atributos quando ela vai para o descarte. O evento precisa ser registrado antes disso.
- **Ajuste do DP07** ("o `Alvo` nunca é guardado"): o `EventoBatalha` guarda o `Alvo` até `consumirEventos()`. É seguro pelo DP01, porque a carta continua existindo no descarte até a `Partida` ser destruída. Registre como decisão (skill `engineering:architecture`), com as alternativas consideradas.

**Interface:**
- **Classe `BalaoDeValor : public QLabel`** (`src/interface/BalaoDeValor.h/.cpp`):
  - recebe texto, cor e um atraso inicial em ms (para a fila);
  - visual: número em negrito sobre uma pílula escura arredondada, com borda da mesma cor;
  - sobe uns 30 px e some em uns 0,9 s;
  - no fim, chama `deleteLater()` por um slot nomeado, sem lambda;
  - duração, subida e cores em constantes nomeadas.
- **`TelaPartida`:**
  - antes de cada ação (do jogador ou da IA), guarda a posição na tela de cada criatura e de cada herói, para pôr o balão de quem morreu;
  - depois da ação, chama `consumirEventos()` e cria os balões por cima de tudo;
  - `desligar()` apaga os balões que ainda estiverem na tela.
- As cores precisam ser legíveis no mármore branco e diferentes das cores das classes (`Estilo.cpp`). O vermelho está perto de `COR_BORDA_ALVO` (`#ff5a36`); a pílula escura resolve, mas confira e ajuste se precisar.
- **`TelaRegras`:** uma legenda curta com os 5 tipos de balão e suas cores.

**Testes no `mitomagia_testes`** (novos, num arquivo próprio ou no `TestesPartida.cpp`):
- escudo parcial: dano 5 com escudo 2 dá `DanoEscudo 2` e `DanoVida 3`, nessa ordem;
- golpe só no escudo;
- Proteção: só `ProtecaoPerdida`;
- dano mútuo;
- cura limitada pela vida máxima;
- cura em vida cheia sem evento;
- bônus 2/0;
- criatura que morre (quantidade = vida perdida de fato);
- ordem da cadeia "Ao morrer";
- poder do herói;
- ação recusada sem evento;
- `consumirEventos()` esvazia;
- `executarAcaoAutomatica()` gera eventos.

**Fora de escopo:** mecânica nova, mudança de regra ou de número, animação de ataque, som.

**Critério de aceite:**
- Testes passam; build sem avisos.
- `TelaPartida.cpp` não chama mais nenhum método de `Jogador` que altere estado (mostre o grep).
- No relatório, "como testar": em que situação ver cada um dos 5 balões numa partida (por exemplo: S3 Pégaso para a Proteção, S2 Treino com Quíron para o bônus, D2 Néctar para a cura, o poder num herói com escudo).
- Com a semente 251 e Zeus, a demo do roteiro continua igual, agora com balões.

**Liberdade:** os nomes do item "Modelo" são fixos. O mecanismo de registro e a implementação do balão são livres dentro das regras acima.

#### Parte C — Easter eggs (pedido explícito do autor)

Esta parte é o pedido explícito do autor para quatro easter eggs. Os textos entre aspas são **exatos**: copie-os com a acentuação e a pontuação como estão aqui.

| # | Como ativa | O que acontece |
| --- | --- | --- |
| 1 | **Clicar no subtítulo do menu** ("Deuses, semideuses e titãs. Ninguém leu o manual.") | Abre **"O Manual"**: uma janela em tom de pergaminho cômico (fundo cor de pergaminho, texto marrom-escuro, título em Cinzel). Primeiro vem um texto curto e engraçado de "regras" que ninguém lê; você escreve um rascunho de 5 a 8 itens no tom das cartas e mostra no relatório para o autor aprovar. No fim, os **créditos de verdade**: autor Henzo Gabriel Scheeffer; PRG203405 — Programação Orientada a Objetos; CST em Eletrônica Industrial, IFSC — Câmpus Florianópolis; 2026. Por último, o versículo, em destaque e separado dos créditos: "Depois, ouvi todas as criaturas existentes no céu, na terra, debaixo da terra e no mar, e tudo o que neles há, que diziam: “Ao que está assentado no trono e ao Cordeiro sejam o louvor, a honra, a glória e o poder, pelos séculos dos séculos!”." e, na linha de baixo, "Apocalipse 5:13 (NVI)". O texto do versículo foi conferido pelo autor na edição da NVI que ele usa: mantenha-o exatamente assim. |
| 2 | **Vencer a partida sem perder vida** (o escudo pode cair) | Na tela de resultado, abaixo de "Vitória", uma frase especial: "Nem Aquiles foi tão invulnerável". Condição: o humano venceu e terminou com a vida do herói igual à vida máxima. |
| 3 | **Desistir antes de terminar o seu primeiro turno** (vale também se a IA começou e o humano desiste ainda no turno dela) | Na tela de resultado, abaixo de "Derrota", a frase: "Nem Ícaro caiu tão rápido". |
| 4 | **Clicar no relógio do turno quando o herói do jogador é o Cronos** | Sai do retrato do Cronos um **balão de fala** (estilo história em quadrinhos, com a "ponta" apontando para o herói, fundo claro e texto escuro) com a frase "Ninguém mexe no meu tempo". Some sozinho depois de ~2,5 s. Cliques repetidos não empilham balões: enquanto um estiver na tela, outro não aparece. Com o relógio desligado nas Opções, nada acontece. |

**Regras:**
- **Só na camada de interface.** Nenhuma regra, número ou equilíbrio muda, e o modelo não ganha nada só para o easter egg. Ler o estado público da `Partida` é permitido; por exemplo, a condição do item 2 usa a vida e a vida máxima do herói no fim.
- **Sem lambdas e sem `static`.** Contadores e sequências de cliques são atributos da tela, e temporizadores usam slots nomeados.
- **Discrição:** o subtítulo e o relógio continuam parecendo o que são (sem cursor de mão nem destaque ao passar o mouse). Um clique normal do jogo nunca dispara um easter egg, e a demo do roteiro não pode ser afetada.
- **Classes novas são bem-vindas se ajudarem a mostrar POO**, por exemplo uma `DialogoManual : public QDialog`, ou um rótulo clicável que herda de `QLabel` e sobrescreve `mousePressEvent`. O balão de fala pode reaproveitar o `BalaoDeValor` da Parte B, com outro estilo, ou ser uma classe própria; justifique a escolha. Toda classe nova entra na tabela de desvios da UML.
- **Se a descrição deixar algo em aberto, pergunte.**
- **No relatório:** uma seção "Easter eggs" com como ativar cada um, para o autor testar, e o rascunho do texto cômico do Manual. O autor decide depois se isso fica no README ou só no relatório.

Faça a Parte C depois das Partes A e B, para os balões e os easter eggs não se misturarem no mesmo teste.

---

### Etapa 4 — Deck de 20 e as 20 cartas novas

**Faça esta etapa num branch local `v1_2_deck20`** (`git switch -c v1_2_deck20`). Ele só volta para o `main` se eu aprovar; é o plano de corte.

**Objetivo:** cada deck passa a ter 20 cartas, as 10 neutras e as 10 da classe, sem sorteio. O catálogo vai a 40 cartas. As classes continuam equilibradas e a demo tem uma semente nova.

**Contexto:**
- `src/persistencia/Catalogo.h`: `CARTAS_NEUTRAS_POR_DECK = 5` e `CARTAS_DA_CLASSE_POR_DECK = 5`. O `montarDeck` pega as primeiras de cada grupo, na ordem do arquivo.
- **Fonte das cartas:** `docs/prompts/desenvolvimento/03_anexo_cartas_novas.md`, aprovado por mim, com as 20 linhas já no formato do `cartas.txt` (ids N6–N10, D6–D10, S6–S10, T6–T10). **Não invente cartas.** Elas usam só mecânicas que já existem.
- O simulador da Etapa B da v1.1 fica fora do repositório, em `C:\build\equilibrio`, e usa uma cópia do modelo.

**Requisitos:**
1. Copie as 20 linhas para o `dados/cartas.txt`, cada uma na seção da sua classe.
2. Constantes de 5 para 10. Se o nome não disser o total, crie `TAMANHO_DECK` (20); o `CLAUDE.md` lista o deck entre os limites nomeados.
3. **Testes:**
   - `DadosDeTeste.cpp` com os valores das 40 cartas;
   - o deck de cada classe tem 20 cartas: 10 neutras e 10 da classe;
   - cada carta do deck é uma cópia nova (`clonar()`), sem vazamento;
   - nenhuma linha do `cartas.txt` é ignorada na leitura;
   - todo texto de carta nova sai certo pelo `Efeito::texto()`.
4. **Equilíbrio**, com o simulador atualizado para o modelo novo, 3.000 partidas por confronto, quem começa alternado e os dois cenários da Etapa B:
   - **meta:** cenário (a), cada confronto combinado entre **46% e 54%**; aceite mínimo de 40% a 60%, o mesmo da v1.1;
   - cenário (b): a diferença entre a melhor e a pior linha **não passa de 13,0 pontos** (valor da v1.1);
   - **duração média em turnos**, com deck de 10 e com deck de 20, e quantas partidas chegam a refazer o deck (RN31);
   - para ajustar, mexa **primeiro só nos números das cartas novas**. Mudar carta antiga ou herói exige a minha aprovação: pare e pergunte, com a tabela de variantes como na Etapa B.
5. **Regressão longa:** as 45 mil partidas da Etapa F, sem violação de regra.
6. **Semente nova da demo.** Com o deck novo, a 251 deixa de valer:
   - com um programa descartável, procure sementes em que, com Zeus e jogadas razoáveis do humano, os primeiros turnos mostram Provocar, gatilho de entrada, feitiço com alvo, renda, ataque, poder e **o máximo dos 5 tipos de balão**;
   - me apresente **3 sementes candidatas**, com o que cada uma mostra e em que turno. Eu escolho;
   - depois atualize a seção da demo do `ROTEIRO_APRESENTACAO.md`, o `.bat` (renomeado para `demo_semente_<N>.bat`) e o `pacote/LEIAME.txt`.
7. **Arte:**
   - o `preparar_arte.ps1` tem hoje a lista das 20 ids escrita no próprio script. Faça-o ler as ids do `dados/cartas.txt`, como já faz com os heróis do `herois.txt`, e rode-o para as artes novas que estiverem em `arte_originais/cartas/`; carta sem arte usa o placeholder;
   - confira se T4 e T5 ainda têm moldura ou margem clara; se tiverem, corte como as demais e registre.

**Fora de escopo:** os documentos (RN02, RF03, catálogo da seção 6, README), que ficam para a Etapa 6. A exceção são o roteiro e o pacote do item 6, porque a demo precisa funcionar.

**Critério de aceite:**
- 40 cartas lidas, decks de 20 e testes passando.
- Tabelas de equilíbrio no relatório, no formato da Etapa B, com a meta atingida ou a pergunta feita.
- Semente escolhida por mim e demo atualizada.
- Build sem avisos.

**Corte:** se até **terça, 08/12, às 12h**, o equilíbrio não estiver na meta, pare e me apresente o estado. Eu decido se o branch entra.

---

### Etapa 5 — Pacote portátil zipado

**Objetivo:** um arquivo `MITOMAGIA_v1.2_windows.zip`. A pessoa extrai a pasta, dá dois cliques em `MITOMAGIA.exe` e joga, num Windows sem Qt.

**Requisitos:**
1. O alvo `pacote` exige build **Release**: em outra configuração, para com uma mensagem clara.
2. Gera a pasta `MITOMAGIA_v<versão>` e o zip `MITOMAGIA_v<versão>_windows.zip` (`cmake -E tar` com `--format=zip`), com a versão vinda do `project()`. Os dois ficam fora do git (confira o `.gitignore`).
3. **`pacote/LEIAME.txt` reescrito para quem vai jogar**, em linguagem simples:
   - extrair (botão direito → Extrair tudo) e abrir `MITOMAGIA.exe`;
   - o aviso "O Windows protegeu o computador" → **Mais informações → Executar assim mesmo** (o `.exe` não tem assinatura digital);
   - não rodar de dentro do zip sem extrair;
   - onde ficam o histórico e as opções;
   - o `.bat` da demo, para a apresentação.
4. **Pasta sem permissão de gravação** (por exemplo, extraída em "Arquivos de Programas"):
   - confira o que acontece hoje quando o `historico.txt` ou o `opcoes.txt` não podem ser gravados;
   - o jogo precisa avisar uma vez, com clareza, em vez de perder o histórico em silêncio.
5. Meça e informe o tamanho da pasta e do zip, e a lista de pastas e DLLs que o `windeployqt` copiou. Só remova o que tiver certeza de que não é usado.
6. **Teste local de "Windows sem Qt":** rode o `MITOMAGIA.exe` do pacote com um `PATH` limpo (só `C:\Windows` e `C:\Windows\System32`), para provar que nenhuma DLL vem do Qt instalado. Escreva no relatório o comando usado.

**Critério de aceite:**
- O zip é gerado.
- O teste com `PATH` limpo abre o jogo e roda uma partida.
- O relatório traz a lista de verificação para eu testar num PC sem Qt (ou no Windows Sandbox):
  - extrair numa pasta com acento;
  - jogar uma partida inteira;
  - conferir o `historico.txt`;
  - mover a pasta e abrir de novo;
  - abrir pelo `.bat` da demo;
  - extrair numa pasta protegida e ver o aviso.

---

### Etapa 6 — UML completa e documentos da v1.2

**Objetivo:** a UML e todos os documentos descrevem o código final da v1.2, numa linguagem que um aluno no início de POO entende.

**Entrada:** `docs/uml/rascunho_v1_2/`, com o rascunho do Claude do chat:
- `MODELAGEM_UML.md` reestruturado: diagramas menores e focados, e o dicionário de classes em fichas;
- `HISTORICO_DA_MODELAGEM.md`, com o histórico de desvios que hoje está na seção 7.1;
- `gerar_uml_astah.js` atualizado.

**Requisitos:**
1. **Confira o rascunho contra o código**, com as ferramentas de símbolos do `qtcreator`:
   - toda classe de `src/` aparece;
   - todo membro público aparece com a assinatura igual à do código;
   - relações e multiplicidades batem com os atributos.

   Inclua os desvios das Etapas 1 a 5. **Onde o rascunho e o código divergirem, o código final vence**: corrija o rascunho e liste a divergência no relatório.
2. Substitua `docs/MODELAGEM_UML.md` e `docs/uml/gerar_uml_astah.js` pelos conferidos, crie o `docs/uml/HISTORICO_DA_MODELAGEM.md` e apague a pasta do rascunho.
3. **Documentos da v1.2:**
   - **`DOCUMENTO_DE_PROJETO.md`:**
     - RF03 e RN02 (deck de 20);
     - glossário (Deck, Escudo, balões, se couber);
     - 1.2 (escopo);
     - seção 6 (as 40 cartas);
     - seção 8 (`cartas.txt`);
     - critério de aceite das cartas na seção 10;
     - seção 12: "Deck maior" passa a ser 20 implementado na v1.2, e 30 continua como ideia; entra a linha **"Alvos mais seguros"** (ideia), com as três opções que o autor deixou para depois: o poder só em inimigos (a RN16 o chama de ataque), alvos por tipo de efeito (dano só em inimigos, cura e buff só em aliados, com novos valores de `TipoAlvo`) e confirmação na tela antes de causar dano a si mesmo;
     - seção 13: versão 1.5.
   - **`CLAUDE.md`:**
     - deck 20;
     - número de diagramas;
     - pastas novas (`recursos/icone/`, `recursos/arte/fundos/`, o `.bat` novo);
     - classes novas.
   - **`README.md`:**
     - baixar o zip e jogar;
     - o que há de novo;
     - estrutura de pastas;
     - créditos da arte gerada no Gemini (fundos e cartas novas).
   - **`docs/STATUS_E_ROADMAP.md`:** situação das etapas.
   - **`recursos/arte/LEIAME.md`** e **`CREDITOS.md`**.
   - **`docs/imagens/LEIAME.md`:** lista de capturas da Etapa 7, com fundos e balões.
   - **`docs/CHECKLIST_V1.md`:** nota no topo de que é o registro da v1.
   - **`docs/prompts/LEIAME.md`:** este prompt, o anexo (`03_anexo_cartas_novas.md`) e o `imagem/arte_v1_2_gemini.md`. A arte das cartas novas foi gerada no site do Gemini pelo Claude (navegador), com os prompts desse arquivo: registre no `CREDITOS.md` o modelo e a data de cada imagem.
   - **`ROTEIRO_APRESENTACAO.md`:**
     - **todos os links `arquivo:linha` conferidos e corrigidos**;
     - os itens novos de POO: `TelaComFundo`, `EventoBatalha` e a sobrecarga de construtores, e `executarAcaoAutomatica`.
4. Prompts e relatórios antigos não são reescritos; só caminhos e links quebrados são corrigidos.

**Critério de aceite:**
- Tabela no relatório com cada classe e "conferida: sim".
- Uma busca no repositório por números e nomes antigos (`10 cartas`, `deck de 10`, `20 cartas`, `7 diagramas`, `1.0`, `251`, `mitomagia.exe`) só encontra ocorrências históricas, cada uma justificada no relatório.
- Lista dos diagramas que eu preciso gerar de novo no Astah.

**Liberdade:** a linguagem e a organização dos textos são livres, dentro do padrão da Etapa 0 da v1.1: frases curtas, um propósito por arquivo, link em vez de repetição.

---

### Etapa 7 — Regressão e pacote candidato

**Objetivo:** provar que a v1.2 está pronta e gerar o pacote que vai para a Etapa 8.

**Requisitos:**
1. Build Debug e Release sem avisos; `mitomagia_testes` sem falhas, informando o número de verificações.
2. Simulação longa sem violação, com as 45 mil partidas da Etapa F.
3. Revisão de código (`engineering:code-review`) de tudo o que mudou desde a v1.1 (`git diff` a partir do commit da v1.1).
4. **Busca dos recursos proibidos** em `src/` e `testes/`: lambdas, `auto`, `static`, `<algorithm>`, `try`/`catch`/`throw`, `dynamic_cast`, `friend`, `std::map`/`std::set`, `unique_ptr`/`shared_ptr`, `std::move`. Mostre o comando e o resultado.
5. **Posse de memória das classes novas:** quem cria e quem destrói cada objeto. `EventoBatalha` é valor; `BalaoDeValor` tem pai Qt e `deleteLater`.
6. Gere o pacote candidato (zip) e me passe o caminho.
7. Quando eu entregar as capturas de tela, coloque-as no README e no Documento, como manda o `docs/imagens/LEIAME.md`.

**Critério de aceite:** os itens acima no relatório, com evidência. A tag `v1.2` só depois da Etapa 8, a meu pedido.
