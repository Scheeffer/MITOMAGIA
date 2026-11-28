# Prompt 01 — Desenvolvimento da v1 do MITOMAGIA

Prompt para colar no Claude Code, aberto na raiz do repositório. Ele conduz a v1 em 4 etapas, com parada para aprovação ao fim de cada uma.

Antes de colar: deixe o Qt Creator aberto (uma única instância) e, ao abrir o Claude Code na pasta, aprove o servidor `qtcreator` do `.mcp.json` quando ele perguntar. O comando `/mcp` mostra se a conexão está ativa.

```
## Objetivo
Implementar a versão 1 do MITOMAGIA, jogo de cartas por turnos (1 jogador x IA) em C++17 + Qt 6.12.1, exatamente como especificado na documentação do repositório. Ao final, o jogo deve rodar uma partida completa pela interface Qt, com a IA jogando sozinha, as 20 cartas e os 9 personagens carregados de arquivos .txt e o histórico gravado em disco.

## Contexto
- Leia ANTES de qualquer código, nesta ordem: CLAUDE.md, docs/DOCUMENTO_DE_PROJETO.md, docs/MODELAGEM_UML.md.
- CLAUDE.md define restrições de linguagem (o que é permitido e proibido em C++), convenções de código, estrutura de pastas e a forma de trabalhar. Siga-o à risca.
- docs/MODELAGEM_UML.md é a fonte autoritativa das classes, atributos, métodos, relações e decisões de projeto (DP01–DP11). Nomes de classes e métodos devem ser exatamente os da UML.
- docs/DOCUMENTO_DE_PROJETO.md define as regras (RN01–RN34), requisitos (RF01–RF17, RNF01–RNF09) e o catálogo das 20 cartas (seção 6).
- O projeto será avaliado por um professor de POO que vai ler o código e perguntar sobre as decisões. Código claro e justificável vale mais que código esperto.
- Repositório: pastas src/modelo, src/persistencia, src/interface, dados, recursos/arte, testes e docs já existem (vazias, com .gitkeep). Ainda não há CMakeLists.txt nem código.
- Qt Creator via MCP: o .mcp.json do repositório registra o servidor "qtcreator" (http://127.0.0.1:3901). Antes de começar, confirme que ele está conectado. Toda compilação, execução do jogo e execução dos testes deve passar por ele, usando o kit Qt 6.12.1 MinGW 64-bit já configurado no Qt Creator. Use também as ferramentas de C++ dele (diagnósticos, símbolos, referências, renomear) e abra no editor do Qt Creator os arquivos que estiver explicando no relatório. As regras de uso estão na seção "Qt Creator via MCP" do CLAUDE.md.

## Requisitos — desenvolvimento em 4 etapas
Faça UMA etapa por vez. Antes de começar cada etapa, apresente um plano curto (arquivos que vai criar e ordem). Ao terminar, compile e rode os testes pelo servidor qtcreator e PARE com um relatório: o que foi feito, como testar, desvios da UML (com justificativa) e pendências. Só avance quando eu aprovar.

### Etapa 1 — Build e modelo (sem interface)
- CMakeLists.txt na raiz com 3 alvos: mitomagia_modelo (biblioteca estática com src/modelo e src/persistencia; liga apenas Qt6::Core, por causa do GeradorAleatorio), mitomagia (executável Qt Widgets; nesta etapa basta um main.cpp que abre uma janela vazia) e mitomagia_testes (executável de console). Kit Qt 6.12.1 MinGW 64-bit, com -Wall -Wextra.
- Crie primeiro o CMakeLists.txt e o main.cpp mínimo e PARE para eu abrir o projeto no Qt Creator. Depois que eu confirmar, compile pelo servidor qtcreator para validar o build vazio e só então siga com o modelo.
- src/modelo/Enumeracoes.h com as 8 enum class da seção 4 da UML.
- Todas as classes do modelo da seção 3.1 a 3.3 da UML, mais LogPartida e GeradorAleatorio (seção 3.4).
- Regras implementadas: fluxo do turno, Dracmas (renda 1→6, estoque 10, modificadores de renda), herói (escudo antes da vida, poder 1x/turno), combate (Provocar, Investida, Proteção, dano mútuo, 1 ataque por turno), zonas (mão 10, mesa 7, mão cheia → descarte, deck vazio → descarte embaralhado), gatilhos Ao entrar em campo / Ao morrer / Enquanto na mesa, e a IA da seção 3.1 da UML.
- Até a Etapa 2, os testes podem criar cartas e heróis direto no código.
- testes/: testes sem framework externo (função de verificação que imprime OK/FALHA e um total; o executável retorna diferente de zero se houver falha). Cobrir no mínimo:
  - renda sobe de 1 a 6 e estaciona; estoque não passa de 10;
  - escudo absorve dano antes da vida;
  - Proteção ignora só o primeiro dano;
  - com Provocar na mesa, não é possível atacar o herói nem outra criatura;
  - criatura recém-jogada não ataca, salvo com Investida; cada criatura ataca 1 vez por turno;
  - dano mútuo e destruição com vida 0 (vai para o descarte);
  - carta comprada com mão cheia vai para o descarte; deck vazio recebe o descarte embaralhado;
  - Atributos + Atributos; Carta == Carta;
  - modificador de renda "enquanto na mesa" some quando a criatura morre; modificador "por N turnos" expira;
  - partida simulada: o lado humano só encerra o turno e a IA deve vencer sem travar nem dar crash.

### Etapa 2 — Persistência e dados
- Classes Catalogo, Historico, RegistroPartida e Opcoes (seção 3.4 da UML).
- dados/herois.txt com as 3 classes e os 9 personagens (seção 5.3 do documento de projeto).
- dados/cartas.txt com as 20 cartas da seção 6 do documento de projeto, valores idênticos.
- Formato dos arquivos: texto, uma linha por registro, campos separados por ";". Você define as colunas (inclusive como representar palavras-chave e múltiplos efeitos por carta) e documenta o formato em dados/FORMATO.md.
- O CMake copia a pasta dados/ para junto do executável. historico.txt e opcoes.txt são criados em tempo de execução junto do executável.
- Linha inválida em arquivo: ignorar a linha e seguir (registrar no console), nunca abortar.
- Testes novos: carregar as 20 cartas e os 9 personagens dos arquivos; montar deck = 5 neutras + 5 da classe; gravar e reler o histórico; estatísticas de vitórias/derrotas por classe.

### Etapa 3 — Interface Qt
- Classes da seção 6 da UML: JanelaPrincipal (QStackedWidget), TelaMenu, TelaSelecaoHeroi, TelaMulligan, TelaPartida, TelaResultado, TelaHistorico e WidgetCarta.
- Fluxo de telas e layout da seção 7 do documento de projeto: janela 1366x768, campo do jogador embaixo, IA em cima, log no canto esquerdo, aba "Opções" com "Desistir", jogar carta = clicar na carta e depois no alvo.
- QTimer de 60 s por turno (encerra sozinho, vale para a IA) e QTimer de pausa que chama JogadorIA::executarProximaAcao() uma vez por disparo.
- Toda regra fica no modelo: as telas só leem o estado e chamam métodos públicos da Partida.
- Arte: recursos/recursos.qrc apontando para recursos/arte/cartas/<id>.png e recursos/arte/herois/<personagem>.png. Enquanto a imagem não existir, o WidgetCarta desenha um placeholder (cor da classe + nome). Não baixe imagens.
- Semente fixa opcional (RNF08): se o programa receber "--semente N" na linha de comando, usar GeradorAleatorio(N).

### Etapa 4 — Fechamento
- Revisão completa do código (use a skill engineering:code-review se disponível), conferindo: restrições de linguagem do CLAUDE.md, todo new com um dono que faz delete, destrutores virtuais, getters const, ausência de números mágicos, convenção de comentários.
- Atualizar docs/MODELAGEM_UML.md com todos os desvios aprovados e o README.md se algo de build/uso mudou.
- Entregar a checklist da seção 10 do documento de projeto marcada item a item, com como verificar cada um.

## Fora de escopo
- Qualquer item do backlog (seção 12 do documento de projeto): Armadilha, Equipamento, Arma, novas classes de herói, buff temporário, níveis de IA etc.
- Alterar regras, valores ou cartas da documentação. Se achar uma regra ambígua ou contraditória, pergunte.
- Qualquer recurso de C++ da lista proibida do CLAUDE.md, inclusive em "só um lugar" ou na interface (sem lambdas em connect).
- Frameworks de teste externos, bibliotecas além do Qt, download de imagens.
- Commit ou push sem eu pedir.

## Critério de aceite (geral)
- Compila sem avisos com o kit Qt 6.12.1 MinGW 64-bit, conferido pelos diagnósticos do Qt Creator (servidor qtcreator).
- mitomagia_testes passa sem falhas ao fim de cada etapa.
- Ao fim da Etapa 3, consigo jogar uma partida completa pela interface até vitória ou derrota, e a partida aparece na tela de histórico após reiniciar o programa.
- Nenhum recurso proibido no código.
- Nomes e relações batem com docs/MODELAGEM_UML.md ou os desvios estão registrados lá.

## Liberdade de abordagem
- Estrutura de classes, nomes, relações e ownership: siga a UML. Pode criar métodos e atributos privados auxiliares sem pedir; mudanças em interfaces públicas ou relações precisam ser justificadas no relatório da etapa.
- Detalhes internos (algoritmos, layout com código ou com .ui do Qt Designer, formato exato das colunas dos .txt, estilo visual das telas): você decide e justifica no relatório.
- Se disponíveis, use engineering:testing-strategy para planejar os testes da Etapa 1, engineering:debug para investigar falhas e engineering:architecture para registrar desvios da UML.

Comece pela Etapa 1: confirme a conexão com o servidor qtcreator, leia os documentos e me apresente o plano da etapa antes de criar arquivos.
```
