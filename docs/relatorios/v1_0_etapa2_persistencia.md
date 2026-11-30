# v1 · Etapa 2 — Persistência e dados

> **Relatório original.** O Claude Code o entregou ao fim da etapa. Aqui ele foi reorganizado no modelo único dos relatórios, com a lista de arquivos e o commit acrescentados. A seção 7 junta os dois ajustes de ambiente feitos antes da aprovação, também tirados das mensagens originais. Só saíram as frases de conversa.

| | |
| --- | --- |
| Data | 28/11/2026 |
| Prompt | [01_desenvolvimento_v1.md](../prompts/desenvolvimento/01_desenvolvimento_v1.md), Etapa 2 |
| Commit | `ca8a353` "Etapa 3" (o mesmo commit reúne as Etapas 2, 3 e 4) |
| Aprovação | Aprovada pelo autor em 28/11/2026 |

## 1. Objetivo

Ler as cartas e os heróis de arquivos de texto, gravar o histórico e as opções, e testar tudo isso.

## 2. O que foi feito

- **`Catalogo::carregar()`** lê `cartas.txt` e `herois.txt`. Se um arquivo não abre, devolve `false`. Uma linha inválida é ignorada e avisada no console, com o número da linha e o motivo, e a leitura continua.
- **`RegistroPartida`, `Historico` e `Opcoes`** gravam e releem os arquivos e calculam as vitórias e derrotas por classe e também por personagem.
- **Arquivos de dados:**
  - [dados/cartas.txt](../../dados/cartas.txt) tem as 20 cartas, já com as frases cômicas do catálogo;
  - [dados/herois.txt](../../dados/herois.txt) tem uma linha `CLASSE` para cada classe (com os números) e uma linha `PERSONAGEM` para cada um dos 9 personagens;
  - o formato completo está em [dados/FORMATO.md](../../dados/FORMATO.md).
- **CMake:** a pasta `dados/` é copiada para junto dos executáveis a cada build. Assim, editar uma carta não exige recompilar.

**Arquivos:**
- Criados: `dados/cartas.txt`, `dados/herois.txt`, `dados/FORMATO.md`, `src/modelo/Enumeracoes.cpp`, `src/persistencia/Campos`, `Historico`, `RegistroPartida`, `Opcoes` (`.h`/`.cpp`) e `testes/TestesPersistencia.cpp`.
- Alterados: `CMakeLists.txt`, `src/modelo/Enumeracoes.h`, `Carta`, `src/persistencia/Catalogo`, `testes/main.cpp`, `testes/Testes.h` e `docs/MODELAGEM_UML.md` (seção 7.1).

## 3. Como testar

Rode **mitomagia_testes** pelo Qt Creator (Ctrl+R). Os testes novos conferem que:
- as 20 cartas e os 9 personagens lidos dos arquivos são iguais aos das seções 6 e 5.3 do Documento de Projeto, campo a campo;
- cada deck sai com 5 cartas neutras e 5 da classe;
- 10 partidas completas jogadas com as cartas do arquivo terminam sem travar;
- linhas inválidas são ignoradas, tanto em cartas e heróis quanto no histórico e nas opções;
- o histórico e as opções são gravados e relidos corretamente, e as estatísticas batem.

Para testar a edição sem recompilar, mude um custo em `dados/cartas.txt` e rode de novo: a comparação com a seção 6 passa a falhar naquela carta.

## 4. Build e testes

- Build pelo Qt Creator: 0 erros e 0 avisos.
- `mitomagia_testes`: 132 verificações, 0 falhas.

## 5. Desvios da UML e pendências

Os desvios estão todos nas linhas da Etapa 2 da seção 7.1 da [MODELAGEM_UML.md](../MODELAGEM_UML.md). Os principais:
- **Funções `paraTexto` e `deTexto` para as 8 enumerações.** São sobrecarregadas e convertem cada valor de e para o texto dos arquivos.
- **`Campos.h`:** funções livres de leitura usadas por toda a persistência. O `lerInteiro()` confere o texto antes do `std::stoi`, porque o `std::stoi` lança exceção com texto inválido e `try`/`catch` é proibido.
- **`RegistroPartida` grava também a classe do herói do jogador.** As estatísticas por classe precisam dela, e o histórico continua correto mesmo se o `herois.txt` mudar.
- **A Carta ganhou a frase e `getAtributos()` virtual.** O `getAtributos()` serve para a interface mostrar ataque e vida de uma carta da mão sem usar cast.

**Pendências e observações para a Etapa 3:**
- **Caminho com acento:** a pasta do projeto contém "Área", e o `std::ifstream` do MinGW não abre caminhos absolutos com acento. A interface fixa a pasta de trabalho na pasta do executável e usa caminhos relativos (`dados/cartas.txt`).
- **Diagramas do Astah:** continuam desatualizados, como combinado para a Etapa 4.
- **Revisão com a skill `engineering:code-review`:** ainda não foi feita; a revisão de recursos proibidos e de ownership foi manual.

## 6. Commit

`ca8a353` "Etapa 3", feito pelo autor no fim da Etapa 4, com as Etapas 2, 3 e 4 juntas.

## 7. Ajustes de ambiente antes da aprovação

- **Passo de deploy do Qt Creator:** o plugin *Qt Application Manager* tinha posto no projeto um passo que chamava o `appman-controller.exe`, que não existe na instalação. O build passava, mas o painel de testes falhava. O autor trocou a configuração de deploy para **Implantar localmente**.
- **Avisos do Clazy** (o analisador de código do Qt Creator): constantes globais do tipo `std::string` viraram `const char* const`. Os avisos sumiram.
- **Pasta de build curta:** o caminho do projeto tem 130 caracteres, e os arquivos compilados chegavam a 246, perto do limite de 250 do CMake no Windows. Foi criada a configuração de build **Debug2** em `C:/build/MITOMAGIA-Debug2`. Com ela, sumiram os avisos do CMake e o risco do "Área" na pasta do executável.
