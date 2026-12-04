# MITOMAGIA

![Capa do MITOMAGIA: cartas voando diante do Monte Olimpo](docs/imagens/capa.png)

Jogo de cartas por turnos, ambientado na mitologia grega e com tom cômico, em que você enfrenta o computador. É inspirado no Hearthstone e foi escrito em **C++17** com a biblioteca gráfica **Qt 6**.

> **Situação:** a versão 1 (v1) está completa e jogável, e a v1.1 (correções, equilíbrio das classes, Tela de Regras, relógio opcional, pacote sem Qt e arte) foi concluída em 04/12/2026. Veja o [status e as próximas versões](docs/STATUS_E_ROADMAP.md).

## Sumário

1. [O que é e como se joga](#1-o-que-é-e-como-se-joga)
2. [Por que este projeto existe](#2-por-que-este-projeto-existe)
3. [Ferramentas usadas](#3-ferramentas-usadas)
4. [Como baixar, compilar e jogar](#4-como-baixar-compilar-e-jogar)
5. [Como o repositório está organizado](#5-como-o-repositório-está-organizado)
6. [Próximas atualizações](#6-próximas-atualizações)
7. [Documentação](#7-documentação)
8. [Glossário](#8-glossário)
9. [Autor e créditos](#9-autor-e-créditos)

## 1. O que é e como se joga

Você escolhe um herói da mitologia grega e enfrenta a IA (o computador). Cada lado tem um deck de **10 cartas**: 5 neutras e 5 da classe do herói. Vence quem zerar a vida do herói adversário.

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
5. O escudo do herói absorve o dano antes da vida.

Três das 20 cartas: Hoplita Estagiário (criatura lacaio), Raio Mal Calibrado (feitiço) e Talos, o Portão de Bronze (criatura monstro).

<img src="recursos/arte/cartas/N1.png" alt="Hoplita Estagiário" width="260"> <img src="recursos/arte/cartas/D1.png" alt="Raio Mal Calibrado" width="260"> <img src="recursos/arte/cartas/T5.png" alt="Talos, o Portão de Bronze" width="260">

### Controles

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
| **Google Gemini (modelo Nano Banana 2)** | IA que gera as ilustrações das cartas e dos heróis, a capa e o logo, a partir dos prompts de [docs/prompts/imagem/](docs/prompts/imagem/arte_do_jogo_gemini.md) |
| **Claude Code (Anthropic)** | IA usada como assistente de programação. Ela segue as regras do `CLAUDE.md` e os prompts de [docs/prompts/desenvolvimento/](docs/prompts/LEIAME.md), e parou ao fim de cada etapa para o autor aprovar ([relatórios](docs/relatorios/LEIAME.md)) |

## 4. Como baixar, compilar e jogar

### 4.1 Instalar

1. Instale o **Qt 6.12.1** pelo Qt Online Installer. Marque o Qt 6.12.1 com **MinGW 64-bit** e, nas ferramentas, o compilador **MinGW 64-bit**. O Qt Creator vem junto.
2. Baixe o repositório. Com o Git: `git clone https://github.com/Scheeffer/MITOMAGIA.git`. Sem o Git: no GitHub, **Code → Download ZIP**.

### 4.2 Compilar e jogar pelo Qt Creator (recomendado)

1. **Arquivo → Abrir Arquivo ou Projeto…** e escolha o `CMakeLists.txt` da raiz.
2. Escolha o kit **Qt 6.12.1 MinGW 64-bit** e confirme.
3. Selecione o alvo **mitomagia** e clique em **Executar** (Ctrl+R).

Use uma pasta de build com caminho curto, por exemplo `C:/build/MITOMAGIA`. Caminhos muito longos fazem o CMake emitir avisos no Windows.

### 4.3 Pela linha de comando

Para quem já usa o terminal. O CMake e o compilador MinGW precisam estar no `PATH`.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build
```

Troque `C:/Qt/6.12.1/mingw_64` pela pasta do kit no seu computador. O executável fica em `build/`, e a pasta `dados/` é copiada para junto dele durante o build. Para rodar o jogo fora do Qt Creator, a pasta `bin` do kit (`C:/Qt/6.12.1/mingw_64/bin`) precisa estar no `PATH`, ou gere o pacote da seção 4.6.

### 4.4 Repetir uma partida (semente fixa)

```powershell
mitomagia --semente 251
```

A **semente** é o número que inicia o sorteio. Com `--semente N`, todas as partidas daquela execução sorteiam igual: o mesmo herói da IA, a mesma ordem dos decks e o mesmo jogador começando. A semente de cada partida aparece na aba **Opções**. No Qt Creator, coloque `--semente 251` em **Projetos → Executar → Argumentos da linha de comando**.

### 4.5 Rodar os testes

As regras do jogo são testadas no terminal, sem abrir janela. No Qt Creator, basta selecionar o alvo **mitomagia_testes** e executar. Pela linha de comando:

```powershell
cmake --build build --target mitomagia_testes
cd build
.\mitomagia_testes.exe
```

Rode de dentro da pasta `build`, porque os testes leem a pasta `dados/` e gravam arquivos de teste na pasta atual. Como o jogo, eles precisam da pasta `bin` do kit no `PATH`.

O programa imprime cada verificação (OK ou FALHA) e o total no fim, e termina com código diferente de zero se alguma falhar. Ele também está registrado no CTest (`ctest --test-dir build`). Os avisos de "linha ignorada" no console são esperados: vêm dos testes que leem arquivos com linhas propositalmente erradas.

### 4.6 Gerar um pacote que roda sem o Qt

O alvo `pacote` do CMake monta uma pasta que roda em qualquer Windows, mesmo sem o Qt instalado: bom para levar num pendrive.
- No Qt Creator: na árvore do projeto, botão direito no alvo **pacote** → **Compilar**.
- Pela linha de comando: `cmake --build build --target pacote`.

A pasta aparece em `<pasta de build>/MITOMAGIA_pacote`, com:
- o `mitomagia.exe` e as DLLs do Qt e do compilador, copiadas pelo `windeployqt` do próprio kit;
- a pasta `dados/`;
- o [LEIAME](pacote/LEIAME.txt) e o atalho `demo_semente_251.bat`, que abre o jogo com `--semente 251`.

Ela não entra no git; gere de novo sempre que o código mudar.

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
├── recursos/          recursos.qrc e arte/: as imagens embutidas no jogo
├── pacote/            LEIAME.txt e atalho da demo, copiados para o pacote que roda sem o Qt
└── docs/              documentação, diagramas UML, relatórios, prompts e imagens
```

O código é dividido em três camadas. A interface depende do modelo, nunca o contrário: as regras podem ser testadas sem abrir janela.

| Camada | Pasta | O que faz |
| --- | --- | --- |
| Modelo | `src/modelo/` | Regras, turnos, combate, efeitos e IA |
| Persistência | `src/persistencia/` | Ler cartas, heróis e opções e gravar o histórico |
| Interface | `src/interface/` | Telas, cliques e relógios |

![Diagrama das camadas: interface, modelo e persistência](docs/uml/diagramas/1_camadas.png)

### Por onde começar a ler o código

Siga esta ordem. Cada arquivo leva ao próximo.

1. [src/main.cpp](src/main.cpp): o programa começa aqui, lê o `--semente` e abre a janela.
2. [src/interface/JanelaPrincipal.cpp](src/interface/JanelaPrincipal.cpp): troca as telas e cria e apaga a partida.
3. [src/modelo/Partida.h](src/modelo/Partida.h): a porta de entrada das regras (`jogarCarta`, `atacar`, `usarPoder`, `encerrarTurno`). As telas e a IA só agem por ela.
4. [src/modelo/Carta.h](src/modelo/Carta.h), [Criatura.h](src/modelo/Criatura.h) e [Feitico.h](src/modelo/Feitico.h): uma classe abstrata e duas filhas. É o melhor exemplo de polimorfismo do projeto.
5. [src/modelo/Jogador.h](src/modelo/Jogador.h) e [JogadorIA.cpp](src/modelo/JogadorIA.cpp): o jogador é o dono das suas cartas, e a IA decide uma jogada por vez.
6. [src/persistencia/Catalogo.cpp](src/persistencia/Catalogo.cpp): como as cartas saem do `dados/cartas.txt`.
7. [testes/TestesPartida.cpp](testes/TestesPartida.cpp): as regras em ação, sem interface.

Para cada classe, a [Modelagem UML](docs/MODELAGEM_UML.md) mostra os atributos, os métodos, as relações e o porquê de cada decisão. A visão geral do modelo:

![Visão geral do modelo: as 21 classes de regras e persistência e as relações entre elas](docs/uml/diagramas/2_visao_geral_modelo.png)

### Dados e arte

- Para criar ou balancear cartas, edite [dados/cartas.txt](dados/cartas.txt). Não é preciso recompilar. As colunas estão em [dados/FORMATO.md](dados/FORMATO.md). Uma linha inválida é ignorada e avisada no console, e o jogo segue com as outras.
- O jogo grava `historico.txt` (uma linha por partida) e `opcoes.txt` (a pausa da IA e o relógio do turno) junto do executável.
- Cada carta procura a imagem `recursos/arte/cartas/<id>.png` e cada herói, `recursos/arte/herois/<personagem>.png`. Sem a imagem, a carta é desenhada com a cor da classe e o nome. O formato e a lista das 29 imagens estão em [recursos/arte/LEIAME.md](recursos/arte/LEIAME.md).

## 6. Próximas atualizações

A **v1.1** foi concluída em 04/12/2026, em etapas ([relatórios](docs/relatorios/LEIAME.md)):
- correção de 7 detalhes encontrados nos testes (textos do log, botões em português, cor da classe Titã e outros);
- equilíbrio das classes, só com mudanças nos dados: a Titã, que vencia demais, ficou parelha com as outras;
- Tela de Regras ("Como jogar") e a opção de ligar e desligar o relógio do turno;
- um pacote do jogo que roda num Windows sem o Qt instalado (alvo `pacote` do CMake);
- a arte das 20 cartas e dos 9 heróis.

Faltam só as capturas de tela para esta página.

Depois da apresentação, as ideias são poderes e efeitos novos, cartas novas (Armadilha, Equipamento), novas classes de herói, IA com níveis de dificuldade e montagem de baralho. O roteiro completo está em [docs/STATUS_E_ROADMAP.md](docs/STATUS_E_ROADMAP.md).

## 7. Documentação

| Documento | Para que serve |
| --- | --- |
| [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md) | O que o jogo faz: requisitos, regras, as 20 cartas, telas, arquivos, critérios de aceite e backlog |
| [Modelagem UML](docs/MODELAGEM_UML.md) | Como o código se organiza: classes, relações, decisões de projeto (DP01–DP11) e desvios aprovados |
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
| Classe abstrata | Classe que não pode ser criada sozinha, só pelas filhas. `Carta` é abstrata |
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
- **Arte:** gerada no Google Gemini (modelo Nano Banana 2) a partir dos prompts do autor, com o uso autorizado pelo professor; a origem de cada imagem está em [recursos/arte/CREDITOS.md](recursos/arte/CREDITOS.md).
- **Ferramentas de IA:** Google Gemini, para a arte, e Claude Code (Anthropic), como assistente de programação. Veja a seção 3.
