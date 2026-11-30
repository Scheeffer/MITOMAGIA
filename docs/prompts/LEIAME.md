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
| 3 | [desenvolvimento/02_finalizacao_reestruturacao_v1_1.md](desenvolvimento/02_finalizacao_reestruturacao_v1_1.md) | 29/11/2026 | Reestruturar o repositório e finalizar a v1.1 (Etapas 0 e A a F) |

O resultado de cada etapa pedida nos prompts de desenvolvimento está em [docs/relatorios/](../relatorios/LEIAME.md).
