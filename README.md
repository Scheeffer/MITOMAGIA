# MITOMAGIA

Jogo de cartas por turnos, estilo Hearthstone, ambientado na mitologia grega: você escolhe um deus, semideus ou titã e enfrenta a IA com um deck de 10 cartas. Desenvolvido em **C++17 com Qt 6 (Qt Widgets)** como projeto final da unidade curricular **PRG203405 — Programação Orientada a Objetos** (CST em Eletrônica Industrial, IFSC Campus Florianópolis).

> **Status:** versão 1 (v1) implementada: partida completa contra a IA, 20 cartas, 9 personagens, histórico e opções em arquivo. As cartas ainda usam arte provisória (placeholder). Apresentação prevista para 11/12/2026.

---

## Sumário

- [Visão geral](#visão-geral)
- [Como jogar](#como-jogar)
- [Requisitos](#requisitos)
- [Como compilar e executar](#como-compilar-e-executar)
- [Testes do modelo](#testes-do-modelo)
- [Estrutura do repositório](#estrutura-do-repositório)
- [Dados editáveis](#dados-editáveis)
- [Arquitetura e conceitos de POO](#arquitetura-e-conceitos-de-poo)
- [Documentação](#documentação)
- [Roadmap](#roadmap)
- [Autor e créditos](#autor-e-créditos)

---

## Visão geral

| | |
| --- | --- |
| Gênero | Jogo de cartas por turnos (1 jogador contra IA) |
| Tema | Mitologia grega, com tom cômico |
| Linguagem | C++17 |
| Interface | Qt 6.12.1 — Qt Widgets |
| Build | CMake (Qt Creator 21) |
| Plataforma | Windows, janela de 1366×768 |

O objetivo acadêmico é demonstrar, de forma justificada, os conceitos de POO da disciplina: encapsulamento, herança, classe abstrata, polimorfismo, associação, agregação, composição, sobrecarga, ciclo de vida de objetos, coleções, persistência e biblioteca gráfica.

## Como jogar

1. Escolha um dos 9 personagens. A IA recebe um personagem aleatório.

   | Classe | Vida | Escudo | Poder (dano / custo) | Personagens |
   | --- | --- | --- | --- | --- |
   | Deus | 30 | 10 | 5 / 5 | Zeus, Poseidon, Hades |
   | Semideus | 20 | 15 | 2 / 1 | Hércules, Perseu, Jasão |
   | Titã | 40 | 5 | 2 / 2 | Cronos, Oceano, Hiperião |

2. Cada lado recebe um deck de **10 cartas** (5 neutras + 5 da classe do herói), compra 3 e pode fazer **mulligan**.
3. A cada turno a **renda** de Dracmas sobe +1 (até 6), o estoque acumula até 10 e você compra 1 carta.
4. No seu turno, em qualquer ordem: jogue **Criaturas** e **Feitiços** pagando Dracmas, ataque com suas criaturas e use o **poder do herói** (1 vez). O turno dura no máximo 60 segundos.
5. Vence quem zerar a vida do herói adversário (o escudo absorve o dano antes da vida).

Palavras-chave das criaturas: **Provocar** (deve ser atacada primeiro), **Investida** (ataca no turno em que entra) e **Proteção** (ignora o primeiro dano).

### Controles

| Ação | Como fazer |
| --- | --- |
| Jogar uma carta | Clique na carta da mão. Se ela precisar de alvo, clique depois no alvo (borda vermelha) |
| Atacar | Clique na sua criatura (borda verde = pode atacar) e depois na criatura ou no herói inimigo |
| Usar o poder do herói | Clique no botão do poder e depois no alvo |
| Cancelar uma seleção | Esc, botão direito ou clique numa área vazia do campo |
| Encerrar o turno | Botão **Encerrar turno** (o turno também acaba sozinho após 60 s) |
| Desistir | Aba **Opções**, à esquerda (conta como derrota) |
| Pausa entre as ações da IA | Aba **Opções** (200 a 5000 ms, salva em `opcoes.txt`) |

Passe o mouse sobre uma carta para ver o texto completo.

As regras completas estão em [`docs/DOCUMENTO_DE_PROJETO.md`](docs/DOCUMENTO_DE_PROJETO.md).

## Requisitos

- **Qt 6.12.1** com o módulo Qt Widgets (instalado pelo Qt Online Installer / Maintenance Tool)
- **Qt Creator 21** (recomendado) ou CMake 3.16+ na linha de comando
- Kit **Qt 6.12.1 MinGW 64-bit** (GCC 15.1, instalado junto com o Qt), com suporte a **C++17**

## Como compilar e executar

### Pelo Qt Creator (recomendado)

1. **Arquivo → Abrir Arquivo ou Projeto…** e selecione o `CMakeLists.txt` da raiz.
2. Escolha o kit **Qt 6.12.1** e confirme.
3. Selecione o alvo **mitomagia** e clique em **Executar** (Ctrl+R).

### Pela linha de comando

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="<pasta-do-kit-Qt>"   # ex.: C:/Qt/6.12.1/mingw_64
cmake --build build --config Release
```

O executável fica em `build/`. A pasta `dados/` é copiada para junto do executável durante o build. Para rodar fora do Qt Creator, a pasta `bin` do kit (ex.: `C:/Qt/6.12.1/mingw_64/bin`) precisa estar no `PATH`, ou rode `windeployqt` no executável para copiar as DLLs do Qt.

Prefira uma pasta de build com caminho curto (ex.: `C:/build/MITOMAGIA`): caminhos muito longos fazem o CMake emitir avisos no Windows.

### Repetir uma partida (semente fixa)

```bash
mitomagia --semente 42
```

Com `--semente N`, todas as partidas daquela execução usam a mesma sequência aleatória: mesmo herói da IA, mesma ordem dos decks, mesmo sorteio de quem começa. A semente de cada partida aparece na aba **Opções**. No Qt Creator, coloque `--semente 42` em **Projetos → Executar → Argumentos da linha de comando**.

### Desenvolvimento com o Claude Code

O `.mcp.json` registra o servidor MCP do Qt Creator (`http://127.0.0.1:3901`), que permite ao Claude Code compilar, rodar e analisar o projeto usando o kit configurado no Qt Creator. Para funcionar, o Qt Creator precisa estar aberto (uma instância só), com o servidor ativo em **Editar → Preferências → IA → Qt Creator MCP Server** na porta 3901.

## Testes do modelo

As regras do jogo ficam em C++ puro e são testadas no terminal, sem interface gráfica:

```bash
cmake --build build --target mitomagia_testes
./build/mitomagia_testes        # no Windows: build\mitomagia_testes.exe
```

O programa imprime o resultado de cada verificação (142 na v1) e termina com código diferente de zero se alguma falhar. Ele também está registrado no CTest (`ctest --test-dir build`), o que permite rodá-lo pelo painel de testes do Qt Creator. Os avisos de "linha ignorada" que saem no console são esperados: vêm dos testes que leem arquivos com linhas propositalmente inválidas.

## Estrutura do repositório

```
MITOMAGIA/
├── CMakeLists.txt          # build: biblioteca do modelo, jogo (Qt) e testes
├── CLAUDE.md               # contexto do projeto para o Claude Code
├── .mcp.json               # servidor MCP do Qt Creator (127.0.0.1:3901) para o Claude Code
├── README.md
├── dados/                  # cartas.txt e herois.txt (editáveis sem recompilar)
├── docs/
│   ├── DOCUMENTO_DE_PROJETO.md   # requisitos, regras de negócio, catálogo de cartas
│   ├── MODELAGEM_UML.md          # dicionário de classes, relações, decisões de projeto
│   ├── uml/                      # MITOMAGIA.asta, diagramas/ (PNG) e gerar_uml_astah.js
│   └── prompts/                  # prompts usados no desenvolvimento
├── recursos/
│   ├── recursos.qrc        # embute a pasta arte/ no executável
│   └── arte/               # cartas/<id>.png e herois/<personagem>.png
├── src/
│   ├── modelo/             # regras do jogo — C++ puro
│   ├── persistencia/       # leitura e gravação dos arquivos .txt
│   ├── interface/          # telas e widgets Qt
│   └── main.cpp
└── testes/                 # testes do modelo no terminal
```

## Dados editáveis

| Arquivo | Conteúdo | Quando é usado |
| --- | --- | --- |
| `dados/cartas.txt` | As 20 cartas da v1: tipo, categoria, classe, custo, atributos e efeitos | Lido ao iniciar |
| `dados/herois.txt` | Classes e personagens: vida, escudo e poder | Lido ao iniciar |
| `historico.txt` | Uma linha por partida: data, herói e classe do jogador, herói da IA, resultado, turnos | Gerado pelo jogo, junto do executável |
| `opcoes.txt` | Preferências do jogador (pausa da IA) | Gerado pelo jogo quando a pausa é alterada |

Os arquivos usam texto simples, uma linha por registro e campos separados por `;`. As colunas estão em [`dados/FORMATO.md`](dados/FORMATO.md). Para criar ou balancear cartas, basta editar `dados/cartas.txt` — não é preciso recompilar. Uma linha inválida é ignorada e avisada no console; o jogo continua com as demais.

### Arte

Cada carta procura `recursos/arte/cartas/<id>.png` (ex.: `N1.png`) e cada herói `recursos/arte/herois/<personagem>.png` (ex.: `Zeus.png`). Sem a imagem, a carta é desenhada com a cor da classe e o nome. Depois de acrescentar uma imagem, rode o CMake de novo (no Qt Creator: **Build → Run CMake**) para ela entrar no `.qrc`. O formato de cada imagem e a lista das 29 imagens estão em [`recursos/arte/LEIAME.md`](recursos/arte/LEIAME.md). A origem de cada uma é registrada em [`recursos/arte/CREDITOS.md`](recursos/arte/CREDITOS.md).

## Arquitetura e conceitos de POO

O código é dividido em três camadas; a interface depende do modelo, nunca o contrário.

| Camada | Pasta | Responsabilidade |
| --- | --- | --- |
| Modelo | `src/modelo/` | Regras, turnos, combate, efeitos e IA (C++ puro) |
| Persistência | `src/persistencia/` | Ler cartas/heróis/opções e gravar o histórico |
| Interface | `src/interface/` | Telas Qt, cliques, timers |

Principais decisões:

- **Ownership explícito:** cada `Jogador` cria (`new`) e destrói (`delete`) todas as suas cartas; deck, mão, descarte e mesa apenas guardam ponteiros.
- **Polimorfismo:** `Carta` é abstrata (`jogar()`, `tipo()`, `clonar()`), com `Criatura` e `Feitico`; `Jogador` é abstrato, com `JogadorHumano` e `JogadorIA`.
- **Herança só onde o comportamento muda:** Monstro/Lacaio e as classes de herói diferem apenas em dados e são modelados com `enum class` e atributos.
- **Sobrecarga com sentido no domínio:** `Atributos + Atributos` (buff), `Criatura::atacar(Criatura&)` / `atacar(Heroi&)`, `operator<<` para o log e para os arquivos.

A rastreabilidade completa (conceito → classe → justificativa) está em [`docs/MODELAGEM_UML.md`](docs/MODELAGEM_UML.md).

![Visão geral do modelo](docs/uml/diagramas/2_visao_geral_modelo.png)

Os 7 diagramas (camadas, visão geral, partida e jogadores, cartas e efeitos, persistência, enumerações e interface) estão no projeto do Astah [`docs/uml/MITOMAGIA.asta`](docs/uml/MITOMAGIA.asta) e em PNG em [`docs/uml/diagramas/`](docs/uml/diagramas/).

## Documentação

| Documento | Conteúdo |
| --- | --- |
| [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md) | Requisitos (RF/RNF), regras de negócio (RN01–RN34), catálogo de cartas, interface, persistência, critérios de aceite, backlog |
| [Modelagem UML](docs/MODELAGEM_UML.md) | Arquitetura, diagrama e dicionário de classes, enumerações, relacionamentos, decisões de projeto (DP01–DP11) e desvios aprovados na implementação |
| [Checklist da v1](docs/CHECKLIST_V1.md) | Critérios de aceite da seção 10, item a item, com a evidência e como conferir cada um |
| [Roteiro da apresentação](docs/ROTEIRO_APRESENTACAO.md) | Demonstração com semente fixa, código a mostrar e perguntas prováveis sobre as decisões de POO |
| [Formato dos dados](dados/FORMATO.md) | Colunas de `cartas.txt` e `herois.txt` |

## Roadmap

A v1 cobre: partida completa contra a IA, 3 classes de herói, 20 cartas, interface Qt e persistência em `.txt`. Ideias para versões seguintes (novas classes de herói, Armadilhas, Equipamentos, deck maior, IA com níveis de dificuldade e outras) estão no backlog da seção 12 do [Documento de Projeto](docs/DOCUMENTO_DE_PROJETO.md).

## Autor e créditos

- **Autor:** Henzo Gabriel Scheeffer
- **Unidade curricular:** PRG203405 — Programação Orientada a Objetos, IFSC Campus Florianópolis
- **Regras:** inspiradas em Hearthstone; onde a documentação não define uma regra, vale a do Hearthstone.
- **Nome:** homenagem ao jogo fictício *Mitomagia* da série *Percy Jackson e os Olimpianos*. Projeto acadêmico, sem fins comerciais.
- **Arte:** apenas imagens próprias ou de licença livre (domínio público / CC0), com a origem registrada.
