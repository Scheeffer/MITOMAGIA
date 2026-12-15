# MITOMAGIA

![Capa do MITOMAGIA: cartas voando diante do Monte Olimpo](docs/imagens/capa.png)

Jogo de cartas por turnos, ambientado na mitologia grega e com tom cômico, em que você enfrenta o computador. É inspirado no Hearthstone e foi escrito em **C++17** com a biblioteca gráfica **Qt 6**.

> **Situação:** o jogo está na **versão 1.2**, completo e jogável. Para jogar sem instalar nada, vá à [seção 4.1](#41-só-jogar). Veja também [o que há de novo](#6-o-que-há-de-novo-e-próximas-atualizações) e o [status do projeto](docs/STATUS_E_ROADMAP.md).

## Sumário

1. [O que é e como se joga](#1-o-que-é-e-como-se-joga)
2. [Por que este projeto existe](#2-por-que-este-projeto-existe)
3. [Ferramentas usadas](#3-ferramentas-usadas)
4. [Como baixar, compilar e jogar](#4-como-baixar-compilar-e-jogar)
5. [Como o repositório está organizado](#5-como-o-repositório-está-organizado)
6. [O que há de novo e próximas atualizações](#6-o-que-há-de-novo-e-próximas-atualizações)
7. [Documentação](#7-documentação)
8. [Glossário](#8-glossário)
9. [Autor e créditos](#9-autor-e-créditos)

## 1. O que é e como se joga

Você escolhe um herói da mitologia grega e enfrenta a IA (o computador). Cada lado tem um deck de **20 cartas**: 10 neutras e 10 da classe do herói. Vence quem zerar a vida do herói adversário.

![Menu do jogo, com a vista do Monte Olimpo ao fundo](docs/imagens/tela_1_menu.jpg)

Há 9 heróis, divididos em 3 classes. Os heróis da mesma classe só mudam o nome e a arte.

| | Classe | Vida | Escudo | Poder (dano / custo) | Heróis | Estilo |
| --- | --- | --- | --- | --- | --- | --- |
| <img src="recursos/arte/herois/Zeus.png" alt="Zeus" width="56"> | Deus | 30 | 10 | 5 / 5 | Zeus, Poseidon, Hades | Dano direto e cura, cartas caras e fortes |
| <img src="recursos/arte/herois/Perseu.png" alt="Perseu" width="56"> | Semideus | 20 | 15 | 2 / 1 | Hércules, Perseu, Jasão | Ataques rápidos e reforços baratos |
| <img src="recursos/arte/herois/Cronos.png" alt="Cronos" width="56"> | Titã | 35 | 5 | 2 / 2 | Cronos, Oceano, Hiperião | Defesa (Provocar, vida alta) e controle da renda do adversário |

Uma partida, em 5 passos:
1. Cada lado compra 3 cartas e pode trocar as que não quiser (o **mulligan**).
2. No início de cada turno, você recebe **Dracmas** (a moeda do jogo) e compra 1 carta. A renda começa em 1 Dracma e sobe 1 por turno, até 6. O estoque guarda no máximo 10.
3. No seu turno, em qualquer ordem: jogue cartas pagando Dracmas, ataque com as suas criaturas e use o poder do herói (1 vez por turno). O turno dura no máximo 60 segundos.
4. As cartas são **Criaturas**, que ficam na mesa e atacam, ou **Feitiços**, que têm efeito imediato. Algumas criaturas têm palavras-chave: **Provocar** (tem de ser atacada primeiro), **Investida** (ataca no turno em que entra) e **Proteção** (ignora o primeiro dano).
5. O escudo do herói absorve o dano antes da vida. Quando algo muda, um balão sobe com o número: vermelho é vida, azul é escudo, verde é cura, roxo é bônus e amarelo é a Proteção perdida.

Três das 40 cartas: Hoplita Estagiário (criatura lacaio), Raio Mal Calibrado (feitiço) e Talos, o Portão de Bronze (criatura monstro).

<img src="recursos/arte/cartas/N1.png" alt="Hoplita Estagiário" width="260"> <img src="recursos/arte/cartas/D1.png" alt="Raio Mal Calibrado" width="260"> <img src="recursos/arte/cartas/T5.png" alt="Talos, o Portão de Bronze" width="260">

### Controles

Na partida, as suas cartas ficam embaixo e as da IA, em cima. Aqui, a Flecha no Calcanhar foi escolhida (borda amarela), e o jogo mostra o alvo possível (borda vermelha):

![Partida: escolhendo o alvo de um feitiço](docs/imagens/tela_4_partida.jpg)

| Ação | Como fazer |
| --- | --- |
| Jogar uma carta | Clique na carta da mão. Se ela precisar de alvo, clique depois no alvo (borda vermelha) |
| Atacar | Clique na sua criatura (borda verde = pode atacar) e depois na criatura ou no herói inimigo |
| Usar o poder do herói | Clique no botão do poder e depois no alvo |
| Cancelar uma seleção | Esc, botão direito ou clique numa área vazia do campo |
| Encerrar o turno | Botão **Encerrar turno** (o turno também acaba sozinho após 60 s) |
| Desistir | Aba **Opções**, no painel da esquerda (conta como derrota) |
| Mudar a pausa entre as ações da IA | Aba **Opções** (200 a 5000 ms, salva em `opcoes.txt`) |
| Ligar ou desligar o relógio de 60 s | Aba **Opções** (desligado, o turno só acaba no botão; salvo em `opcoes.txt`) |

Passe o mouse sobre uma carta para ver o texto completo. No jogo, o botão **Regras** do menu resume como jogar; as regras completas estão no [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md).

### Segredos

O jogo esconde quatro brincadeiras. Nenhuma muda as regras nem o resultado da partida, e ninguém vai contar onde elas estão. Ficam as pistas:
- Logo na entrada, alguém reclama que ninguém leu o manual. Já pensou em procurá-lo?
- O titã que manda no tempo é ciumento. Jogue com ele e implique com o que é dele.
- Aquiles ficou famoso por quase não se machucar. Dá para fazer melhor.
- Ícaro ficou famoso por cair cedo. Também dá para fazer "melhor".

## 2. Por que este projeto existe

O MITOMAGIA é o **projeto final da unidade curricular PRG203405 — Programação Orientada a Objetos (POO)** do Curso Superior de Tecnologia em Eletrônica Industrial do **IFSC**, Campus Florianópolis.

O professor avalia lendo o código, vendo o jogo funcionar e perguntando sobre as decisões. Por isso, o objetivo não é só o jogo rodar: cada conceito de POO da disciplina tem de aparecer com uma justificativa. Os conceitos são encapsulamento, herança, classe abstrata, polimorfismo, associação, agregação, composição, sobrecarga, ciclo de vida de objetos, coleções, persistência e biblioteca gráfica. A [Modelagem UML](docs/MODELAGEM_UML.md) liga cada conceito a uma classe do código (seção 8).

## 3. Ferramentas usadas

| Ferramenta | Para que serve neste projeto |
| --- | --- |
| **C++17** | A linguagem do código. O "17" é a versão da norma da linguagem, de 2017 |
| **Qt 6.12.1 (Qt Widgets)** | Biblioteca que desenha janelas, botões e cartas e trata os cliques. O Qt Widgets é a parte do Qt para programas de desktop |
| **CMake** | Descreve, no arquivo `CMakeLists.txt`, como compilar o projeto: quais arquivos entram em cada programa e quais bibliotecas eles usam |
| **Qt Creator 21, com o kit Qt 6.12.1 MinGW 64-bit** | O programa onde o código é editado, compilado e executado. O **kit** é o conjunto que o Qt Creator usa para compilar: o Qt 6.12.1 e o compilador MinGW (GCC 15.1) para Windows |
| **Astah** | Desenha os diagramas UML (os "mapas" das classes) de [docs/uml/](docs/uml/) |
| **Git e GitHub** | O Git guarda o histórico de cada mudança. O GitHub guarda o repositório na internet |
| **Google Gemini (modelo Nano Banana 2)** | IA que gera as ilustrações das cartas e dos heróis, os fundos das telas, a capa e o logo, a partir dos prompts de [docs/prompts/imagem/](docs/prompts/imagem/arte_do_jogo_gemini.md) |
| **Claude Code (Anthropic)** | IA usada como assistente de programação. Ela segue as regras do `CLAUDE.md` e os prompts de [docs/prompts/desenvolvimento/](docs/prompts/LEIAME.md), e parou ao fim de cada etapa para o autor aprovar ([relatórios](docs/relatorios/LEIAME.md)) |

## 4. Como baixar, compilar e jogar

### 4.1 Só jogar

Para jogar no Windows, sem instalar o Qt nem compilar nada:

1. Baixe o `MITOMAGIA_v1.2_windows.zip` (cerca de 25 MB) na página de [Releases](https://github.com/Scheeffer/MITOMAGIA/releases) do repositório.
2. Extraia o arquivo (botão direito → **Extrair Tudo**) e abra o `MITOMAGIA.exe`.
3. Se aparecer "O Windows protegeu o computador", clique em **Mais informações → Executar assim mesmo**. O aviso existe porque o jogo não tem assinatura digital.

O [LEIAME](pacote/LEIAME.txt) dentro do `.zip` explica onde ficam o histórico e as opções.

Para jogar no **Linux (Ubuntu, Mint, Zorin OS, Pop!_OS)**. É preciso um sistema baseado no Ubuntu 24.04 ou mais novo: os pacotes prontos não rodam no Ubuntu 22.04, no Mint 21 nem no Pop!_OS 22.04, porque as bibliotecas do sistema (glibc) são antigas demais.

- **Pelo pacote `.deb` (recomendado):** baixe `mitomagia_1.2_amd64.deb` nas [Releases](https://github.com/Scheeffer/MITOMAGIA/releases) e instale com dois cliques ou via `sudo apt install ./mitomagia_1.2_amd64.deb`. O `apt` instala as bibliotecas do Qt 6 necessárias, cria o atalho no menu de aplicativos e libera o comando `mitomagia` no terminal.
- **Compilando direto do repositório:** rode `./pacote_linux/instalar_ubuntu.sh` (veja a [seção 4.8](#48-linux-ubuntu-e-derivados)).

Mais detalhes em [pacote_linux/LEIAME_LINUX.txt](pacote_linux/LEIAME_LINUX.txt). As próximas seções são para quem quer ver ou mudar o código.

### 4.2 Instalar as ferramentas

1. Instale o **Qt 6.12.1** pelo Qt Online Installer. Marque o Qt 6.12.1 com **MinGW 64-bit** e, nas ferramentas, o compilador **MinGW 64-bit**. O Qt Creator vem junto.
2. Baixe o repositório. Com o Git: `git clone https://github.com/Scheeffer/MITOMAGIA.git`. Sem o Git: no GitHub, **Code → Download ZIP**.

### 4.3 Compilar e jogar pelo Qt Creator (recomendado)

1. **Arquivo → Abrir Arquivo ou Projeto…** e escolha o `CMakeLists.txt` da raiz.
2. Escolha o kit **Qt 6.12.1 MinGW 64-bit** e confirme.
3. Selecione o alvo **mitomagia** e clique em **Executar** (Ctrl+R).

Use uma pasta de build com caminho curto, por exemplo `C:/build/MITOMAGIA`. Caminhos muito longos fazem o CMake emitir avisos no Windows.

### 4.4 Pela linha de comando

Para quem já usa o terminal. O CMake e o compilador MinGW precisam estar no `PATH`.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build
```

Troque `C:/Qt/6.12.1/mingw_64` pela pasta do kit no seu computador. O executável fica em `build/`, e a pasta `dados/` é copiada para junto dele durante o build. Para rodar o jogo fora do Qt Creator, a pasta `bin` do kit (`C:/Qt/6.12.1/mingw_64/bin`) precisa estar no `PATH`, ou gere o pacote da seção 4.7.

### 4.5 Repetir uma partida (semente fixa)

```powershell
.\MITOMAGIA.exe --semente 14174
```

A **semente** é o número que inicia o sorteio. Com `--semente N`, todas as partidas daquela execução sorteiam igual: o mesmo herói da IA, a mesma ordem dos decks e o mesmo jogador começando. A semente de cada partida aparece na aba **Opções**. A 14174 é a da demonstração do [roteiro](docs/ROTEIRO_APRESENTACAO.md). No Qt Creator, coloque `--semente 14174` em **Projetos → Executar → Argumentos da linha de comando**.

### 4.6 Rodar os testes

As regras do jogo são testadas no terminal, sem abrir janela. No Qt Creator, basta selecionar o alvo **mitomagia_testes** e executar. Pela linha de comando:

```powershell
cmake --build build --target mitomagia_testes
cd build
.\mitomagia_testes.exe
```

Rode de dentro da pasta `build`, porque os testes leem a pasta `dados/` e gravam arquivos de teste na pasta atual. Como o jogo, eles precisam da pasta `bin` do kit no `PATH`.

O programa imprime cada verificação (OK ou FALHA) e o total no fim, e termina com código diferente de zero se alguma falhar. Ele também está registrado no CTest (`ctest --test-dir build`). Os avisos de "linha ignorada" no console são esperados: vêm dos testes que leem arquivos com linhas propositalmente erradas.

### 4.7 Gerar o pacote que roda sem o Qt

O alvo `pacote` do CMake gera o `.zip` da seção 4.1. Ele só existe na configuração **Release**:
- No Qt Creator: escolha Release, rode o CMake (**Compilar → Executar CMake**) e, na árvore do projeto, clique com o botão direito no alvo **pacote** → **Compilar**.
- Pela linha de comando, configure com `-DCMAKE_BUILD_TYPE=Release` e rode `cmake --build build --target pacote`.

Na pasta de build aparecem a pasta `MITOMAGIA_v1.2/` e o `MITOMAGIA_v1.2_windows.zip`, com:
- o `MITOMAGIA.exe` e as DLLs do Qt e do compilador, copiadas pelo `windeployqt` do próprio kit;
- as pastas `dados/` e `licencas/` (as licenças das fontes);
- o [LEIAME](pacote/LEIAME.txt) e o atalho `demo_semente_14174.bat`, que abre a demonstração.

Eles não entram no git; gere de novo sempre que o código mudar. No Linux, o mesmo alvo `pacote` gera o portátil `MITOMAGIA_v1.2_linux.tar.gz` e, em sistemas com `dpkg-deb` e `dpkg-shlibdeps` (Ubuntu/Debian e derivados; instale com `sudo apt install dpkg-dev`), o instalador `mitomagia_1.2_amd64.deb`. Sem o `dpkg-shlibdeps`, o alvo gera só o `.tar.gz` e avisa o que falta.

### 4.8 Linux (Ubuntu e derivados)

Testado no Zorin OS 18 (base Ubuntu 24.04, Qt 6.4 dos repositórios oficiais, sem o Qt Online Installer). Deve funcionar nos outros derivados do Ubuntu 24.04, como o Linux Mint 22 e o Pop!_OS 24.04, mas eles não foram testados. Os pacotes prontos (`.deb` e `.tar.gz`) exigem o Ubuntu 24.04 ou mais novo (glibc 2.38). Compilar do código no Ubuntu 22.04 (Qt 6.2) não foi testado.

**Jeito rápido (script automático):** instala `cmake`, `g++` e `qt6-base-dev`, compila em `Release`, roda os testes, instala uma cópia local em `~/.local/share/MITOMAGIA` e cria os atalhos "MITOMAGIA (cópia local)" no menu de aplicativos e na Área de Trabalho:

```bash
git clone https://github.com/Scheeffer/MITOMAGIA.git
cd MITOMAGIA
./pacote_linux/instalar_ubuntu.sh
```

**Passo a passo manual (linha de comando):**

```bash
sudo apt update && sudo apt install -y cmake g++ qt6-base-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
```

Para jogar ou rodar a demonstração com semente fixa:

```bash
./build/MITOMAGIA
./build/MITOMAGIA --semente 14174
```

Para gerar os pacotes de distribuição Linux (`.tar.gz` e `.deb`) na pasta `build/`. O `.deb` precisa do `dpkg-dev`, que não vem com os pacotes acima:

```bash
sudo apt install -y dpkg-dev
cmake --build build --target pacote
```

- **Onde ficam o histórico e as opções:** rodando da pasta `build/` ou do pacote portátil (`.tar.gz`), ficam ao lado do executável; na cópia local do script, em `~/.local/share/MITOMAGIA/`; instalado via `.deb`, em `~/.local/share/mitomagia/` (minúsculo). As duas pastas são separadas: dá para ter as duas instalações, e apagar uma não apaga o histórico da outra.

## 5. Como o repositório está organizado

```
MITOMAGIA/
├── README.md          este arquivo
├── CMakeLists.txt     como compilar: a biblioteca das regras, o jogo e os testes
├── CLAUDE.md          regras de trabalho para o Claude Code (linguagem permitida, arquitetura, convenções)
├── .mcp.json          liga o Claude Code ao Qt Creator, para compilar e testar pelo kit configurado
├── src/
│   ├── main.cpp       onde o programa começa
│   ├── modelo/        as regras do jogo, em C++ puro (sem Qt)
│   ├── persistencia/  leitura e gravação dos arquivos .txt
│   └── interface/     as telas, em Qt Widgets
├── testes/            testes das regras, rodados no terminal
├── dados/             cartas.txt e herois.txt, editáveis sem recompilar (formato em FORMATO.md)
├── recursos/          o que vai embutido no jogo: arte/ (cartas, heróis e fundos), fontes/ e icone/
├── pacote/            LEIAME.txt e atalho da demo, copiados para o .zip do Windows
├── pacote_linux/      scripts de instalação, atalho .desktop e LEIAME para Linux (Ubuntu e derivados)
└── docs/              documentação, diagramas UML, relatórios, prompts e imagens
```

O código é dividido em três camadas. A interface depende do modelo, nunca o contrário: as regras podem ser testadas sem abrir janela.

| Camada | Pasta | O que faz |
| --- | --- | --- |
| Modelo | `src/modelo/` | Regras, turnos, combate, efeitos e IA |
| Persistência | `src/persistencia/` | Ler as cartas e os heróis; ler e gravar o histórico e as opções |
| Interface | `src/interface/` | Telas, cliques e relógios |

![Diagrama das camadas: interface, modelo e persistência](docs/uml/diagramas/01_camadas.png)

### Por onde começar a ler o código

Siga esta ordem. Cada arquivo leva ao próximo.

1. [src/main.cpp](src/main.cpp): o programa começa aqui, lê o `--semente` e abre a janela.
2. [src/interface/JanelaPrincipal.cpp](src/interface/JanelaPrincipal.cpp): troca as telas e cria e apaga a partida.
3. [src/modelo/Partida.h](src/modelo/Partida.h): a porta de entrada das regras (`jogarCarta`, `atacar`, `usarPoder`, `encerrarTurno`). As telas e a IA só agem por ela. Cada mudança de vida ou bônus vira um [EventoBatalha](src/modelo/EventoBatalha.h), que a tela mostra num balão.
4. [src/modelo/Carta.h](src/modelo/Carta.h), [Criatura.h](src/modelo/Criatura.h) e [Feitico.h](src/modelo/Feitico.h): uma classe abstrata e duas filhas. É o melhor exemplo de polimorfismo do projeto.
5. [src/modelo/Jogador.h](src/modelo/Jogador.h) e [JogadorIA.cpp](src/modelo/JogadorIA.cpp): o jogador é o dono das suas cartas, e a IA decide uma jogada por vez.
6. [src/persistencia/Catalogo.cpp](src/persistencia/Catalogo.cpp): como as cartas saem do `dados/cartas.txt`.
7. [src/interface/TelaComFundo.h](src/interface/TelaComFundo.h): a mãe das 7 telas, um segundo exemplo de classe abstrata, agora na interface.
8. [testes/TestesPartida.cpp](testes/TestesPartida.cpp): as regras em ação, sem interface.

Para cada classe, a [Modelagem UML](docs/MODELAGEM_UML.md) tem uma ficha com os atributos, os métodos, as relações e o conceito de POO que ela mostra. O mapa do modelo:

![Mapa do modelo: as 22 classes de regras e persistência e as ligações entre elas](docs/uml/diagramas/02_mapa_do_modelo.png)

### Dados e arte

- Para criar ou balancear cartas, edite [dados/cartas.txt](dados/cartas.txt). Não é preciso recompilar. As colunas estão em [dados/FORMATO.md](dados/FORMATO.md). Uma linha inválida é ignorada e avisada no console, e o jogo segue com as outras.
- O jogo grava `historico.txt` (uma linha por partida) e `opcoes.txt` (a pausa da IA e o relógio do turno) junto do executável.
- Cada carta procura a imagem `recursos/arte/cartas/<id>.png` e cada herói, `recursos/arte/herois/<personagem>.png`. Sem a imagem, a carta é desenhada com a cor da classe e o nome. O formato e a lista das 51 imagens (40 cartas, 9 heróis e 2 fundos) estão em [recursos/arte/LEIAME.md](recursos/arte/LEIAME.md).

## 6. O que há de novo e próximas atualizações

**Na v1.2 (dezembro de 2026):**
- **20 cartas novas e decks de 20**, com novo equilíbrio: cada classe vence entre 46% e 54% contra cada uma das outras;
- **fundos nas telas** (o Olimpo nos menus e uma mesa de mármore na partida), fontes próprias e moldura nos retratos;
- **balões de batalha**, que mostram o dano, a cura, o bônus e a Proteção perdida em cima da carta ou do herói;
- **ícone do jogo** e um **`.zip`** que roda num Windows sem o Qt;
- **quatro segredos escondidos** ([pistas](#segredos)).

![Balões de batalha: o Pégaso perdeu a Proteção e o Hoplita perdeu 2 de vida](docs/imagens/tela_5_baloes.jpg)

As outras telas estão na [seção 7 do Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md#7-interface-do-usuário).

**Na v1.1:** equilíbrio das três classes, Tela de Regras, relógio opcional e a arte das cartas e dos heróis. O que foi feito em cada etapa está nos [relatórios](docs/relatorios/LEIAME.md).

Depois da apresentação, as ideias são poderes e efeitos novos, cartas novas (Armadilha, Equipamento), novas classes de herói, IA com níveis de dificuldade e montagem de baralho. O roteiro completo está em [docs/STATUS_E_ROADMAP.md](docs/STATUS_E_ROADMAP.md).

## 7. Documentação

| Documento | Para que serve |
| --- | --- |
| [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md) | O que o jogo faz: requisitos, regras, as 40 cartas, telas, arquivos, critérios de aceite e backlog |
| [Modelagem UML](docs/MODELAGEM_UML.md) | Como o código se organiza: uma ficha por classe, 10 diagramas, relações, decisões de projeto (DP01–DP13) e onde ver cada conceito de POO |
| [Histórico da modelagem](docs/uml/HISTORICO_DA_MODELAGEM.md) | O que mudou na modelagem em cada etapa, e por quê |
| [Checklist da v1](docs/CHECKLIST_V1.md) | Os critérios de aceite conferidos um a um, com a evidência |
| [Roteiro da apresentação](docs/ROTEIRO_APRESENTACAO.md) | A demonstração com semente fixa, o código a mostrar e as perguntas prováveis |
| [Status e roadmap](docs/STATUS_E_ROADMAP.md) | Onde o projeto está e as próximas versões |
| [Relatórios](docs/relatorios/LEIAME.md) | O relatório de cada etapa do desenvolvimento, em ordem |
| [Prompts](docs/prompts/LEIAME.md) | As instruções enviadas às ferramentas de IA |
| [Formato dos dados](dados/FORMATO.md) | As colunas de `cartas.txt` e `herois.txt` |
| [Guia da arte](recursos/arte/LEIAME.md) | Formato e nome de cada imagem do jogo |

## 8. Glossário

Os termos do jogo (Dracma, renda, mulligan, Provocar…) estão na seção 1.3 do [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md). Os termos técnicos:

| Termo | Significado |
| --- | --- |
| POO | Programação Orientada a Objetos: organizar o programa em classes que juntam dados e as funções que agem sobre eles |
| Classe e objeto | A classe é o molde (por exemplo, `Criatura`); o objeto é cada coisa criada com ele (cada criatura na mesa) |
| Herança | Uma classe filha reaproveita a classe mãe e muda só o que precisa: `Criatura` e `Feitico` herdam de `Carta` |
| Classe abstrata | Classe que não pode ser criada sozinha, só pelas filhas. `Carta`, `Jogador` e `TelaComFundo` são abstratas |
| Polimorfismo | Chamar o mesmo método sem saber a classe exata: `carta->jogar()` faz uma coisa na Criatura e outra no Feitiço |
| Ponteiro e dono | Um ponteiro guarda o endereço de um objeto. O dono é quem criou o objeto com `new` e o apaga com `delete`; aqui, cada `Jogador` é o dono das suas cartas |
| Compilar e build | Transformar o código em programa executável. O build é esse processo inteiro, feito pelo CMake |
| Biblioteca | Código pronto para outros programas usarem. O Qt é uma; as regras do jogo viram a biblioteca `mitomagia_modelo`, usada pelo jogo e pelos testes |
| UML | Linguagem de diagramas para desenhar classes e relações antes e durante a programação |
| MCP | Protocolo que deixa uma ferramenta de IA usar outro programa; aqui, o Claude Code usa o Qt Creator |
| Placeholder | Desenho provisório que ocupa o lugar de uma imagem que ainda não existe |
| Commit | Um registro no histórico do Git, com as mudanças e uma mensagem |

## 9. Autor e créditos

- **Autor:** Henzo Gabriel Scheeffer.
- **Unidade curricular:** PRG203405 — Programação Orientada a Objetos, IFSC Campus Florianópolis.
- **Regras:** inspiradas em Hearthstone.
- **Nome:** homenagem ao jogo fictício *Mitomagia* da série *Percy Jackson e os Olimpianos*. Projeto acadêmico, sem fins comerciais.
- **Arte:** cartas, heróis e fundos gerados no Google Gemini (modelo Nano Banana 2) a partir dos prompts do autor, com o uso autorizado pelo professor; a origem de cada imagem está em [recursos/arte/CREDITOS.md](recursos/arte/CREDITOS.md).
- **Fontes:** Cinzel e Nunito, com licença SIL OFL 1.1 ([detalhes](recursos/fontes/LEIAME.md)).
- **Ferramentas de IA:** Google Gemini, para a arte, e Claude Code (Anthropic), como assistente de programação. Veja a seção 3.
