# v1.2 · Etapa 1 — Ícone, executável sem console e versão 1.2

| | |
| --- | --- |
| Data | 05/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 1 |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 05/12/2026, com o ícone da janela trocado para o `.ico` |

## 1. Objetivo

Dar ao jogo cara de programa pronto:
- ícone na janela, na barra de tarefas, no Alt+Tab e no arquivo `MITOMAGIA.exe`;
- versão 1.2.0 em Propriedades → Detalhes;
- build Release sem a janela preta de console.

## 2. O que foi feito

### 2.1 Versão com uma única fonte

- **`CMakeLists.txt`:** `project(MITOMAGIA VERSION 1.2 LANGUAGES CXX)`. É o único lugar com o número da versão.
- **Recurso do Windows:** o modelo novo [`recursos/mitomagia.rc.in`](../../recursos/mitomagia.rc.in) recebe o nome e a versão do `project()` por `configure_file`. O `mitomagia.rc` gerado fica na pasta de build e tem:
  - o ícone do arquivo: `IDI_ICON1` com o `recursos/icone/mitomagia.ico`;
  - um `VERSIONINFO` em português do Brasil: produto "MITOMAGIA", descrição "MITOMAGIA — jogo de cartas (projeto de POO, IFSC)", versão 1.2.0, "© 2026 Henzo Gabriel Scheeffer" e nome original `MITOMAGIA.exe`.
- **Terceiro número:** `VERSION 1.2` não tem o número de correção. O CMake usa 0 quando ele falta, então o Windows mostra 1.2.0. Se um dia o `project()` disser `1.2.1`, o recurso acompanha.
- **Texto do jogo:** nenhuma tela mostra a versão hoje, então não acrescentei nada à interface (layout e telas estão fora do escopo).

### 2.2 Nome do arquivo e ícone da janela

- **Nome:** `OUTPUT_NAME ${PROJECT_NAME}`. O alvo continua `mitomagia`, e o arquivo gerado se chama `MITOMAGIA.exe`.
- **Ícone da janela:** em [`src/main.cpp`](../../src/main.cpp), `aplicacao.setWindowIcon(QIcon(CAMINHO_ICONE))`, com a constante `CAMINHO_ICONE = ":/icone/mitomagia.ico"`.
- **`.qrc`:** [`recursos/recursos.qrc`](../../recursos/recursos.qrc) ganhou `<file>icone/mitomagia.ico</file>`.
- **Por que o `.ico` e não o PNG:** o requisito 3 pedia o `mitomagia.png`. Com ele, o Qt reduzia a imagem de 256 px inteira, com a coroa de louros, para os 16 px da barra de título e os 32 px da barra de tarefas. O `.ico` tem uma imagem por tamanho, e nos tamanhos pequenos a arte é só a carta com o raio. Mostrei as duas versões lado a lado, e você escolheu o `.ico` em 05/12/2026. Agora a janela e o arquivo `.exe` usam a mesma arte.
- **O `mitomagia.png`** (256 px) fica no repositório, mas não entra no jogo.

### 2.3 Release sem console, Debug com console

```cmake
set_target_properties(mitomagia PROPERTIES WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>)
```

- **Debug** é programa de console.
- **Release** (e qualquer outra configuração que não seja Debug) é programa de janela: abre sem a janela preta.

Conferi o subsistema gravado em cada `.exe`: Debug = console, Release = janela. O `mitomagia_testes` continua de console nas duas.

**Onde os avisos de linha ignorada aparecem** (testado com uma linha de custo `abc` no `cartas.txt`, depois desfeita):

| Como o jogo foi aberto | Onde o aviso apareceu |
| --- | --- |
| Qt Creator, Debug | Saída da aplicação: `[aviso] dados/cartas.txt, linha 31 ignorada: custo invalido: abc` |
| Qt Creator, Release | Saída da aplicação, com o mesmo texto. O Qt Creator lê a saída de erro mesmo de um programa sem console |
| Release fora do Qt Creator, pelo `cmd`, com `MITOMAGIA.exe 2> avisos.txt` | No `avisos.txt`, com o mesmo texto |
| Release ou pacote com dois cliques | Em lugar nenhum, porque não há console. É o comportamento esperado de um jogo distribuído |

**Por que esta forma:**
- o autor continua vendo os avisos ao rodar pelo Qt Creator, em qualquer configuração;
- os avisos continuam saindo pela persistência como antes (`std::cerr`), então a persistência não mudou e segue sem Qt;
- mostrar os avisos numa caixa de diálogo exigiria mudar a persistência, que está fora do escopo.

O [`dados/FORMATO.md`](../../dados/FORMATO.md) ganhou a seção "Onde os avisos aparecem", com essa tabela para quem edita os `.txt`.

### 2.4 Um problema do windres resolvido

No primeiro build, o `.rc` era compilado dentro do alvo `mitomagia` e falhou. O CMake passa ao windres as pastas de include do jogo, e o windres as repassa ao pré-processador quebradas nos espaços do caminho ("Área de Trabalho", "AGORA VAI").

**Solução:** o `.rc` é compilado num alvo próprio, `mitomagia_recurso` (biblioteca `OBJECT`, só no Windows), que não tem essas pastas, e o `mitomagia` recebe o objeto pronto. O caminho do `.ico` dentro do `.rc` pode ter acento e espaço: testei o windres com o caminho real, e ele abre o arquivo normalmente.

### 2.5 Pacote

- **Alvo `pacote`:** chama o `windeployqt` com `$<TARGET_FILE_NAME:mitomagia>`, sem o nome escrito no CMake.
- **`pacote/demo_semente_251.bat`:** abre `MITOMAGIA.exe`.
- **`pacote/LEIAME.txt`:** só troquei o nome do arquivo nas 4 menções. A reescrita do texto fica para a Etapa 5.

### 2.6 Arquivos

| Arquivo | Mudança |
| --- | --- |
| `CMakeLists.txt` | Versão 1.2; `OUTPUT_NAME`; seção "Windows: ícone, versão e console" (`mitomagia_recurso`, `WIN32_EXECUTABLE`); `pacote` com o nome novo; cabeçalho lista os alvos auxiliares |
| `recursos/mitomagia.rc.in` | Novo: modelo do recurso do Windows |
| `recursos/icone/mitomagia.ico` e `mitomagia.png` | Entregues pelo autor; entram neste commit |
| `recursos/recursos.qrc` | Entrada do ícone da janela (`icone/mitomagia.ico`) |
| `src/main.cpp` | `#include <QIcon>`, constante `CAMINHO_ICONE` e `setWindowIcon` |
| `pacote/demo_semente_251.bat`, `pacote/LEIAME.txt` | Nome `MITOMAGIA.exe` |
| `dados/FORMATO.md` | Seção "Onde os avisos aparecem" |
| `docs/STATUS_E_ROADMAP.md` | Versão do autor (plano da v1.2) e a Etapa 1 como concluída |
| `docs/prompts/desenvolvimento/03_acabamento_v1_2.md` | Prompt do autor; entra no primeiro commit que o usa |
| `docs/relatorios/LEIAME.md` e este relatório | Seção v1.2 no índice; o hash da Etapa F (`be2c7a9`) no lugar de "(este commit)" |

## 3. Como testar na interface

1. No Qt Creator, **Build → Run CMake** e compile em Debug e em Release.
2. **Se existir um `mitomagia.exe` antigo** numa pasta de build, apague-o antes. O Windows não diferencia maiúsculas e pode manter o nome antigo ao gravar por cima. Eu já apaguei o do `C:\build\MITOMAGIA-Debug2`.
3. Rode o Release:
   - não abre o console;
   - a barra de título e o botão na barra de tarefas mostram o ícone;
   - confira o **Alt+Tab** (veja a seção 5).
4. No Explorer, abra `C:\build\MITOMAGIA-Release`. O `MITOMAGIA.exe` mostra a carta com o raio. Em botão direito → Propriedades → Detalhes aparecem a versão do produto 1.2.0 e a descrição.
5. **Avisos:** acrescente ao `dados/cartas.txt` a linha `X99;Teste;Criatura;Monstro;Neutra;abc;1;1;-;-;-`, rode pelo Qt Creator e veja o aviso na Saída da aplicação. Depois apague a linha.
6. **Pacote:** compile o alvo `pacote` (de preferência no Release) e dê dois cliques no `demo_semente_251.bat` da pasta `MITOMAGIA_pacote`.

**O que eu conferi:**

| Verificação | Como | Resultado |
| --- | --- | --- |
| Propriedades → Detalhes | `VersionInfo` do `.exe` (Debug e Release) | Produto MITOMAGIA, versão 1.2.0, descrição, copyright, idioma Português (Brasil) |
| Ícone do arquivo no Explorer | Ícone associado ao `MITOMAGIA.exe` | A arte simplificada do `.ico` (carta com o raio) |
| Ícone da barra de título | Captura da janela do Release e do pacote | A carta com o raio |
| Ícone da barra de tarefas | Captura da tela | Presente |
| Ícones da janela | `WM_GETICON`, comparados com as imagens do `.ico` | O de 16 px e o de 32 px são as imagens de 16 e 32 px do `.ico`. São os que o Windows usa na barra de título, na barra de tarefas e no Alt+Tab |
| Console | Subsistema gravado no `.exe` | Debug = console; Release = janela |
| Pacote | `cmake --build C:/build/MITOMAGIA-Release --target pacote` | Pasta gerada, 45 MB (a do Debug tinha 57 MB) |
| `.bat` da demo | Aberto com `PATH` só com `C:\Windows` e `C:\Windows\System32` | Abriu `MITOMAGIA_pacote\MITOMAGIA.exe --semente 251`, com o ícone na barra de título. O `windeployqt` copia o `imageformats\qico.dll`, que o Qt usa para ler o `.ico` |

O `historico.txt` e o `opcoes.txt` da pasta Debug2 não mudaram (conferi pelo hash), e nenhum foi criado na pasta Release.

## 4. Build e testes

| Configuração | Build pelo Qt Creator | `mitomagia_testes` |
| --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 161 verificações, 0 falhas |
| Release (primeiro build completo dessa pasta) | 0 erros, 0 avisos | 161 verificações, 0 falhas |

**Tamanhos do executável:** `MITOMAGIA.exe` com 16 MB no Debug e 5,4 MB no Release.

**Revisão de código** (skill `engineering:code-review`):
- nenhum problema crítico;
- nenhum recurso proibido no código novo: só uma constante `const char* const` e uma chamada a mais no `main`;
- corrigidos dois comentários do `CMakeLists.txt`: o cabeçalho ainda falava em "três alvos" e o comentário do console não citava a Saída da aplicação do Qt Creator.

**Sugestão, sem mudança agora:** trocar só o `.ico` não faz o windres rodar de novo, porque o build não acompanha os arquivos que o `.rc` inclui. Se o ícone mudar, rode o CMake de novo e recompile (ou apague o `mitomagia_recurso` da pasta de build).

## 5. Desvios da UML e pendências

**Desvios da UML.** Nenhuma classe mudou.

| Classe | Membro | Assinatura exata | Tipo | Motivo |
| --- | --- | --- | --- | --- |
| — (`src/main.cpp`, fora das classes) | constante | `const char* const CAMINHO_ICONE = ":/icone/mitomagia.ico"` | novo | Caminho do ícone da janela numa constante com nome. É o `.ico`, e não o PNG do requisito 3, por decisão do autor (seção 2.2) |
| — (`recursos.qrc`, decisão da seção 7.1, linha "3 / recursos.qrc") | entrada | `<file>icone/mitomagia.ico</file>` | novo | As pastas de arte continuam como entradas de pasta. O ícone entra como arquivo, porque a pasta `icone/` traria também o PNG, que o jogo não usa |

**Para a Etapa 6** (documentos que ficaram desatualizados):
- `CLAUDE.md`: os alvos do CMake (`mitomagia_recurso`), o nome `MITOMAGIA.exe` e a pasta `recursos/icone/`;
- `README.md`: a linha 133 cita `mitomagia.exe`, e a linha 187 diz "avisada no console";
- `ROTEIRO_APRESENTACAO.md`, linha 91: a resposta "avisada no console".

**Links `arquivo:linha` do roteiro:** nenhum ficou desatualizado. O roteiro não aponta para o `main.cpp` nem para o `CMakeLists.txt`.

**Ícone da janela (decidido).** Com o PNG do requisito 3, a janela mostrava a coroa de louros reduzida em vez da arte simplificada do `.ico`. Você escolheu o `.ico` em 05/12/2026 (seção 2.2). Depois da troca, compilei de novo e repeti as conferências da seção 3.

**Alt+Tab, falta conferir.** A ferramenta de captura de tela não mostrou a janela do jogo, então não consegui ver o Alt+Tab. A janela tem os dois ícones (16 e 32 px), que são os que o Windows usa nele. Confira com uma olhada.

**Arquivos seus que deixei fora deste commit:**
- os originais dos fundos já estão em `arte_originais/fundos/` (`mesa.jpg` e `olimpo.jpg`), uma pasta ignorada pelo git. Eles são a entrada da Etapa 2;
- `docs/prompts/desenvolvimento/03_anexo_cartas_novas.md`: entra na Etapa 4;
- `docs/prompts/imagem/arte_v1_2_gemini.md`: entra na etapa que usar as imagens.

## 6. Commit

```
Etapa 1 da v1.2: ícone, MITOMAGIA.exe sem console no Release e versão 1.2

- project() na versão 1.2, a única fonte da versão
- recurso do Windows gerado a partir do project() (recursos/mitomagia.rc.in):
  ícone do .exe e VERSIONINFO 1.2.0, compilado no alvo mitomagia_recurso
- ícone da janela pelo .qrc (recursos/icone/mitomagia.ico, com a arte simplificada em 16 e 32 px)
- MITOMAGIA.exe: console só no Debug; FORMATO.md explica onde ver os avisos
- alvo pacote e demo_semente_251.bat com o nome novo
- prompt 03, ícones e status da v1.2 entregues pelo autor
```
