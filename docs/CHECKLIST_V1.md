# MITOMAGIA — Checklist de aceite da v1

> **Este arquivo é o registro da v1 (e da v1.1).** Os números dele, como as 20 cartas, o deck de 10 e as 161 verificações, são daquela época. O estado atual está no [STATUS_E_ROADMAP.md](STATUS_E_ROADMAP.md), e o que mudou em cada etapa da v1.2, nos [relatórios](relatorios/LEIAME.md).

Conferida em 28/11/2026, no fim da v1, e atualizada em 29/11/2026 e em 04/12/2026, no fim da v1.1. Traz os critérios da seção 10 do [Documento de Projeto](DOCUMENTO_DE_PROJETO.md) e a definição de pronto do `CLAUDE.md`, com a evidência de cada item e como conferir.

Legenda: ✅ atendido · ⚠️ atendido em parte · ❌ pendente.

Os nomes entre colchetes, como [Partida: combate], são as seções da saída do `mitomagia_testes`.

## Critérios da seção 10

| # | Critério | Situação | Evidência | Como conferir |
| --- | --- | --- | --- | --- |
| 1 | Partida completa funcional, com timer e desistência (RF04–RF11, RN01–RN09) | ✅ | Testes [Partida: preparação e turno], [Partida: combate] e [Partida: simulação contra a IA] (30 partidas terminam sem travar). O autor jogou 2 partidas inteiras pela interface, gravadas em `historico.txt`. Desde a v1.1, o relógio pode ser desligado na aba Opções | Jogar até o fim. **Timer** (relógio ligado, o padrão): não fazer nada por 60 s; aparece "Seu tempo acabou: turno encerrado." **Desistência:** aba Opções → Desistir → confirmar; abre a tela de Derrota |
| 2 | 3 classes de herói e 9 personagens (RF02, RN14–RN17) | ✅ | Testes "carrega os 9 personagens" e "os 9 personagens batem com a seção 5.3" | Jogar → a tela mostra 3 colunas (Deus, Semideus, Titã) com 3 personagens cada, com vida, escudo e poder |
| 3 | 20 cartas com arte, entre Criaturas e Feitiços (seção 6) | ✅ | As 20 cartas: testes "carrega as 20 cartas" e "as 20 cartas do arquivo batem com a seção 6". **Arte:** as 20 cartas (`recursos/arte/cartas/<id>.png`, 400×200) e os 9 heróis (`recursos/arte/herois/<personagem>.png`, 256×256) têm imagem, gerada no Google Gemini com a autorização do professor (RNF07) e embutida pelo `recursos.qrc`. A origem de cada uma está em [CREDITOS.md](../recursos/arte/CREDITOS.md) | Abrir o jogo: a seleção de herói mostra os 9 retratos, e a mão, a mesa e o mulligan mostram a arte de cada carta. Nenhuma fica com o desenho provisório |
| 4 | Palavras-chave, gatilhos e efeitos da seção 5.5 | ✅ | Palavras-chave: testes de Provocar, Investida e Proteção. Gatilhos: AoJogar (feitiços), AoEntrarEmCampo (Ciclope, Ninfa), AoMorrer (Cérbero) e EnquantoNaMesa (Sacerdote). Os 8 efeitos: Dano (Raio), Cura (Néctar, Ninfa), Comprar carta (Fogo de Prometeu), Ganhar Dracmas e Aumentar renda (Velo de Ouro, Sacerdote), Buff (Ciclope), Roubar Dracmas (Imposto) e Reduzir renda (Hora do Lanche) | Seção [Partida: efeitos e gatilhos] dos testes. Na interface, passar o mouse sobre a carta mostra o texto do efeito |
| 5 | IA simples jogando com pausa (RF12, RN32–RN34) | ✅ | Testes "com o humano só encerrando o turno, a IA vence todas" e "a IA sempre termina o turno". Na interface, um QTimer chama `executarProximaAcao()` uma vez por pausa | Na partida, a IA joga uma ação por vez. Na aba Opções, mudar a pausa (200 a 5000 ms) muda o ritmo na hora |
| 6 | Telas da v1 (RF01, RF13, RF14, seção 7) | ✅ | Menu (com o botão Regras desde a v1.1), Tela de Regras, seleção de herói, mulligan, partida (log à esquerda, IA em cima, jogador embaixo), resultado com turnos, dano causado e cartas jogadas, e histórico. Janela de 1366×768 (RNF09) | Percorrer Menu → Jogar → herói → mulligan → partida → resultado → menu → Regras → Histórico |
| 7 | Persistência em arquivos de texto (RF15–RF17, seção 8) | ✅ | Seções de testes [Persistência: catálogo], [Persistência: histórico] e [Persistência: opções] (gravar e reler, linha inválida ignorada; o relógio do turno, inclusive com um `opcoes.txt` antigo, sem a chave). O `historico.txt` real já tem as partidas do autor | Jogar uma partida, fechar e abrir o jogo de novo: ela aparece em Histórico. Mudar a pausa da IA ou o relógio, reabrir: os valores voltam de `opcoes.txt` |

## Definição de pronto (CLAUDE.md)

| Item | Situação | Evidência |
| --- | --- | --- |
| Compila sem avisos no kit Qt 6.12.1 MinGW 64-bit | ✅ | Build pelo Qt Creator: 0 erros, 0 avisos (`-Wall -Wextra`). O painel de problemas e os diagnósticos dos arquivos ficam vazios |
| `mitomagia_testes` passa sem falhas | ✅ | 161 verificações, 0 falhas: 142 no fim da v1, mais 1 da correção do log (29/11), 14 da Etapa A e 4 da Etapa C da v1.1. Na Etapa F, uma simulação de 45 mil partidas não encontrou nenhuma violação de regra |
| Nenhum vazamento conhecido | ✅ | Todo `new` do modelo tem um dono que faz `delete`: o Jogador apaga suas cartas, o Catalogo os modelos, a Partida os dois jogadores e a JanelaPrincipal a Partida. Os widgets são do Qt (posse por parent). Teste "nenhuma carta sumiu ou duplicou" após 30 partidas, e a mesma conferência a cada ação nas 45 mil partidas da Etapa F da v1.1 |
| Nenhum recurso da lista proibida | ✅ | Busca em `src/` e `testes/`: nenhum ponteiro inteligente, template próprio, map/set, `<algorithm>`, lambda, try/catch, dynamic_cast, herança múltipla, friend, static, move ou `auto`. Há `static_cast<int>` para comparar `vector::size()` com `int` (ver o [relatório da Etapa 4](relatorios/v1_0_etapa4_fechamento.md)) |
| `docs/MODELAGEM_UML.md` reflete o código final | ✅ | Seções 3 a 6 atualizadas, com os desvios registrados na seção 7.1. Os dados do `docs/uml/gerar_uml_astah.js` também foram atualizados, e os diagramas do Astah foram gerados e exportados de novo (commit `bf10d89`). Na v1.1, as mudanças das Etapas A e C entraram na seção 7.1 e no script; **pendente (autor):** gerar de novo no Astah os diagramas 3, 4, 5 e 7 |

## Requisitos não funcionais conferidos à parte

| ID | Situação | Evidência |
| --- | --- | --- |
| RNF05 | ✅ | Só `GeradorAleatorio.h` inclui um cabeçalho do Qt no modelo e na persistência |
| RNF06 | ✅ | `dados/cartas.txt` e `dados/herois.txt` são lidos ao iniciar; o build copia a pasta para junto do executável |
| RNF07 | ✅ | Arte gerada por IA (Google Gemini), com o uso autorizado pelo professor (registrado em 04/12/2026), embutida pelo `recursos.qrc`; origem de cada imagem em [CREDITOS.md](../recursos/arte/CREDITOS.md) |
| RNF08 | ✅ | `--semente N`; teste "mesma semente: mesmo herói da IA e mesma mão inicial"; a semente aparece na aba Opções |
| RNF09 | ✅ | A janela abre em 1366×768 |
