# v1.1 · Etapa D — Pacote de reserva para a apresentação

| | |
| --- | --- |
| Data | 04/12/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa D |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 04/12/2026 |

## 1. Objetivo

Ter uma pasta com o jogo pronta para rodar num Windows sem o Qt, para o caso de o computador da sala não ter o Qt Creator. Ela deve trazer um LEIAME de como abrir a demonstração com `--semente 251`, e ser fácil de gerar de novo.

## 2. O que foi feito

- **Alvo `pacote` no `CMakeLists.txt`.** Fica fora do build normal: só roda quando é pedido. Ele monta `<pasta de build>/MITOMAGIA_pacote` em 5 passos:
  1. apaga a pasta antiga;
  2. copia o `mitomagia.exe` (o alvo `pacote` depende do `mitomagia`, então o jogo é compilado antes);
  3. copia a pasta `dados/`;
  4. copia o conteúdo da pasta versionada `pacote/`;
  5. roda o **`windeployqt` do próprio kit**, pelo alvo `Qt6::windeployqt`, que o CMake do Qt já define. Ele copia as DLLs do Qt, os plugins (`platforms`, `styles`, `imageformats`…) e as DLLs do compilador MinGW (`--compiler-runtime`). As traduções e o software do OpenGL e do Direct3D ficam de fora, porque o jogo não usa.

  Nenhum caminho do Qt foi escrito à mão: o CMake e o `windeployqt` vêm do kit configurado no Qt Creator.
- **Pasta versionada `pacote/`:**
  - [LEIAME.txt](../../pacote/LEIAME.txt): como jogar, como abrir a demo (Zeus contra Jasão, sem mulligan), os arquivos e o que conferir se o jogo não abrir;
  - `demo_semente_251.bat`: dois cliques abrem o jogo com `--semente 251`.
- **`.gitignore`:** ignora `MITOMAGIA_pacote/`, caso a pasta de build fique dentro do repositório.
- **Documentação:**
  - `README.md`: nova seção 4.6, "Gerar um pacote que roda sem o Qt", e a pasta `pacote/` na árvore;
  - `docs/ROTEIRO_APRESENTACAO.md`: o "Plano B" aponta para o pacote e para o `.bat`;
  - `CLAUDE.md`: a pasta `pacote/` na estrutura de pastas (só caminhos; as regras não mudaram).

**Arquivos:**
- Novos: `pacote/LEIAME.txt` e `pacote/demo_semente_251.bat`.
- Alterados: `CMakeLists.txt`, `.gitignore`, `README.md`, `docs/ROTEIRO_APRESENTACAO.md`, `CLAUDE.md`, este relatório, o índice e o status.

## 3. Como testar

1. **Gerar.** No Qt Creator, na árvore do projeto, clique com o botão direito no alvo **pacote** → **Compilar**. Pela linha de comando: `cmake --build <pasta de build> --target pacote`.
2. **Copiar.** Copie a pasta `MITOMAGIA_pacote` para outro lugar, por exemplo um pendrive.
3. **Abrir.** Dê dois cliques em `demo_semente_251.bat`. O jogo abre e, com o Zeus, a partida é contra o Jasão, com Hoplita, Mercador e Raio na mão.

**O que conferi:**
- **Geração:** o alvo `pacote` rodou com o CMake do kit e montou a pasta, com 67,5 MB.
- **Teste fora do Qt Creator:**
  - copiei a pasta para `C:\build\teste_pacote\MITOMAGIA`;
  - abri o jogo pelo `.bat` com o `PATH` reduzido ao Windows (`C:\Windows\System32;C:\Windows`), sem o Qt nem o MinGW;
  - o menu abriu sem o aviso de "dados não encontrados";
  - a seleção de herói mostrou os números novos (Titã 35) e a arte do Zeus e do Poseidon;
  - a semente 251 deu Zeus contra Jasão, com a mão do roteiro.

  Depois apaguei a cópia de teste.

## 4. Build e testes

- **CMake e build:** o CMake rodou de novo pelo Qt Creator sem avisos, e o build terminou com 0 erros e 0 avisos.
- **Testes:** não mudaram, porque o código C++ não mudou: continuam com 161 verificações.
- **Geração do pacote:** terminou sem erros. O `windeployqt` só avisou que não achou o `dxcompiler.dll` do Direct3D 12, que o jogo não usa.

## 5. Desvios da UML e pendências

**Desvios da UML:** nenhum. Só mudou o build; nenhuma classe mudou.

**Pendências:**
- **Debug ou Release:** o Qt Creator só tem configurações Debug ("Debug" e "Debug2"). O pacote saiu da Debug2 e funciona, mas o `.exe` tem 30 MB, com informação de depuração e as imagens `.jpg` embutidas. Para um pacote menor, crie uma configuração **Release** no Qt Creator, com pasta de build curta (como `C:/build/MITOMAGIA-Release`), e gere o pacote nela.
- **Arte:** depois da Etapa E (imagens em `.png` pequenas), gere o pacote de novo. Ele vai ficar bem menor e com toda a arte.

## 6. Commit

```
Etapa D da v1.1: pacote de reserva para rodar sem o Qt

- alvo "pacote" do CMake: exe, dados/, LEIAME e atalho da semente 251,
  com as DLLs do Qt e do MinGW copiadas pelo windeployqt do kit
- pacote/LEIAME.txt e pacote/demo_semente_251.bat (versionados)
- .gitignore ignora MITOMAGIA_pacote/; README (seção 4.6), roteiro e CLAUDE.md
- testado fora do Qt Creator, com o PATH só do Windows
```
