# Prompts

Um **prompt** é o texto de instruções enviado a uma ferramenta de IA. Esta pasta guarda os prompts usados no projeto, como registro do que foi pedido. Eles não são reescritos depois de usados; só os caminhos e links são corrigidos quando um arquivo muda de lugar.

| Subpasta | O que tem |
| --- | --- |
| [desenvolvimento/](desenvolvimento/) | Prompts enviados ao Claude Code para escrever e revisar o código e a documentação |
| [imagem/](imagem/) | Prompts enviados ao Google Gemini para gerar a arte do jogo e as imagens do repositório |

## Ordem de uso

| # | Prompt | Desde | Para quê |
| --- | --- | --- | --- |
| 1 | [desenvolvimento/01_desenvolvimento_v1.md](desenvolvimento/01_desenvolvimento_v1.md) | 28/11/2026 | Desenvolver a v1 em 4 etapas, do build ao fechamento |
| 2 | [imagem/arte_do_jogo_gemini.md](imagem/arte_do_jogo_gemini.md) | 29/11/2026 | Gerar as 20 cartas, os 9 heróis, a capa e o logo |
| 2b | [imagem/contexto_gemini.md](imagem/contexto_gemini.md) | 30/11/2026 | Contexto anexado na primeira mensagem de cada conversa no Gemini, com o estilo e as regras das imagens da v1.1 |
| 3 | [desenvolvimento/02_finalizacao_reestruturacao_v1_1.md](desenvolvimento/02_finalizacao_reestruturacao_v1_1.md) | 29/11/2026 | Reestruturar o repositório e finalizar a v1.1 (Etapas 0 e A a F) |
| 4 | [desenvolvimento/03_acabamento_v1_2.md](desenvolvimento/03_acabamento_v1_2.md) | 05/12/2026 | Desenvolver a v1.2 em 7 etapas: ícone, fundos, balões, deck de 20, pacote zipado, UML e documentos, e regressão |
| 5 | [imagem/arte_v1_2_gemini.md](imagem/arte_v1_2_gemini.md) | 05/12/2026 | Gerar os 2 fundos e a arte das 20 cartas novas. As cartas foram geradas no site do Gemini pelo Claude, usando o navegador, com os prompts deste arquivo |
| 6 | [desenvolvimento/03_anexo_cartas_novas.md](desenvolvimento/03_anexo_cartas_novas.md) | 05/12/2026 | As 20 cartas novas aprovadas pelo autor, entrada da Etapa 4. Dez números mudaram depois, no equilíbrio ([relatório](../relatorios/v1_2_etapa4_deck20.md)) |

O resultado de cada etapa pedida nos prompts de desenvolvimento está em [docs/relatorios/](../relatorios/LEIAME.md).
