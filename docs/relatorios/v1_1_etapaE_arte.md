# v1.1 · Etapa E — Arte e imagens do repositório

| | |
| --- | --- |
| Data | 04/12/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa E |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Amostra (N1 e Hércules) e etapa aprovadas pelo autor em 04/12/2026 |

## 1. Objetivo

Colocar no jogo as imagens geradas pelo autor no Google Gemini (20 cartas e 9 heróis), no formato do [guia da arte](../../recursos/arte/LEIAME.md), registrar a origem de cada uma e pôr a capa e o logo no README e na documentação.

**Respostas do autor:**
- **Capa e logo:** em PNG, para manter a qualidade.
- **Arte por IA:** o professor autorizou o uso de imagens geradas por IA. Ficou registrado com a data de 04/12/2026.
- **Datas dos créditos:** as datas em que cada imagem entrou no git.

## 2. O que foi feito

### 2.1 Conferência das imagens entregues

| Imagens | Como chegaram | Problema |
| --- | --- | --- |
| 20 cartas | Nomes certos; JPEG 1376×768 (16:9), de 480 a 790 KB | Formato, proporção e peso |
| Zeus e Poseidon | PNG 256×256, 119 e 131 KB | Nenhum: já estavam prontos |
| Outros 7 heróis | Nomes certos, com acento; JPEG 1024×1024, cerca de 750 KB | Formato e peso |
| Capa e logo | JPEG 1584×672 e 1024×1024 | Formato e peso |

Nenhuma imagem faltava, e nenhum nome estava errado.

### 2.2 Script de corte e redução

[`recursos/arte/preparar_arte.ps1`](../../recursos/arte/preparar_arte.ps1):
- usa só o PowerShell e o `System.Drawing` do Windows (o Pillow, do Python, não está instalado, e nada foi instalado);
- corta a partir do centro na proporção certa e reduz com interpolação bicúbica;
- grava PNG RGB de 24 bits: cartas em 2:1 com 400×200, heróis com 256×256, capa com 1200 px de largura sem corte e logo com 512×512;
- avisa quando um arquivo passa de 200 KB;
- aceita `-Somente N1` para refazer uma imagem só.

A primeira versão gravava com canal de transparência, e 7 cartas passavam um pouco de 200 KB (de 201 a 207 KB). Em 24 bits, sem perda de qualidade, todas ficaram abaixo.

**Originais:** foram movidos para `arte_originais/` (`cartas/`, `herois/` e `documentacao/`), uma pasta ignorada pelo git. Eles continuam no seu computador e no histórico do git (commits `405aa18` e `e02a891`), mas saem do `recursos/arte/`. Assim, o `.qrc` não embute mais os 15 MB de JPEG. Os `.gitkeep` das duas pastas de arte saíram, porque elas agora têm arquivos.

### 2.3 Resultado

| Imagens | Tamanho | Peso |
| --- | --- | --- |
| 20 cartas | 400×200 PNG | 140 a 195 KB |
| 9 heróis | 256×256 PNG | 119 a 160 KB |
| Capa | 1200×509 PNG | 1,4 MB (exceção combinada: PNG pela qualidade) |
| Logo | 512×512 PNG | 297 KB |

A conferência final contra o guia (nome exato com acento, PNG, proporção e peso) não encontrou problema em nenhuma das 29 imagens do jogo. O `mitomagia.exe` (Debug) caiu de 30 MB para 16 MB.

### 2.4 Regras, créditos e documentos

- [`recursos/arte/LEIAME.md`](../../recursos/arte/LEIAME.md): a seção de regras aceita arte gerada por IA, registra a autorização e diz de onde vêm os prompts. A seção "Como colocar no jogo" ensina a usar o script.
- [`recursos/arte/CREDITOS.md`](../../recursos/arte/CREDITOS.md): as 29 linhas foram preenchidas, mais a capa e o logo. Cada uma traz:
  - autor do prompt;
  - ferramenta e data (30/11/2026 para N1 a N5, 04/12/2026 para o resto);
  - licença: "gerada por IA, uso autorizado pelo professor";
  - o que o script fez.
- `docs/DOCUMENTO_DE_PROJETO.md`, versão 1.4: o **RNF07** aceita arte gerada por IA com a autorização do professor (04/12/2026).
- `docs/CHECKLIST_V1.md`: o **critério 3** e o **RNF07** passaram a ✅, com a evidência e como conferir. Agora os 7 critérios estão atendidos.
- `README.md`:
  - a **capa** no topo;
  - o **retrato** de um herói por classe (Zeus, Perseu e Cronos) na tabela das classes;
  - **três cartas** de exemplo (Hoplita, Raio e Talos);
  - a linha "Arte" dos créditos (Google Gemini e autorização do professor).
- `docs/DOCUMENTO_DE_PROJETO.md`: o **logo** no topo.
- `docs/imagens/LEIAME.md`: a capa e o logo como "pronta"; as capturas continuam na lista.
- `CLAUDE.md` e `.gitignore`: a pasta `arte_originais/`.
- `docs/STATUS_E_ROADMAP.md`, o índice dos relatórios e este relatório.

## 3. Como testar na interface

1. No Qt Creator, **Build → Run CMake**, e compile.
2. Jogar → a seleção de herói mostra os **9 retratos**.
3. Escolha o Zeus. O mulligan, a mão e a mesa mostram a arte de cada carta, e os botões dos heróis mostram o retrato na partida.
4. Para refazer uma imagem: ponha o original em `arte_originais/cartas/<id>.jpg` e rode `powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1 -Somente <id>`.

**Conferido pela interface, com a semente 251:**
- os 9 retratos na seleção, inclusive Hércules, Jasão e Hiperião, de nome com acento;
- a arte das 3 cartas do mulligan;
- a arte da mão e da mesa, depois de jogar o Hoplita;
- os retratos nos botões dos heróis.

**Imagens que continuam com o desenho provisório:** nenhuma. O `historico.txt` não mudou e nenhum `opcoes.txt` foi criado.

## 4. Build e testes

- **CMake e build:** o CMake rodou de novo pelo Qt Creator, e o build terminou com 0 erros e 0 avisos.
- **`mitomagia_testes`:** 161 verificações, 0 falhas.
- **Código:** nenhum arquivo de `src/`, `testes/`, `dados/*.txt` nem o `recursos.qrc` mudou.
- **Links e imagens dos `.md`:** os 175 apontam para arquivos que existem. O verificador agora também confere as imagens em HTML (`<img src>`).

## 5. Desvios da UML e pendências

**Desvios da UML:** nenhum. Só imagens e textos mudaram.

**Pendências:**
- **Capturas de tela:** as 7 da lista em [docs/imagens/LEIAME.md](../imagens/LEIAME.md) ainda faltam. Agora que a arte e a Tela de Regras existem, é o momento de tirá-las. Quando estiverem na pasta, eu as ponho no README e na seção 7 do Documento.
- **Pacote de reserva:** gere de novo (alvo `pacote`) para ele levar a arte nova. Fica na regressão da Etapa F.
- **Roteiro:** o ponto fraco "se a arte ainda não estiver pronta, as cartas usam o placeholder" deixou de valer. Sai na revisão da Etapa F.
- **Origem das imagens do Zeus e do Poseidon:** registrei o mesmo autor e a mesma ferramenta das outras, pela data em que entraram no git. Confira se foram feitas do mesmo jeito.

## 6. Commit

```
Etapa E da v1.1: arte das cartas e dos heróis e imagens do README

- 20 cartas (400x200) e 9 heróis (256x256) em PNG, abaixo de 200 KB,
  cortados e reduzidos por recursos/arte/preparar_arte.ps1 (System.Drawing)
- originais grandes movidos para arte_originais/ (ignorada pelo git)
- CREDITOS.md preenchido; LEIAME da arte, RNF07 (Documento 1.4) e checklist
  com a arte gerada por IA autorizada pelo professor
- capa, retratos e cartas no README; logo no Documento de Projeto
```
