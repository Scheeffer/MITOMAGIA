# v1.2 · Suporte ao Linux

| | |
| --- | --- |
| Data | 15/12/2026 |
| Branch | `feat/suporte-linux` |
| Situação | Aprovada pelo autor em 15/12/2026. Falta compilar no kit Qt 6.12.1 MinGW pelo Qt Creator (seção 5) |

## 1. Objetivo

Compilar, rodar, instalar e empacotar o jogo no Linux (Ubuntu e derivados) sem quebrar o build do Windows.

## 2. O que foi feito

### 2.1 `CMakeLists.txt`

- **O empacotamento do Windows ficou dentro de `if(WIN32)`.** No Linux, configurar em Release dava erro, porque o alvo `Qt6::windeployqt` não existe lá. No Windows nada mudou.
- **Linux:** regras `install(...)`:
  - `/usr/bin/MITOMAGIA` e o link `/usr/bin/mitomagia`;
  - `/usr/share/mitomagia/dados/`;
  - o ícone, o `mitomagia.desktop` e a documentação.
- **CPack** para gerar o `.deb`.
- **Alvo `pacote` no Linux:** gera o `MITOMAGIA_v1.2_linux.tar.gz` e, quando há `dpkg-deb` e `dpkg-shlibdeps` (pacote `dpkg-dev`), o `mitomagia_1.2_amd64.deb`. Sem o `dpkg-shlibdeps`, o CPack montaria o `.deb` sem as bibliotecas do Qt nas dependências, com só um aviso; por isso o alvo pula o `.deb` e diz o que instalar.

### 2.2 Pasta de trabalho ([`src/main.cpp`](../../src/main.cpp))

**Situação:** instalado pelo `.deb`, o executável fica em `/usr/bin`. Lá não há `dados/` ao lado e o jogo não pode gravar.

**Como ficou:**
- **`definirPastaDeTrabalho(): bool`:** escolhe a pasta onde o jogo lê `dados/` e grava `historico.txt` e `opcoes.txt`.
  - Com `dados/cartas.txt` ao lado do executável, a pasta é a do próprio executável, como antes. Isso vale para o Windows, a pasta de build, o `.tar.gz` e a cópia local.
  - Instalado no sistema, o jogo usa a pasta do usuário.
- **`usarPastaDoUsuario(...)`, só no Linux:**
  - **Pasta:** o jogo trabalha em `~/.local/share/mitomagia` e liga `dados/` a `/usr/share/mitomagia/dados`.
  - **Link quebrado ou de outra instalação:** é apontado de novo para a instalação atual (por exemplo, um link que ainda aponta para `/usr/local`).
  - **Pasta `dados/` de verdade:** fica como está, porque pode ter cartas editadas pelo jogador.
- **Nome do atalho da janela:** o Wayland usa esse nome para achar o ícone. Ele é `mitomagia` no `.deb` e `mitomagia-local` na cópia local.

### 2.3 Pasta `pacote_linux/`

- **`instalar_ubuntu.sh`:** instala as dependências, compila em Release e roda os testes. Depois copia o jogo para `~/.local/share/MITOMAGIA` e cria os atalhos.
- **`criar_atalho.sh`:** cria o atalho `mitomagia-local.desktop` no menu e o `MITOMAGIA.desktop` na Área de Trabalho. Também apaga o atalho antigo `mitomagia.desktop` que versões anteriores do script criavam, mas só se ele apontar para a mesma pasta.
- **Outros arquivos:** `demo_semente_14174.sh`, `mitomagia.desktop` (o atalho do `.deb`) e `LEIAME_LINUX.txt`.

### 2.4 Correções da revisão

A primeira versão da branch tinha um problema: o `.deb` e o script usavam a mesma pasta, `~/.local/share/MITOMAGIA`. Isso causava três falhas:

| Problema | Correção |
| --- | --- |
| Com a cópia local já instalada, o `.deb` lia a `dados/` antiga dela e nunca criava o link | O `.deb` passou a usar `~/.local/share/mitomagia` (minúsculo) |
| O comando de desinstalar do script (`rm -rf`) apagava também o histórico do `.deb` | O mesmo: cada instalação tem a sua pasta |
| O atalho `mitomagia.desktop` do script escondia o do `.deb` no menu | O atalho do script passou a ser `mitomagia-local.desktop`, com o nome "MITOMAGIA (cópia local)" |
| `StartupWMClass=mitomagia` no atalho do script não casava com a janela no X11, que se identifica como `MITOMAGIA` | `StartupWMClass=MITOMAGIA` |

O README também deixou de dizer que o jogo foi testado em sistemas que ninguém testou.

## 3. Como testar

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
cmake --build build --target pacote
```

**Simulação da instalação do `.deb`, sem `sudo`:**

```bash
DESTDIR=/tmp/teste cmake --install build --prefix /usr
XDG_DATA_HOME=/tmp/xdg /tmp/teste/usr/bin/mitomagia
```

O jogo deve criar `/tmp/xdg/mitomagia/dados`, um link para `/tmp/teste/usr/share/mitomagia/dados`.

## 4. Resultados (Zorin OS 18, GCC 13.3, Qt 6.4.2)

- Build Release sem erros e sem avisos (`-Wall -Wextra`).
- 218 verificações, 0 falhas.
- Pasta do usuário do `.deb`, simulada com `DESTDIR`:

  | Caso | Resultado |
  | --- | --- |
  | Primeira execução | Link criado para os dados do sistema |
  | Link de outra instalação | Apontado de novo |
  | Link quebrado | Apontado de novo |
  | `dados/` de verdade | Mantida |

- **Modo portátil** (a pasta de build): não cria nada em `~/.local/share`.
- **`criar_atalho.sh`, testado numa pasta pessoal de teste:** apaga o atalho antigo, cria o `mitomagia-local.desktop` (aprovado pelo `desktop-file-validate`) e cria o atalho da Área de Trabalho.
- **`.deb` instalado de verdade:** o autor instalou o `mitomagia_1.2_amd64.deb` com dois cliques no Zorin OS 18, e o jogo abriu pelo menu.
- **Dependências do `.deb`:** `libqt6widgets6t64`, `libqt6gui6t64`, `libqt6core6t64`, `qt6-qpa-plugins` e `libc6 (>= 2.38)`. Por causa da glibc 2.38, o pacote só instala em sistemas baseados no Ubuntu 24.04 ou mais novo, e o `LEIAME_LINUX.txt` diz isso.

## 5. Desvios da UML e pendências

- **Desvios da UML:** nenhuma classe mudou. Só entraram funções livres no `main.cpp`. Elas foram registradas no `MODELAGEM_UML.md` e no `HISTORICO_DA_MODELAGEM.md`. O `gerar_uml_astah.js` não lista as funções do `main.cpp`, então não mudou.
- **Pendência:** compilar no kit Qt 6.12.1 MinGW pelo Qt Creator, para confirmar que o Windows continua sem avisos. Todo o código novo está dentro de `#ifdef Q_OS_LINUX` ou de `if(WIN32)`/`elseif(UNIX AND NOT APPLE)`.
- **Pendência:** anexar o `mitomagia_1.2_amd64.deb` e o `MITOMAGIA_v1.2_linux.tar.gz` à Release v1.2 no GitHub. O README já manda baixar de lá.
- **Pendência:** o `LEIAME_LINUX.txt` e o README citam `mitomagia_1.2_amd64.deb` com a versão escrita à mão. É preciso atualizar ao mudar a versão.
