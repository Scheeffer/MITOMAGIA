# MITOMAGIA — Roteiro da apresentação

Apresentação em 11/12/2026. O professor vai ver o jogo funcionando, ler o código e perguntar sobre as decisões de POO. O roteiro tem 4 partes (abertura, demonstração, código e testes) e, no fim, as perguntas prováveis com resposta curta. Os tempos são sugestões: ajuste ao tempo que a banca der.

## Antes de começar

- [ ] Qt Creator aberto com o projeto, compilado sem avisos.
- [ ] `mitomagia_testes` rodado: 218 verificações, 0 falhas.
- [ ] Nos argumentos de execução do `mitomagia`, `--semente 14174` (**Projects → Run → Command line arguments**; em português, **Projetos → Executar → Argumentos da linha de comando**).
- [ ] `historico.txt` com algumas partidas, para a tela de Histórico não abrir vazia.
- [ ] Projetor: a janela abre em 1366×768 e aceita encolher até 1128×664. Maximize-a e confira se o texto das cartas está legível.
- [ ] Plano B: se o computador da sala não tiver Qt, leve num pendrive o `MITOMAGIA_v1.2_windows.zip`, gerado pelo alvo `pacote` do CMake (README, seção 4.7). Na sala, extraia e abra o `demo_semente_14174.bat`. Gere o zip de novo depois da última mudança no código.
- [ ] Se a banca costuma interromper com perguntas, desligue o relógio na aba Opções ("Relógio de 60 s por turno"): nenhum turno terá limite de tempo.

## 1. Abertura (1 min)

- Jogo de cartas por turnos estilo Hearthstone, mitologia grega em tom cômico, 1 jogador contra a IA.
- Três camadas: **modelo** (regras em C++ puro), **persistência** (arquivos .txt) e **interface** (Qt Widgets). A interface depende do modelo, nunca o contrário (DP11).
- Decisão central: o **Jogador é o único dono das suas cartas**; deck, mão, descarte e mesa só guardam ponteiros (DP01).

## 2. Demonstração (6 a 8 min)

Com `--semente 14174` e o herói **Zeus**, a partida começa sempre igual:

| | Valor |
| --- | --- |
| Herói da IA | Hércules (Semideus) |
| Quem começa | Você |
| Sua mão inicial | Néctar Vencido, Sacerdote Dizimista, Hoplita Estagiário |
| Suas próximas compras | Flecha no Calcanhar, Sátiro Flautista Desafinado, Cérbero Carente, Ira Divina Parcelada, Águia Fofoqueira do Olimpo, Grifo do Correio Olímpico |

Não troque cartas no mulligan: a troca muda as compras seguintes. Se você fizer jogadas diferentes das abaixo, as ações da IA também mudam.

Os turnos são os que aparecem na tela e contam os dois lados: os ímpares são seus, os pares são da IA.

| Passo | O que fazer | O que dizer |
| --- | --- | --- |
| 1 | Menu → Jogar → Zeus | 9 personagens, 3 por classe; as classes diferem só em números, lidos de `herois.txt` (DP03) |
| 2 | Mulligan → Confirmar sem marcar | Deck de 20: 10 cartas neutras e 10 da classe, copiadas do catálogo de 40. A IA também faz mulligan sozinha (troca as cartas de custo ≥ 5) |
| 3 | Turno 1: jogar o **Hoplita** e encerrar | Criatura com **Provocar**. Passe o mouse para mostrar o texto da carta |
| 4 | Turno 2 (IA): só assistir | A IA joga **uma ação por vez**, com pausa de um QTimer (DP05). O Pégaso tem **Investida**, mas é obrigado a atacar o Hoplita por causa do Provocar. Saem dois balões: "−Proteção" nele e "−2" no Hoplita |
| 5 | Turno 3: clicar na **Flecha** e no Pégaso | **Feitiço com alvo.** Os alvos válidos ficam com borda vermelha: a tela pergunta ao modelo (`podeJogarCarta`) em vez de repetir a regra (DP11). O Pégaso já perdeu a Proteção e morre |
| 6 | Ainda no turno 3: jogar o **Sátiro** no Hércules e encerrar | Gatilho **Ao entrar em campo**. O balão azul mostra que o dano saiu do escudo |
| 7 | Turno 5: jogar o **Sacerdote** | **Enquanto na mesa**: +1 de renda; some quando a criatura morre |
| 8 | Ainda no turno 5: atacar o Hércules com o **Sátiro** e encerrar | Clicar na sua criatura (borda verde) e depois no alvo. No turno 6, a IA joga as Sandálias no Ícaro: balão de bônus |
| 9 | Turno 7: usar o **poder** no Ícaro | 1 vez por turno, 5 Dracmas. A IA tem um Hoplita com Provocar na mesa, e o poder o ignora |
| 10 | Ainda no turno 7: clicar no **Sátiro** e tentar atacar o **Hércules**. Depois, atacar o Hoplita com o Sátiro e com o **Sacerdote**, e encerrar | O jogo recusa o primeiro ataque e mostra o motivo na barra do turno: "ataque primeiro uma criatura com Provocar". O Sátiro morre no ataque; o Hoplita, no segundo |
| 11 | Turno 9: jogar o **Cérbero**, atacar o Hércules com o **Sacerdote** e encerrar | O Cérbero tem dois comportamentos só com dados, sem classe nova (DP03 e DP08) |
| 12 | Turno 11: **Ira Divina** no Teseu, **Néctar** no Sacerdote, e atacar o Hércules com os dois | Um feitiço com **dois efeitos** (3 no alvo e 2 no herói). O Néctar mostra o balão de cura. Se encerrar o turno, o Cérbero morre no turno 12 e mostra o **Ao morrer**: 2 de dano no Hércules |
| 13 | Aba Opções → Desistir (ou jogar até o fim) | Tela de resultado com turnos, dano causado e cartas jogadas |
| 14 | Menu → Histórico | A partida foi gravada em `historico.txt`; estatísticas por herói e por classe |

**Se o tempo apertar:** pare depois do passo 10 e vá direto ao 13. Até ali já apareceram Provocar, feitiço, gatilho de entrada, renda, ataque, poder e 4 dos 5 balões; falta só o de cura.

Durante a demo, aponte o **log** à esquerda e o **relógio de 60 s** do turno.

Se sobrar tempo: **Menu → Regras** mostra o resumo das regras (os números das classes vêm de `herois.txt`), e a aba Opções mostra a caixa que liga e desliga o relógio, gravada em `opcoes.txt`.

## 3. Código (5 a 8 min)

Abra os arquivos nesta ordem no Qt Creator:

| Conceito | Onde mostrar | O que dizer |
| --- | --- | --- |
| Classe abstrata e polimorfismo | [Carta.h:34](../src/modelo/Carta.h#L34), [Criatura.cpp:33](../src/modelo/Criatura.cpp#L33), [Feitico.cpp:18](../src/modelo/Feitico.cpp#L18), [Partida.cpp:141](../src/modelo/Partida.cpp#L141) | `jogar()` é virtual pura. A Partida chama `carta->jogar()` sem saber se é Criatura ou Feitiço |
| Polimorfismo do jogador | [Jogador.h:50](../src/modelo/Jogador.h#L50), [JogadorIA.cpp:17](../src/modelo/JogadorIA.cpp#L17), [Partida.cpp:254](../src/modelo/Partida.cpp#L254), [TelaPartida.cpp:418](../src/interface/TelaPartida.cpp#L418) | A tela só chama `partida->executarAcaoAutomatica()`. A Partida pede `executarProximaAcao()` a quem está na vez, sem saber que é a IA e sem `dynamic_cast` |
| Classe abstrata na interface e herança em três níveis | [TelaComFundo.h:39](../src/interface/TelaComFundo.h#L39), [TelaComFundo.cpp:74](../src/interface/TelaComFundo.cpp#L74), [TelaMenu.cpp:93](../src/interface/TelaMenu.cpp#L93) | `caminhoDoFundo()` é virtual pura: a mãe desenha o fundo e cada tela só diz qual é a imagem. `TelaMenu` → `TelaComFundo` → `QWidget` (DP12) |
| Ownership (DP01) | [Catalogo.cpp:103](../src/persistencia/Catalogo.cpp#L103), [Jogador.cpp:22](../src/modelo/Jogador.cpp#L22), [Partida.cpp:47](../src/modelo/Partida.cpp#L47), [JanelaPrincipal.cpp:226](../src/interface/JanelaPrincipal.cpp#L226) | O catálogo entrega cópias (`clonar()`); o Jogador apaga as suas cartas; a Partida apaga os jogadores; a janela apaga a Partida |
| Destrutor virtual | [Carta.h:29](../src/modelo/Carta.h#L29), [Jogador.h:31](../src/modelo/Jogador.h#L31) | `delete` por ponteiro da base chama o destrutor da filha |
| Objeto não copiável | [Jogador.h:85](../src/modelo/Jogador.h#L85) | Construtor de cópia privado e sem corpo: uma cópia faria `delete` duplicado |
| Sobrecarga | [Criatura.cpp:126](../src/modelo/Criatura.cpp#L126) e [:135](../src/modelo/Criatura.cpp#L135), [Alvo.cpp:8](../src/modelo/Alvo.cpp#L8), [Atributos.cpp:14](../src/modelo/Atributos.cpp#L14), [Carta.h:70](../src/modelo/Carta.h#L70), [Carta.cpp:113](../src/modelo/Carta.cpp#L113) | `atacar(Criatura&, int&)` e `atacar(Heroi&)`; três construtores de Alvo; `+` soma buff, `==` compara id, `<<` escreve a carta |
| Classe de valor e sobrecarga de construtores | [EventoBatalha.h:33](../src/modelo/EventoBatalha.h#L33) e [:36](../src/modelo/EventoBatalha.h#L36), [Partida.cpp:261](../src/modelo/Partida.cpp#L261), [Partida.cpp:294](../src/modelo/Partida.cpp#L294) | Um construtor para números (dano, cura) e outro para bônus. `causarDano` aplica o dano e registra o evento; a tela busca a lista com `consumirEventos()` e mostra os balões (DP13) |
| Algoritmo à mão | [PilhaDeCartas.cpp:56](../src/modelo/PilhaDeCartas.cpp#L56) | Fisher-Yates sem `<algorithm>` |
| Persistência sem exceções | [Campos.cpp:60](../src/persistencia/Campos.cpp#L60) | `lerInteiro` confere o texto antes do `std::stoi`; arquivos conferidos com `is_open()` |
| Qt sem lambdas | [TelaPartida.cpp:174](../src/interface/TelaPartida.cpp#L174) | `connect` com slot nomeado |

A seção 8 de [MODELAGEM_UML.md](MODELAGEM_UML.md) liga cada conceito de POO a uma classe. Os 10 diagramas estão em [uml/diagramas](uml/diagramas/): para uma visão rápida, abra o 2 (mapa do modelo), o 4 (quem é dono das cartas) e o 5 (as cartas).

## 4. Testes (1 min)

Rode o `mitomagia_testes`: 218 verificações, 0 falhas. Destaque:
- **Regras isoladas da interface:** as regras são testadas no console, sem abrir janela.
- **Simulação contra a IA:** 30 partidas terminam sem travar, e no fim nenhuma carta sumiu nem foi duplicada.
- **Fora dos testes:** uma simulação de 45 mil partidas, refeita com o deck de 20 (Etapas 4 e 7 da v1.2), conferiu as regras a cada ação, sem nenhuma violação.

## Perguntas prováveis

| Pergunta | Resposta curta |
| --- | --- |
| Por que o Jogador é dono das cartas, e não o deck ou a mão? | A carta muda de zona o tempo todo. Se cada zona fosse dona, cada jogada transferiria a posse, com risco de `delete` duplicado ou vazamento (DP01) |
| Por que Monstro e Lacaio não são subclasses? | Têm os mesmos atributos e o mesmo comportamento. Herança sem comportamento diferente não se justifica; viraram um `enum class` (DP02) |
| Por que as classes de herói não são subclasses? | Só os números mudam, e eles vêm de `herois.txt` (DP03) |
| Por que existe a classe Alvo? | O alvo pode ser criatura ou herói. Uma base comum exigiria herança múltipla, porque Criatura já herda de Carta (DP07) |
| Para que serve `clonar()`? | O catálogo guarda `Carta*` e não sabe o tipo concreto. `clonar()` é a cópia polimórfica: cada tipo copia a si mesmo |
| Por que os efeitos não são uma hierarquia de classes? | Os efeitos diferem só em tipo, valor e alvo. Como valor, eles cabem numa linha do `cartas.txt` (DP08). A prova: as 20 cartas da v1.2 entraram sem nenhuma classe nova e sem nenhum `if` por carta |
| Por que a `TelaComFundo` é abstrata? | Não existe "uma tela qualquer": cada uma tem de dizer o seu fundo. O desenho fica num lugar só, sem repetir código em 7 telas (DP12) |
| Por que a tela não calcula os números dos balões? | Comparar o antes e o depois seria regra do jogo na tela (o que é escudo, Proteção, cura). A Partida registra cada mudança num `EventoBatalha`, e a tela só mostra (DP13) |
| Como a interface não tem regras? | A tela pergunta ao modelo (`podeJogarCarta`, `podeAtacar`, `podeUsarPoder`) para destacar jogadas, e a ação confere de novo (DP11) |
| Por que a IA faz uma ação por chamada? | Para a interface dar uma pausa entre as jogadas com QTimer, sem travar a janela (DP05) |
| Por que o GeradorAleatorio? | Concentra toda a aleatoriedade, isola o único uso do Qt no modelo e permite a semente fixa da demo (DP06) |
| E se o arquivo de cartas tiver erro? | A linha é ignorada e o jogo segue com as outras. O aviso sai no console ou, pelo Qt Creator, na Saída da aplicação. Nada de exceção |
| E se a pasta não permitir gravar? | `salvar()` devolve `false`, sem exceção. O jogo confere ao abrir e avisa uma vez, com a solução: a persistência responde e a janela avisa |
| Onde há `new` e onde há `delete`? | Cartas: `clonar()` → `Jogador::~Jogador`. Modelos: leitura do catálogo → `Catalogo::~Catalogo`. Jogadores: `Partida` → `~Partida`. Partida: `JanelaPrincipal` → `liberarPartida`. Widgets: posse por parent do Qt; o `BalaoDeValor` apaga a si mesmo no fim da animação (`deleteLater()`) |
| O que é o `static_cast<int>`? | Conversão explícita do `size()` do vetor (sem sinal) para `int`, para comparar com índices sem aviso do compilador |
| Como o "dano causado" do resultado é contado? | Só o dano efetivo. `receberDano()` devolve quanto o alvo perdeu de fato (encapsulamento): o dano anulado pela Proteção e o que passa da vida não contam. No combate, `atacar(Criatura&, int& danoSofrido)` devolve o dano causado e informa o do contra-ataque por referência |
| Por que a Tela de Regras lê o catálogo? | O texto das regras é fixo, mas os números das classes vêm de `herois.txt`, como na seleção de herói. As classes são dados (DP03): se o equilíbrio mudar, a tela acompanha |
| Onde fica a regra do relógio desligado? | O relógio de 60 s sempre foi um QTimer da interface (DP05). A opção só decide se ele corre; ela fica no `Opcoes` (persistência), e um `opcoes.txt` antigo, sem a chave, mantém o relógio ligado |
| Como as classes foram equilibradas? | Só com dados (DP03): uma simulação com a mesma IA nos dois lados mostrou a Titã vencendo 93% e 98%. A vida da Titã caiu para 35, o Carregador ficou 1/3 e o Talos perdeu a Proteção. Com o deck de 20, refiz as medições e ajustei 10 números das cartas novas. Nos dois casos, cada classe vence entre 46% e 54% contra as outras |

## Pontos fracos para assumir

- A IA segue regras fixas, de propósito; os níveis de dificuldade estão no backlog.
- A interface foi testada à mão; os testes automáticos cobrem o modelo e a persistência.
- `turno` soma os turnos dos dois lados (regra interpretada, registrada na seção 5.9 do [Documento de Projeto](DOCUMENTO_DE_PROJETO.md#59-regras-interpretadas)).
- Seis consultas públicas não são chamadas por ninguém, nem pelos testes: `Criatura::getCategoria()`, `getBase()` e `temProtecao()`, `Efeito::getDuracao()`, `PilhaDeCartas::getLimite()` e `Feitico::precisaDeAlvoAoJogar()`. Elas completam a interface das classes, mas poderiam sair.
- A arte foi gerada por IA (Google Gemini), com o uso autorizado pelo professor. Os prompts e a origem de cada imagem estão no repositório.
