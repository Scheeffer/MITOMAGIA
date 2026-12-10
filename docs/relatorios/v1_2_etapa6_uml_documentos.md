# v1.2 · Etapa 6 — UML completa e documentos

| | |
| --- | --- |
| Data | 10/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 6 |
| Situação | Aprovada pelo autor em 10/12/2026, com a publicação da v1.2 no GitHub (seção 6) |

## 1. Objetivo

A UML e todos os documentos descrevem o código final da v1.2, numa linguagem que um aluno no início de POO entende. Nenhuma linha do código do jogo mudou nesta etapa.

## 2. O que foi feito

### 2.1 UML

O rascunho de `docs/uml/rascunho_v1_2/` foi conferido, corrigido e colocado no lugar. A pasta do rascunho saiu do repositório.

| Arquivo | O que é |
| --- | --- |
| [`docs/MODELAGEM_UML.md`](../MODELAGEM_UML.md) | Reestruturado: como ler, 10 diagramas menores, uma jogada passo a passo, uma ficha por classe, DP12 e DP13 |
| [`docs/uml/HISTORICO_DA_MODELAGEM.md`](../uml/HISTORICO_DA_MODELAGEM.md) | Novo: o que mudou em cada etapa, e por quê. As 32 linhas da antiga seção 7.1 estão nele |
| [`docs/uml/gerar_uml_astah.js`](../uml/gerar_uml_astah.js) | Os mesmos dados da modelagem, para gerar os diagramas no Astah |

**Como conferi.** Um programa à parte (fora do repositório) lê os `.h` e compara cada membro com a ficha: visibilidade, nome, tipos, valor padrão, `const`, virtual, `override`, sinal e slot. Depois, cruzei a contagem com a ferramenta de símbolos do Qt Creator em 6 arquivos (`Partida`, `Jogador`, `Catalogo`, `Historico`, `JanelaPrincipal` e `TelaPartida`): os números são iguais.

| O que foi comparado | Resultado |
| --- | --- |
| Classes | 36 no código, 36 fichas, 36 no script |
| Membros | 648 (315 públicos), todos iguais |
| Relações | 75, iguais no documento e no script; multiplicidades conferidas com os atributos |
| Enumerações | 12, com os mesmos valores no código, no documento e no script |
| Funções livres | Todas na seção 5.3 |

**Divergências encontradas no rascunho.** Em todas, valeu o código:

| Onde | O que estava | O que ficou |
| --- | --- | --- |
| `Catalogo` | Constantes do deck com 5 e 5 | `TAMANHO_DECK = 20`, 10 neutras e o resto da classe (Etapa 4) |
| `Historico` | Sem `podeGravar` | Incluído (Etapa 5) |
| `JanelaPrincipal` | Sem `conferirGravacao`, `avisarSemGravacao` e `avisouSemGravacao` | Incluídos (Etapa 5) |
| `JanelaPrincipal` | Destrutor sem `«override»` | Corrigido na ficha; o script já estava certo |
| `TelaPartida` — `Carta` | Ligação ausente | Associação `0..*` (`cartasAntes`), no documento e no script |
| Funções livres | Sem os três `operator<<` | Incluídos |
| Camadas | Persistência "grava o `historico.txt`" | Ela lê e grava o `historico.txt` e o `opcoes.txt` |

**Regras interpretadas.** As 12 regras que estavam no fim da modelagem são regras do jogo, não de classes. Foram para a [seção 5.9 do Documento de Projeto](../DOCUMENTO_DE_PROJETO.md#59-regras-interpretadas), com um link no histórico.

### 2.2 Documentos

| Arquivo | O que mudou |
| --- | --- |
| [`DOCUMENTO_DE_PROJETO.md`](../DOCUMENTO_DE_PROJETO.md) | Versão 1.5: deck de 20 (RF03, RN02), as 40 cartas, balões e fundos, seção 5.9, aviso de gravação, backlog com "Alvos mais seguros" e "Deck de 30". A tabela das cartas foi comparada com o `cartas.txt`: 40 de 40 iguais |
| [`ROTEIRO_APRESENTACAO.md`](../ROTEIRO_APRESENTACAO.md) | Todos os links `arquivo:linha` conferidos (5 corrigidos); 218 verificações; itens novos de POO (`TelaComFundo`, `EventoBatalha`, `executarAcaoAutomatica`); 3 perguntas prováveis novas |
| [`README.md`](../../README.md) | Seção 4.1 "Só jogar" (baixar o `.zip`), o que há de novo, pistas dos easter eggs sem entregar como achá-los (pedido do autor), pacote, estrutura de pastas, diagramas novos e créditos |
| [`CLAUDE.md`](../../CLAUDE.md) | Deck 20, 40 cartas, 10 diagramas, DP12 e DP13, pastas novas e o `.bat` novo |
| [`STATUS_E_ROADMAP.md`](../STATUS_E_ROADMAP.md) | Situação das etapas e o cronograma planejado e realizado |
| [`imagens/LEIAME.md`](../imagens/LEIAME.md) | Lista de 9 capturas para a Etapa 7, com a semente 14174, os fundos e os balões |
| [`CHECKLIST_V1.md`](../CHECKLIST_V1.md) | Nota no topo: é o registro da v1 |
| [`prompts/LEIAME.md`](../prompts/LEIAME.md) e [`CREDITOS.md`](../../recursos/arte/CREDITOS.md) | O prompt da v1.2, o anexo e os prompts de imagem; as cartas novas geradas no site do Gemini pelo Claude, usando o navegador |

O `recursos/arte/LEIAME.md` já tinha sido atualizado na Etapa 4.

### 2.3 Busca por números e nomes antigos

Busquei `10 cartas`, `deck de 10`, `20 cartas`, `7 diagramas`, `1.0`, `251`, `mitomagia.exe`, `MITOMAGIA_pacote`, `29 imagens`, `21 classes` e `161`. Fora de `docs/relatorios/` e `docs/prompts/`, que são registros e não se reescrevem, sobrou só isto:

| Ocorrência | Por que fica |
| --- | --- |
| `10 cartas` no limite da mão (RN28, Tela de Regras e testes) | É outra regra, que continua valendo |
| `10 cartas neutras` (RF03, RN02, README, roteiro e testes) | A metade do deck novo |
| `20 cartas` (README, Documento, STATUS, créditos e testes) | O deck de 20 ou as 20 cartas novas |
| `deck de 10` e `20 cartas` na tabela de versões e no histórico de revisões do Documento, e na seção 5.2 | Contam o que era a v1 |
| `CHECKLIST_V1.md` inteiro | Registro da v1, com a nota no topo |
| `7 diagramas` e `21 classes` no histórico da modelagem | Dizem o que mudou |
| `MITOMAGIA.exe` | O nome atual do executável, em maiúsculas |
| `1.0` no histórico de revisões do Documento, no script do Astah e em 5 constantes da interface | A versão 1.0 do documento e números de posição e opacidade |

`251`, `MITOMAGIA_pacote` e `29 imagens` não aparecem mais.

## 3. Diagramas do Astah

Os 10 diagramas foram gerados no Astah UML 12 instalado neste computador, com o script do repositório: `OK: 36 classes, 12 enums, 82 relacoes.`, `Avisos: 0`.

| | Antes | Agora |
| --- | --- | --- |
| `docs/uml/MITOMAGIA.asta` | 7 diagramas | 10 diagramas |
| `docs/uml/diagramas/` | 7 PNG | 10 PNG, com os nomes da [seção 2 da modelagem](../MODELAGEM_UML.md#2-os-10-diagramas) |

**Como gerei, sem abrir a janela do Astah:**
- a API do Astah rodou o `gerar_uml_astah.js` com o mesmo motor de JavaScript do *Script Editor*;
- o `astah-command` do próprio Astah exportou os PNG.

**O que ajustei no script, depois de olhar cada imagem.** No 2, no 4, no 5, no 9 e no 10, havia linhas passando por cima de caixas, e no 3, dois nomes um sobre o outro:
- mudei a ordem e a posição de algumas caixas;
- o script ganhou a opção `dobras`, que leva uma linha por pontos definidos, para contornar as caixas.

Assim, quem gerar de novo recebe os diagramas já arrumados. Os dados (classes, membros e relações) não mudaram.

O `.asta` antigo só tinha os 7 diagramas gerados pelo script anterior, sem nada feito à mão. Ele e os PNG antigos continuam no histórico do Git.

## 4. Build e testes

Só documentos mudaram. Mesmo assim, repeti: Debug compila com 0 erros e 0 avisos, e as 218 verificações passam no Debug e no Release. O `.zip` da Etapa 5 continua valendo: nada do que entra nele mudou.

**Links:** 331 conferidos, e também as âncoras. Nenhum quebrado.

## 5. Classes conferidas

| Classe | Membros | Públicos | Conferida |
| --- | --- | --- | --- |
| `Partida` | 61 | 38 | sim |
| `Jogador` | 40 | 27 | sim |
| `JogadorHumano` | 4 | 4 | sim |
| `JogadorIA` | 16 | 4 | sim |
| `LogPartida` | 4 | 3 | sim |
| `GeradorAleatorio` | 6 | 4 | sim |
| `EventoBatalha` | 11 | 7 | sim |
| `Heroi` | 23 | 15 | sim |
| `Tesouro` | 17 | 11 | sim |
| `ModificadorRenda` | 10 | 7 | sim |
| `PilhaDeCartas` | 16 | 13 | sim |
| `Mesa` | 12 | 10 | sim |
| `Carta` | 27 | 20 | sim |
| `Criatura` | 39 | 28 | sim |
| `Feitico` | 7 | 7 | sim |
| `Atributos` | 7 | 5 | sim |
| `Efeito` | 21 | 13 | sim |
| `Alvo` | 16 | 14 | sim |
| `Catalogo` | 31 | 12 | sim |
| `Historico` | 11 | 10 | sim |
| `RegistroPartida` | 16 | 9 | sim |
| `Opcoes` | 15 | 9 | sim |
| `JanelaPrincipal` | 34 | 4 | sim |
| `TelaComFundo` | 10 | 1 | sim |
| `TelaMenu` | 8 | 5 | sim |
| `TelaRegras` | 7 | 2 | sim |
| `TelaSelecaoHeroi` | 10 | 3 | sim |
| `TelaMulligan` | 15 | 4 | sim |
| `TelaPartida` | 92 | 5 | sim |
| `TelaResultado` | 11 | 4 | sim |
| `TelaHistorico` | 13 | 3 | sim |
| `WidgetCarta` | 22 | 6 | sim |
| `BalaoDeValor` | 5 | 1 | sim |
| `BalaoDeFala` | 7 | 4 | sim |
| `RotuloClicavel` | 3 | 2 | sim |
| `DialogoManual` | 1 | 1 | sim |

`TelaComFundo`, `RotuloClicavel` e as outras classes de interface têm poucos membros públicos porque o resto é protegido, slot privado ou widget interno. Nas telas, os widgets e os auxiliares privados aparecem só pelo nome na ficha, e esses nomes também foram conferidos.

## 6. Desvios da UML e pendências

**Desvios:** nenhum. A modelagem reflete o código.

**Publicação.** Em 10/12/2026, a pedido do autor, a tag `v1.2` e a [Release](https://github.com/Scheeffer/MITOMAGIA/releases/tag/v1.2) foram criadas, com o `MITOMAGIA_v1.2_windows.zip`. O prompt previa a tag só no fim da Etapa 8; o autor antecipou.

**Pendências:**
1. **Repositório privado:** só quem tem acesso a ele consegue baixar o `.zip` e abrir os links do README e do LEIAME. Para o público, o autor precisa mudar a visibilidade no GitHub.
2. **Modelo da T8, da T9 e da T10:** os créditos dizem Nano Banana 2; confirme (pendência da Etapa 4).

## 7. Commit sugerido

```
Etapa 6 da v1.2: UML em fichas e documentos atualizados

- MODELAGEM_UML.md reestruturado para iniciantes: 10 diagramas menores, uma
  ficha por classe, DP12 e DP13; 36 classes, 648 membros e 75 relações
  conferidos com o código
- HISTORICO_DA_MODELAGEM.md com o que mudou em cada etapa; pasta do rascunho
  removida
- Script do Astah com os mesmos dados e linhas que contornam as caixas;
  MITOMAGIA.asta e os 10 PNG gerados de novo
- Documento de Projeto 1.5: deck de 20, as 40 cartas e as regras interpretadas
- Roteiro com os links conferidos e os itens novos de POO
- README, CLAUDE.md, status, créditos, prompts e lista de capturas na v1.2
- Pistas dos easter eggs no README
```
