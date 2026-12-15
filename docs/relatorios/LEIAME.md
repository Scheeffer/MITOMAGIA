# Relatórios do desenvolvimento

O MITOMAGIA foi feito em etapas. Ao fim de cada uma, o Claude Code parou e entregou um relatório, e o autor só aprovou a etapa seguinte depois de ler. Esta pasta guarda esses relatórios, em ordem.

Todos seguem o mesmo modelo:
1. objetivo;
2. o que foi feito, com os arquivos;
3. como testar;
4. build e testes;
5. desvios da UML e pendências;
6. commit.

Desde a v1.1, os relatórios saem com uma mensagem de commit sugerida, e o commit real entra nesta tabela depois.

Os nomes começam com a versão (`v1_0_`, `v1_1_`, `v1_2_`) para que a ordem alfabética dos arquivos seja a ordem em que as etapas aconteceram.

## v1 — primeira versão completa

Prompt: [01_desenvolvimento_v1.md](../prompts/desenvolvimento/01_desenvolvimento_v1.md).

| Etapa | Data | Resumo | Commit |
| --- | --- | --- | --- |
| [1 — Build e modelo](v1_0_etapa1_modelo.md) | 28/11/2026 | CMake com 3 alvos, as regras do jogo em C++ puro e 99 testes | `dded462` |
| [2 — Persistência e dados](v1_0_etapa2_persistencia.md) | 28/11/2026 | Cartas e heróis lidos de `.txt`, histórico e opções gravados; 132 testes | `ca8a353` |
| [3 — Interface Qt](v1_0_etapa3_interface.md) | 28/11/2026 | As 8 telas e widgets; partida completa pela interface; 138 testes | `ca8a353` |
| [4 — Fechamento](v1_0_etapa4_fechamento.md) | 28/11/2026 | Revisão do código, UML igual ao código e checklist; 142 testes | `ca8a353` |
| [Extra — Diagramas, arte, roteiro e testes](v1_0_extra_testes_e_equilibrio.md) | 28–29/11/2026 | Diagramas do Astah, guia da arte, roteiro, 45 mil partidas simuladas, 1 bug corrigido, 7 achados e a medição do equilíbrio; 143 testes | `bf10d89`, `2302779`, `5a0cae8`, `abc030b` |

O commit `ca8a353` reúne as Etapas 2, 3 e 4, porque o autor commitou as três juntas.

Os relatórios das etapas 1 a 4 são os **originais** da sessão do Claude Code, reorganizados neste modelo. O relatório extra foi **montado** a partir das mensagens originais e do antigo status de 29/11.

## v1.1 — finalização e reestruturação

Prompt: [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md).

| Etapa | Data | Resumo | Commit |
| --- | --- | --- | --- |
| [0 — Reestruturação do repositório](v1_1_etapa0_reestruturacao.md) | 29/11/2026 | Documentação para iniciantes, prompts em subpastas, relatórios e plano de imagens; código intacto | `168a275` |
| [A — Os 7 achados](v1_1_etapaA_achados.md) | 30/11/2026 | Dano causado efetivo, diálogo em português, textos do log, aviso do deck refeito, cor da Titã, renda base e layout; 157 testes | `405aa18` |
| [B — Equilíbrio das classes](v1_1_etapaB_equilibrio.md) | 04/12/2026 | Só dados: Titã com 35 de vida, Carregador 1/3, Talos 4/6 só com Provocar; com a mesma IA nos dois lados, cada classe vence entre 46% e 54% (antes a Titã vencia 93% e 98%) | `e02a891` (do autor, com as imagens) e `070f5fa` |
| [C — Tela de Regras e Opções completa](v1_1_etapaC_regras_e_opcoes.md) | 04/12/2026 | Tela "Como jogar" aberta pelo menu; opção de ligar e desligar o relógio do turno, gravada em `opcoes.txt`; 161 testes | `102ef96` |
| [D — Pacote de reserva](v1_1_etapaD_pacote.md) | 04/12/2026 | Alvo `pacote` do CMake: o jogo, as DLLs do Qt (windeployqt do kit), `dados/`, LEIAME e atalho da semente 251; testado fora do Qt Creator | `bc3b75e` |
| [E — Arte e imagens do repositório](v1_1_etapaE_arte.md) | 04/12/2026 | As 20 cartas e os 9 heróis em PNG (corte e redução pelo `preparar_arte.ps1`), créditos, RNF07 com a autorização do professor, capa e logo no README | `a5c12e8` |
| [F — Fechamento e congelamento](v1_1_etapaF_fechamento.md) | 04/12/2026 | Revisão de código sem problema crítico, 161 testes, 45 mil partidas simuladas sem violação, pacote refeito e documentos finais; código congelado | `be2c7a9` |

## v1.2 — acabamento

Prompt: [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md).

| Etapa | Data | Resumo | Commit |
| --- | --- | --- | --- |
| [1 — Ícone, executável sem console e versão 1.2](v1_2_etapa1_icone_versao.md) | 05/12/2026 | `MITOMAGIA.exe` com ícone e versão 1.2.0 (recurso do Windows gerado do `project()`), ícone da janela, Release sem console e pacote com o nome novo; 161 testes em Debug e Release | `c824044` |
| [2 — `TelaComFundo` e os fundos](v1_2_etapa2_fundos.md) | 05/12/2026 | Classe abstrata `TelaComFundo` (virtual pura e virtual com padrão) nas 7 telas: Olimpo nos menus e mesa de mármore na partida, com painéis escuros; fontes Cinzel e Nunito embutidas; moldura dourada nos retratos; nomes longos de carta encolhem, quebram ou ganham reticências | `b98c75b` |
| [3 — Balões de batalha, achados e easter eggs](v1_2_etapa3_baloes.md) | 05/12/2026 | `EventoBatalha` e `consumirEventos()` na `Partida`, que aplica dano, cura e bônus num lugar só; `BalaoDeValor` sobre cartas e heróis; a tela só chama a `Partida` (`executarAcaoAutomatica`); `precisaDeAlvoAoJogar`; dano causado só no adversário; 4 easter eggs; 184 testes e logs de 40 partidas iguais aos de antes | `57ea3c6` |
| [4 — Deck de 20 e as 20 cartas novas](v1_2_etapa4_deck20.md) | 10/12/2026 | Catálogo de 40 cartas e deck de 20, só com dados e três constantes; equilíbrio dentro da meta nos dois cenários; 45 mil partidas sem violação; 215 testes; arte das cartas novas | `e714d97` |
| [5 — Pacote portátil zipado](v1_2_etapa5_pacote_zip.md) | 10/12/2026 | Alvo `pacote` só no Release, com a pasta `MITOMAGIA_v1.2` e o zip de 24,5 MB; aviso único, ao abrir, quando a pasta não permite gravar; `LEIAME.txt` para quem vai jogar; 218 testes | `245fb90` |
| [6 — UML completa e documentos](v1_2_etapa6_uml_documentos.md) | 10/12/2026 | UML reestruturada em fichas e conferida com o código (36 classes, 648 membros, 75 relações); 10 diagramas menores, gerados no Astah; Documento de Projeto 1.5, README, roteiro e os demais textos na v1.2 | `cfd5a77` |
| [7 — Regressão e pacote candidato](v1_2_etapa7_regressao.md) | 11/12/2026 | Build do zero sem avisos; 218 testes; 45 mil partidas sem violação; nenhum recurso proibido nem vazamento; pacote igual ao publicado; 9 capturas de tela nos documentos | `fe467e4` |
| [8 — Varredura do repositório](v1_2_etapa8_varredura.md) | 11/12/2026 | 5 rodadas de conferência, por programa e por leitura; 13 correções em comentários, documentos e índices; nenhuma linha de código mudou; 218 testes | (este commit) |

## v1.2 — suporte ao Linux

| Etapa | Data | Resumo | Commit |
| --- | --- | --- | --- |
| [Suporte ao Linux](v1_2_linux_suporte.md) | 15/12/2026 | Build, instalação, `.tar.gz` e `.deb` no Ubuntu e derivados; pacote do Windows isolado em `if(WIN32)`; pasta do usuário do `.deb` (`~/.local/share/mitomagia`) separada da cópia local; 218 testes | (este commit) |
