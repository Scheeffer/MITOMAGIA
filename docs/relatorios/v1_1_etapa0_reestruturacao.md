# v1.1 · Etapa 0 — Reestruturação do repositório para iniciantes

| | |
| --- | --- |
| Data | 29/11/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa 0 |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Inventário (Passo 1) aprovado em 29/11/2026, com ajustes nas decisões; etapa aprovada em 30/11/2026, com as 4 correções da seção 5 |

## 1. Objetivo

Deixar o repositório legível para um estudante no início do curso de programação, sem mexer no código:
- o README responde sozinho às 6 perguntas do leitor;
- os prompts ficam em subpastas;
- os relatórios de cada etapa ficam em `docs/relatorios/`;
- há um plano de imagens;
- todos os textos foram revisados e conferidos com o código.

**Decisões do autor no inventário:**
- citar o Claude Code nas ferramentas e nos créditos;
- o repositório passa a ser a versão oficial do Documento de Projeto e da Modelagem;
- tirar o CC0 de todos os documentos agora;
- o prompt atual vira `02_finalizacao_reestruturacao_v1_1.md`.

O logo fica no topo do Documento de Projeto quando existir.

## 2. O que foi feito

### 2.1 Árvore final (fora de `src/` e `testes/`, que não mudaram)

```
MITOMAGIA/
├── README.md                         reescrito
├── CLAUDE.md                         estrutura de pastas atualizada
├── CMakeLists.txt  .mcp.json  .gitignore  .gitattributes   sem mudança
├── dados/
│   ├── cartas.txt  herois.txt        sem mudança
│   └── FORMATO.md                    conferido, sem mudança
├── docs/
│   ├── DOCUMENTO_DE_PROJETO.md       revisado (versão 1.1)
│   ├── MODELAGEM_UML.md              revisado, com os 7 diagramas
│   ├── CHECKLIST_V1.md               corrigido
│   ├── ROTEIRO_APRESENTACAO.md       corrigido
│   ├── STATUS_E_ROADMAP.md           reescrito, sem conteúdo datado
│   ├── imagens/
│   │   └── LEIAME.md                 novo: lista das imagens a produzir
│   ├── prompts/
│   │   ├── LEIAME.md                 novo: índice e ordem de uso
│   │   ├── desenvolvimento/
│   │   │   ├── 01_desenvolvimento_v1.md                 movido
│   │   │   └── 02_finalizacao_reestruturacao_v1_1.md    movido e renomeado
│   │   └── imagem/
│   │       └── arte_do_jogo_gemini.md                   só o caminho da capa e do logo
│   ├── relatorios/
│   │   ├── LEIAME.md                 novo: índice
│   │   ├── v1_0_etapa1_modelo.md
│   │   ├── v1_0_etapa2_persistencia.md
│   │   ├── v1_0_etapa3_interface.md
│   │   ├── v1_0_etapa4_fechamento.md
│   │   ├── v1_0_extra_testes_e_equilibrio.md
│   │   └── v1_1_etapa0_reestruturacao.md   este relatório
│   └── uml/                          sem mudança (.asta, script e 7 PNGs)
└── recursos/
    ├── recursos.qrc                  sem mudança
    └── arte/
        ├── LEIAME.md  CREDITOS.md    sem CC0
        ├── cartas/.gitkeep           fica até a Etapa E
        └── herois/.gitkeep           fica até a Etapa E
```

### 2.2 O que saiu, o que foi juntado e o que mudou

- **Saiu:** `dados/.gitkeep`, porque a pasta já tem arquivos.
- **Movidos:** os dois prompts de desenvolvimento, para `docs/prompts/desenvolvimento/`. O deste pedido também foi renomeado.
- **Separado:** a parte datada do `STATUS_E_ROADMAP.md` saiu dele e foi para o relatório `v1_0_extra_testes_e_equilibrio.md`: o estado do git, os testes de 29/11, o bug corrigido, os 7 achados e a matriz de equilíbrio. O status ficou com o estado da v1.1 por etapa e o roteiro de versões.
- **Novos:** os 3 índices (`relatorios/`, `prompts/`, `imagens/`) e os 6 relatórios.

### 2.3 Caminhos novos (valem nas próximas etapas)

| O quê | Caminho |
| --- | --- |
| Este prompt | `docs/prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md` |
| Prompt da v1 | `docs/prompts/desenvolvimento/01_desenvolvimento_v1.md` |
| Os 7 achados e a matriz de equilíbrio de 29/11 (Etapas A e B) | `docs/relatorios/v1_0_extra_testes_e_equilibrio.md`, seção 5 |
| Relatórios das próximas etapas | `docs/relatorios/v1_1_etapaA_achados.md`, `…etapaB_equilibrio.md`, `…etapaC_regras_e_opcoes.md`, `…etapaD_pacote.md`, `…etapaE_arte.md`, `…etapaF_fechamento.md` |
| Imagens da documentação | `docs/imagens/` (a lista está no `LEIAME.md` dela) |
| Status, checklist, roteiro, Documento, Modelagem e `FORMATO.md` | Mesmos nomes de antes |

### 2.4 Imagens que você precisa produzir

Estão listadas em [docs/imagens/LEIAME.md](../imagens/LEIAME.md). Por enquanto, o README e a Modelagem só mostram os diagramas UML, que já existem.

| Imagem | Como fazer | Pasta e nome |
| --- | --- | --- |
| Capa | Prompt `capa.png` de `arte_do_jogo_gemini.md` | `docs/imagens/capa.png` |
| Logo | Prompt `logo.png` | `docs/imagens/logo.png` |
| 20 cartas e 9 heróis | Prompts das seções "Cartas" e "Heróis" | `recursos/arte/cartas/<id>.png` e `recursos/arte/herois/<personagem>.png` (Etapa E) |
| 7 capturas de tela | Jogo com `--semente 251`, Zeus, só a janela, depois das Etapas A a C | `docs/imagens/tela_1_menu.png` … `tela_7_regras.png` (momento de cada uma no `LEIAME.md`) |

### 2.5 Relatórios criados

| Relatório | Origem |
| --- | --- |
| Etapas 1 a 4 da v1 | **Originais**, tirados do histórico da sessão do Claude Code e reorganizados no modelo único, com a lista de arquivos e o commit |
| Extra (28 e 29/11) | **Montado** a partir das mensagens originais e da parte datada do antigo status |
| Etapa 0 da v1.1 | Este |

Nenhum precisou ser reconstruído só pelo `git log`.

### 2.6 Correções de texto, por arquivo

| Arquivo | Correções |
| --- | --- |
| `README.md` | Reescrito na ordem das 6 perguntas: o que é, por que existe, ferramentas, como baixar e compilar, pastas e por onde ler o código, próximas versões. Entraram o glossário, o diagrama 1 e o Claude Code nas ferramentas e nos créditos. Saiu a contagem de testes, que muda a cada etapa. Os testes pela linha de comando agora rodam de dentro de `build/`, porque gravam arquivos de teste na pasta atual |
| `CLAUDE.md` | Na estrutura de pastas, o `recursos.qrc` aparece em `recursos/` e não em `recursos/arte/` (era um erro), mais o `FORMATO.md` e as subpastas de `docs/`. As regras não mudaram |
| `docs/DOCUMENTO_DE_PROJETO.md` | A nota do topo diz que este é o arquivo oficial; versão 1.1 no histórico de revisões; RNF07 sem CC0. Na seção 8, as colunas do `historico.txt` incluem a classe do jogador, como no `RegistroPartida`. Na seção 10, um link para a checklist. Texto do glossário (Dracma), nomes das inspirações ("Magic: The Gathering", "Yu-Gi-Oh!") e ordem dos autores do livro de Qt (Blanchette; Summerfield). As tabelas 5.3 e 6 não foram tocadas |
| `docs/MODELAGEM_UML.md` | A nota do topo diz que este é o arquivo oficial; os desvios vão para a "seção 7.1". Os diagramas 1, 3, 4, 5, 6 e 7 foram postos nas seções certas (o 2 já estava) |
| `docs/CHECKLIST_V1.md` | 142 vira 143 verificações; o Astah não está mais pendente (`bf10d89`); "próprias ou CC0" vira "próprias ou de domínio público"; "números entre colchetes" vira "nomes"; link para o relatório da Etapa 4 |
| `docs/ROTEIRO_APRESENTACAO.md` | 142 vira 143 (2 lugares). Os 23 links `arquivo:linha` foram conferidos e todos apontam para a linha certa |
| `docs/STATUS_E_ROADMAP.md` | Reescrito sem o estado do git nem os resultados de um dia; mostra as etapas da v1.1 e o roteiro de versões |
| `recursos/arte/LEIAME.md` | Sem CC0; "dracmas" vira "Dracmas" |
| `recursos/arte/CREDITOS.md` | Sem CC0 nas licenças possíveis |
| `dados/FORMATO.md` | Conferido com o `Catalogo.cpp` e o `Opcoes.cpp` (custo de 0 a 10, vida ≥ 1, 10 ou 11 colunas, chave `pausaIA`). Sem mudança |
| Prompts | Só caminhos: no `02`, a linha "Como usar", o caminho do `01` e onde estão os achados e a matriz; no de imagem, a pasta da capa e do logo. O `01` não precisou de mudança |

**Conferência com o código:**
- os 131 métodos, os 73 atributos e as constantes citados na `MODELAGEM_UML.md` existem no código;
- os números de vida, escudo e poder do README batem com `dados/herois.txt`;
- os controles do README batem com a `TelaPartida` (Esc, botão direito e clique em área vazia cancelam a seleção).

## 3. Como testar

O jogo não mudou: nenhum arquivo de código foi tocado.
- Abra o `README.md` numa prévia de Markdown (no GitHub, depois do push, ou no VS Code). Clique nos itens do sumário e nos links: todos abrem um arquivo que existe.
- Confira que os diagramas 1 e 2 aparecem no README e os 7 aparecem na Modelagem.
- Abra `docs/relatorios/LEIAME.md` e `docs/prompts/LEIAME.md` e siga os links.

## 4. Build e testes

- Build pelo Qt Creator (Debug2, kit MinGW 64-bit): 0 erros e 0 avisos, igual a antes.
- `mitomagia_testes`: 143 verificações, 0 falhas, igual a antes.
- **Links:** todos os 141 links relativos dos `.md` apontam para arquivos (e seções) que existem.
- **Código intacto.** O `git diff --name-only` mostra só textos e os arquivos movidos ou apagados:

```
CLAUDE.md
README.md
dados/.gitkeep
docs/CHECKLIST_V1.md
docs/DOCUMENTO_DE_PROJETO.md
docs/MODELAGEM_UML.md
docs/ROTEIRO_APRESENTACAO.md
docs/STATUS_E_ROADMAP.md
docs/prompts/01_desenvolvimento_v1.md
docs/prompts/imagem/arte_do_jogo_gemini.md
docs/prompts/prompt_finalizacao_reestruturacao.md
recursos/arte/CREDITOS.md
recursos/arte/LEIAME.md
```

Mais os arquivos novos (ainda não rastreados pelo git): os dois prompts em `docs/prompts/desenvolvimento/`, os 3 `LEIAME.md` e os 6 relatórios. Nenhum arquivo de `src/`, `testes/`, `CMakeLists.txt`, `dados/*.txt`, `recursos/recursos.qrc` ou `docs/uml/` aparece.

## 5. Desvios da UML e pendências

**Desvios da UML:** nenhum. Nenhum diagrama do Astah precisa ser gerado de novo.

**Divergências levadas ao autor** (mexiam em conteúdo técnico ou em seções protegidas). Ele aprovou as 4 propostas, e elas foram aplicadas no `DOCUMENTO_DE_PROJETO.md` antes do commit, com registro no histórico de revisões:
1. **Seção 6 do Documento, frase de abertura:** diz "11 Criaturas (6 Monstros, 5 Lacaios) e 9 Feitiços". A tabela, o `cartas.txt` e os testes têm **12 Criaturas (6 Monstros, 6 Lacaios) e 8 Feitiços**. Proposta: corrigir só a frase, sem tocar na tabela.
2. **Glossário do Documento (1.3), "Gatilho":** cita só "ao entrar em campo, ao morrer". O código e a UML têm 4 (`AoJogar`, `AoEntrarEmCampo`, `AoMorrer`, `EnquantoNaMesa`). Proposta: completar o glossário com "ao jogar (feitiços)" e "enquanto estiver na mesa", sem mudar a seção 5.5.
3. **RN19 (raridade):** diz que a raridade é "apenas estética na v1 (bordas e detalhes em ouro ou diamante)", mas não existe raridade no código nem nos dados. Proposta: "Na v1 não há raridade; a raridade funcional está no backlog".
4. **Seção 11, item 2 ("Revisar a modelagem UML"):** foi feito na Etapa 4 da v1, com as seções 3 a 6 reescritas pelo código final e os diagramas regerados. Proposta: marcar como concluído. O item 1 (catálogo) fecha na Etapa B.

**Pendências:**
- A linha "Arte" dos créditos do README ainda diz "imagens próprias ou de licença livre (domínio público)". O prompt manda atualizá-la na Etapa E, junto com a autorização do professor para a arte gerada por IA.
- Imagens: capa, logo, arte e capturas (seção 2.4).
- Pasta local `build/` (24 MB, ignorada pelo git): é a configuração Debug antiga do Qt Creator e pode ser apagada quando você quiser.

## 6. Commit

```
Etapa 0 da v1.1: reestruturação da documentação para iniciantes

- README reescrito: o que é, por que existe, ferramentas, como compilar,
  pastas, por onde ler o código, próximas versões e glossário
- docs/relatorios/ com os relatórios da v1 e o índice
- docs/prompts/ em subpastas (desenvolvimento/, imagem/) com índice
- docs/imagens/ com a lista das imagens a produzir
- STATUS_E_ROADMAP sem conteúdo datado (foi para o relatório extra)
- textos revisados e conferidos com o código; CC0 retirado; 143 testes
- nenhum arquivo de código alterado
```
