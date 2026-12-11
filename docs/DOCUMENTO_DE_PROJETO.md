# MITOMAGIA — Documento de Projeto

<p align="center"><img src="imagens/logo.png" alt="Logo do MITOMAGIA" width="160"></p>

Criado em 28/11/2026 · atualizado em 10/12/2026 · Henzo Gabriel Scheeffer

> Este arquivo é a versão oficial do documento de projeto. Ao alterar uma regra, atualize-o junto com o código e os dados.

MITOMAGIA é um jogo de cartas por turnos, estilo Hearthstone, ambientado na mitologia grega, em que 1 jogador enfrenta a IA. É o projeto final de PRG203405 — Programação Orientada a Objetos, desenvolvido em C++ com Qt e apresentado em 11/12/2026. Este documento define requisitos, regras e escopo; a modelagem de classes está em [MODELAGEM_UML.md](MODELAGEM_UML.md).

| Identificação | |
| --- | --- |
| Projeto | MITOMAGIA — jogo de cartas por turnos |
| Unidade curricular | PRG203405 — Programação Orientada a Objetos, 5º semestre |
| Curso | CST em Eletrônica Industrial — IFSC Campus Florianópolis |
| Versão do documento | 1.5 |
| Apresentação | 11/12/2026 (último dia de aula: 18/12/2026) |
| Avaliação | O professor confere o código, vê o jogo funcionando e faz questionamentos |

## 1. Introdução

### 1.1 Objetivo

Desenvolver um jogo funcional que demonstre, de forma justificada, os conceitos de POO da disciplina: classes e encapsulamento, herança, classe abstrata, polimorfismo, associação, agregação, composição, sobrecarga, ciclo de vida de objetos, coleções, persistência e biblioteca gráfica (Qt).

### 1.2 Escopo

O jogo tem uma partida completa contra a IA, 3 classes de herói, 40 cartas (Criaturas e Feitiços), interface gráfica em Qt e persistência em arquivos de texto. Ele cresceu em três versões:

| Versão | O que trouxe |
| --- | --- |
| v1 | O jogo completo, com 20 cartas e decks de 10 |
| v1.1 | Equilíbrio das classes, Tela de Regras, relógio opcional e a arte das cartas e dos heróis |
| v1.2 | Mais 20 cartas e decks de 20, fundos nas telas, balões de batalha e um `.zip` que roda sem o Qt |

Tudo o que foi adiado está no backlog (seção 12). Onde este documento não definir uma regra, vale a regra do Hearthstone.

### 1.3 Glossário

| Termo | Significado |
| --- | --- |
| Dracma | Moeda da Grécia Antiga que inspirou a moeda do jogo; paga as cartas e o poder do herói |
| Renda | Dracmas recebidos no início de cada turno (1 a 6) |
| Estoque | Dracmas acumulados pelo jogador (máximo 10) |
| Herói | Personagem do jogador; perde quem tiver a vida do herói zerada |
| Escudo | Pontos do herói que absorvem o dano antes da vida; não se recuperam |
| Poder | Ataque do herói: 1 vez por turno, com custo em Dracmas |
| Criatura | Carta que fica na mesa e combate; categorias Monstro e Lacaio |
| Feitiço | Carta de efeito imediato |
| Carta neutra | Carta que pode estar no deck de qualquer classe |
| Deck | As 20 cartas de um jogador no início da partida; durante o jogo, as que ainda não foram compradas |
| Mão | Cartas compradas e ainda não jogadas (máximo 10) |
| Mesa | Criaturas em campo (máximo 7 por jogador) |
| Descarte | Cartas usadas, destruídas ou perdidas; volta a ser deck quando o deck acaba |
| Mulligan | Troca de cartas da mão inicial |
| Palavra-chave | Habilidade fixa de uma criatura: Provocar, Investida, Proteção |
| Gatilho | Momento em que um efeito dispara: ao jogar (feitiços), ao entrar em campo, ao morrer ou enquanto a criatura estiver na mesa |
| Buff | Aumento de ataque e/ou vida de uma criatura; na tela, "bônus" |
| Balão de batalha | Número que sobe sobre a carta ou o herói quando algo muda: vida, escudo, cura, bônus ou Proteção perdida |

### 1.4 Referências

- Ementa de PRG203405 — PPC do CST em Eletrônica Industrial, IFSC Campus Florianópolis (2021).
- Material das Aulas 1 a 9 da disciplina.
- DEITEL, P. J.; DEITEL, H. M. C++: como programar. 5. ed. São Paulo: Pearson Prentice Hall, 2006.
- BEZERRA, E. Princípios de análise e projeto de sistemas com UML. Rio de Janeiro: Elsevier, 2002.
- BLANCHETTE, J.; SUMMERFIELD, M. C++ GUI programming with Qt 4. 2. ed. New York: Prentice Hall, 2010.
- Hearthstone — referência de regras para o que este documento não definir.

## 2. Visão geral do produto

| Item | Definição |
| --- | --- |
| Gênero | Jogo de cartas por turnos (estilo Hearthstone) |
| Tema | Mitologia grega — deuses, semideuses, titãs, criaturas e figuras famosas |
| Tom | Cômico, estilo Hearthstone: nomes e efeitos com humor |
| Inspirações | Hearthstone (base), Magic: The Gathering, Yu-Gi-Oh!, Legends of Runeterra, Pokémon TCG, Gwent e Clash Royale. O nome vem de Mitomagia, jogo fictício da série *Percy Jackson e os Olimpianos* |
| Modo | 1 jogador contra IA |
| Plataforma | Windows, aplicação desktop, janela de 1366×768 |

## 3. Requisitos funcionais

Todos fazem parte da v1. A v1.2 mudou o RF03: os decks passaram de 10 para 20 cartas.

| ID | Requisito |
| --- | --- |
| RF01 | Exibir menu inicial com Jogar, Regras, Histórico e Sair |
| RF02 | Permitir escolher um dos 9 personagens (3 por classe); a IA recebe um personagem aleatório |
| RF03 | Montar o deck de cada lado com 10 cartas neutras + 10 da classe do herói, embaralhadas |
| RF04 | Distribuir a mão inicial de 3 cartas e permitir mulligan |
| RF05 | Sortear quem começa e dar o bônus de Dracmas a quem joga em segundo |
| RF06 | No início do turno, aplicar a renda e comprar 1 carta |
| RF07 | Jogar cartas da mão pagando Dracmas e escolhendo o alvo quando houver |
| RF08 | Atacar com criaturas da mesa |
| RF09 | Usar o poder do herói 1 vez por turno |
| RF10 | Encerrar o turno por botão ou automaticamente após 60 s (relógio que pode ser desligado nas Opções) |
| RF11 | Permitir ao jogador desistir pela aba Opções |
| RF12 | IA joga seu turno sozinha, uma ação por vez, com pausa entre ações |
| RF13 | Exibir o log de eventos da partida e, desde a v1.2, balões com as mudanças de vida, escudo, bônus e Proteção |
| RF14 | Exibir tela de vitória/derrota com resumo (turnos, dano causado, cartas jogadas) |
| RF15 | Gravar cada partida no histórico e exibir histórico e estatísticas por herói |
| RF16 | Carregar cartas e heróis de arquivos de texto ao iniciar |
| RF17 | Salvar e carregar as preferências do jogador (pausa da IA e relógio do turno) |

## 4. Requisitos não funcionais

| ID | Requisito |
| --- | --- |
| RNF01 | C++17, Qt 6.12.1 (Qt Widgets), CMake, Qt Creator 21.0.0 |
| RNF02 | Código 100% autoral; conceitos das aulas podem ser usados, código do professor não |
| RNF03 | Apenas recursos de C++ vistos no semestre: classes, encapsulamento, construtores/destrutores, herança, classe abstrata, virtual/override, destrutor virtual, sobrecarga de métodos/construtores/operadores, new/delete com ownership explícito, std::vector, std::string, enum class, ofstream/ifstream/stringstream |
| RNF04 | Não usar: unique_ptr/shared_ptr, templates próprios, std::map, \<algorithm\>, lambdas, try/catch, dynamic_cast, herança múltipla, friend, static, move semantics |
| RNF05 | Regras do jogo em C++ puro, sem dependência do Qt; única exceção isolada: GeradorAleatorio encapsula o QRandomGenerator |
| RNF06 | Cartas e heróis editáveis em arquivos .txt, sem recompilar |
| RNF07 | Arte das cartas própria, de licença livre (domínio público) ou gerada por IA com a autorização do professor (registrada em 04/12/2026), incluída como recurso do Qt (.qrc) |
| RNF08 | Semente aleatória fixa opcional, para reproduzir uma partida na apresentação |
| RNF09 | Interface legível em 1366×768 |

## 5. Regras de negócio

### 5.1 Partida

| ID | Regra |
| --- | --- |
| RN01 | O jogador escolhe um personagem; a IA recebe um personagem aleatório |
| RN02 | Cada deck tem 20 cartas: as 10 neutras + as 10 da classe do herói, embaralhadas. Os decks de heróis da mesma classe têm as mesmas cartas |
| RN03 | Cada lado compra 3 cartas e pode fazer mulligan |
| RN04 | Quem começa é sorteado; quem joga em segundo recebe 1 ou 2 Dracmas (aleatório), uma única vez |
| RN05 | Início do turno: a renda sobe +1 (até 6), o jogador recebe a renda (estoque até 10) e compra 1 carta |
| RN06 | Durante o turno, em qualquer ordem: jogar cartas, atacar com criaturas e usar o poder (1 vez) |
| RN07 | O turno termina pelo botão "Encerrar turno" ou após 60 s; o limite vale também para a IA. Com o relógio desligado na aba Opções, nenhum turno tem limite de tempo |
| RN08 | Vence quem zerar a vida do herói adversário |
| RN09 | Desistir conta como derrota; só o jogador pode desistir, a IA nunca desiste |

### 5.2 Dracmas

| ID | Regra |
| --- | --- |
| RN10 | Renda inicial de 1 Dracma por turno, +1 a cada turno, até 6 |
| RN11 | Estoque máximo de 10 Dracmas; o excedente é perdido |
| RN12 | Dracmas pagam cartas e o poder do herói; não existe compra de cartas com Dracmas |
| RN13 | Cartas podem aumentar a própria renda, reduzir a do adversário ou roubar Dracmas, enquanto estiverem na mesa ou por N turnos; a renda fica sempre entre 1 e 6 |

Os limites de 6 e 10 vieram de uma simulação de balanceamento: com custos de 1 a 6 e o deck de 10 cartas da v1, renda 10 e estoque 20 geravam sobra de Dracmas a partir do turno 8.

### 5.3 Heróis

| Classe | Vida | Escudo | Dano do poder | Custo do poder | Personagens |
| --- | --- | --- | --- | --- | --- |
| Deus | 30 | 10 | 5 | 5 | Zeus, Poseidon, Hades |
| Semideus | 20 | 15 | 2 | 1 | Hércules, Perseu, Jasão |
| Titã | 35 | 5 | 2 | 2 | Cronos, Oceano, Hiperião |

| ID | Regra |
| --- | --- |
| RN14 | Vida, escudo e poder são definidos pela classe; personagens da mesma classe mudam apenas nome e arte |
| RN15 | O escudo absorve dano antes da vida |
| RN16 | O herói não ataca diretamente: seu ataque é o poder, usado no máximo 1 vez por turno |
| RN17 | Na v1, todos os poderes causam dano |

### 5.4 Cartas

| Tipo | Atributos | Descrição |
| --- | --- | --- |
| Criatura — Monstro | Custo, ataque, vida, palavras-chave | Monstros míticos: mais caros, menos frequentes, mais dano e/ou vida |
| Criatura — Lacaio | Custo, ataque, vida, palavras-chave | Guerreiros comuns: mais baratos e frequentes, equilibram o deck |
| Feitiço | Custo, efeito, alvo | Efeito imediato |

| ID | Regra |
| --- | --- |
| RN18 | Monstro e Lacaio são categorias da mesma carta Criatura; mudam apenas visual e balanceamento |
| RN19 | Na v1 não há raridade; a raridade funcional está no backlog (seção 12) |
| RN20 | Cada carta tem arte individual |

### 5.5 Palavras-chave, gatilhos e efeitos

| Elemento | Tipo | Comportamento |
| --- | --- | --- |
| Provocar | Palavra-chave | Inimigos só atacam outros alvos depois de destruir esta criatura |
| Investida | Palavra-chave | Pode atacar no turno em que entra em campo |
| Proteção | Palavra-chave | Ignora o primeiro dano recebido |
| Ao entrar em campo | Gatilho | Efeito disparado quando a criatura é jogada |
| Ao morrer | Gatilho | Efeito disparado quando a criatura é destruída |
| Dano | Efeito | Causa X de dano a uma criatura ou herói |
| Cura | Efeito | Restaura X de vida, sem passar do máximo |
| Comprar carta | Efeito | Compra X cartas do deck |
| Ganhar Dracmas | Efeito | +X Dracmas, respeitando o estoque máximo de 10 |
| Buff | Efeito | +X de ataque e/ou vida, permanente, em uma criatura na mesa |
| Aumentar renda | Efeito | +X de renda, enquanto a carta estiver na mesa ou por N turnos |
| Roubar Dracmas | Efeito | Retira X Dracmas do adversário e adiciona ao próprio estoque |
| Reduzir renda | Efeito | −X de renda do adversário, enquanto a carta estiver na mesa ou por N turnos |

| ID | Regra |
| --- | --- |
| RN21 | O jogador escolhe o alvo de cada efeito que exige alvo |

### 5.6 Combate

| ID | Regra |
| --- | --- |
| RN22 | Criaturas atacam criaturas ou o herói adversário; havendo Provocar, a criatura com Provocar é atacada primeiro |
| RN23 | Dano mútuo: atacante e defensor causam dano um ao outro |
| RN24 | Criatura recém-jogada não ataca no mesmo turno, salvo com Investida |
| RN25 | Cada criatura ataca no máximo 1 vez por turno |
| RN26 | O dano persiste entre turnos até a criatura ser curada |
| RN27 | Criatura com vida 0 é destruída e vai para o descarte |

### 5.7 Deck, mão, mesa e descarte

| ID | Regra |
| --- | --- |
| RN28 | Limite da mão: 10 cartas; carta comprada com a mão cheia vai direto para o descarte |
| RN29 | Limite da mesa: 7 criaturas por jogador |
| RN30 | O descarte recebe criaturas destruídas, feitiços usados e cartas perdidas por mão cheia |
| RN31 | Quando o deck acaba, o descarte é embaralhado e vira o novo deck |

### 5.8 Inteligência artificial

| ID | Regra |
| --- | --- |
| RN32 | IA simples, por regras fixas, com comportamento equilibrado |
| RN33 | A IA não vê a mão do jogador |
| RN34 | A IA executa uma ação por vez, com pausa entre elas, e respeita o limite de 60 s |

### 5.9 Regras interpretadas

Detalhes que as regras acima não fixavam. O código segue estas interpretações desde a v1:

- A renda começa em 0, então o primeiro turno já dá renda 1.
- "Por N turnos" vale nos próximos N inícios de turno do jogador afetado.
- O bônus de 1 ou 2 Dracmas de quem joga em segundo vai para o estoque em `iniciar()`.
- O poder do herói ignora Provocar, como no Hearthstone.
- Um efeito de entrada sem alvo válido em jogo não dispara, mas a criatura entra mesmo assim. Se existe alvo válido, é preciso escolhê-lo.
- Se os dois heróis morrem na mesma ação, vence quem está na vez.
- `turno` soma os turnos dos dois lados.
- O mulligan só vale antes do primeiro turno. A carta nova é comprada antes de a antiga voltar ao deck.
- O relógio de 60 s recomeça a cada turno e, ao zerar, encerra o turno de quem está na vez, humano ou IA. Enquanto a pergunta "Desistir?" está aberta, os dois timers ficam parados.
- Com o relógio desligado na aba Opções, nenhum turno tem limite de tempo: o do humano acaba no botão, e a IA encerra o seu quando não tem mais o que fazer. Religado no meio de um turno, o relógio começa de novo em 60 s.
- Com `--semente N`, todas as partidas daquela execução usam a semente N.
- Uma carta com efeito de entrada que tem alvo válido em jogo exige o segundo clique. Sem alvo válido, ela é jogada direto.

## 6. Catálogo de cartas

40 cartas: 10 neutras + 10 por classe — 27 Criaturas (14 Monstros, 13 Lacaios) e 13 Feitiços, com custos de 1 a 6. Todas usam apenas os elementos da seção 5.5. As de número 1 a 5 de cada grupo são da v1; as de 6 a 10 entraram na v1.2. A fonte dos números é o `dados/cartas.txt`; o texto entre parênteses é a frase cômica da carta.

| # | Nome | Classe | Tipo | Custo | Atq/Vida | Efeito |
| --- | --- | --- | --- | --- | --- | --- |
| N1 | Hoplita Estagiário | Neutra | Criatura — Lacaio | 1 | 1/2 | Provocar (ainda está lendo o manual do escudo) |
| N2 | Mercador de Azeite | Neutra | Criatura — Lacaio | 2 | 1/3 | Ao entrar em campo: ganha 2 Dracmas |
| N3 | Centauro Atrasado | Neutra | Criatura — Monstro | 4 | 4/3 | Investida (chega correndo, como sempre) |
| N4 | Oráculo com Spoiler | Neutra | Feitiço | 2 | — | Compra 2 cartas |
| N5 | Imposto do Olimpo | Neutra | Feitiço | 3 | — | Rouba 3 Dracmas do adversário |
| N6 | Sátiro Flautista Desafinado | Neutra | Criatura — Lacaio | 1 | 1/1 | Ao entrar em campo: causa 1 de dano a um alvo (ninguém pediu bis) |
| N7 | Flecha no Calcanhar | Neutra | Feitiço | 1 | — | Causa 2 de dano a uma criatura |
| N8 | Harpia Trombadinha | Neutra | Criatura — Monstro | 3 | 3/3 | Ao entrar em campo: rouba 1 Dracma do adversário |
| N9 | Grifo do Correio Olímpico | Neutra | Criatura — Monstro | 4 | 3/3 | Ao entrar em campo: compra 1 carta (entrega no prazo dos deuses) |
| N10 | Minotauro Perdido | Neutra | Criatura — Monstro | 5 | 6/4 | — (procura a saída do labirinto desde sempre) |
| D1 | Raio Mal Calibrado | Deus | Feitiço | 3 | — | Causa 4 de dano a um alvo |
| D2 | Néctar Vencido | Deus | Feitiço | 2 | — | Cura 5 de vida de um alvo |
| D3 | Sacerdote Dizimista | Deus | Criatura — Lacaio | 3 | 2/3 | Enquanto estiver na mesa: +1 de renda |
| D4 | Ciclope Ferreiro | Deus | Criatura — Monstro | 5 | 4/6 | Ao entrar em campo: +2 de ataque em uma criatura aliada |
| D5 | Cérbero Carente | Deus | Criatura — Monstro | 6 | 5/5 | Provocar; Ao morrer: causa 2 de dano ao herói inimigo |
| D6 | Ganimedes, o Copeiro | Deus | Criatura — Lacaio | 2 | 1/3 | Ao entrar em campo: cura 2 de vida de um alvo (serve néctar até a quem não pediu) |
| D7 | Coruja de Atena, Fiscal de Prova | Deus | Criatura — Lacaio | 3 | 2/4 | Ao entrar em campo: compra 1 carta |
| D8 | Águia Fofoqueira do Olimpo | Deus | Criatura — Monstro | 4 | 5/3 | Ao entrar em campo: causa 2 de dano ao herói inimigo (conta tudo para o chefe) |
| D9 | Ira Divina Parcelada | Deus | Feitiço | 4 | — | Causa 3 de dano a um alvo; causa 2 de dano ao herói inimigo |
| D10 | Fênix com Seguro de Vida | Deus | Criatura — Monstro | 6 | 5/6 | Ao morrer: cura 6 de vida do seu herói |
| S1 | Argonauta Remador | Semideus | Criatura — Lacaio | 1 | 2/1 | Investida |
| S2 | Treino com Quíron | Semideus | Feitiço | 1 | — | +1/+1 permanente em uma criatura aliada |
| S3 | Pégaso sem Freio | Semideus | Criatura — Monstro | 3 | 3/2 | Investida; Proteção |
| S4 | Velo de Ouro Falsificado | Semideus | Feitiço | 4 | — | Ganha 2 Dracmas; +1 de renda por 3 turnos |
| S5 | Hidra Indecisa | Semideus | Criatura — Monstro | 5 | 3/6 | Ao morrer: compra 1 carta (cresceu outra cabeça) |
| S6 | Ícaro, Piloto Estagiário | Semideus | Criatura — Lacaio | 2 | 3/1 | Investida (a cera é da mais barata) |
| S7 | Sandálias Aladas de Segunda Mão | Semideus | Feitiço | 2 | — | +1 de ataque permanente em uma criatura aliada; compra 1 carta |
| S8 | Atalanta, Treinadora de Corrida | Semideus | Criatura — Lacaio | 3 | 2/1 | Investida; Ao entrar em campo: +1/+1 em uma criatura aliada |
| S9 | Teseu e o Novelo Embolado | Semideus | Criatura — Lacaio | 4 | 2/3 | Proteção; Ao entrar em campo: compra 1 carta |
| S10 | Cavalo de Troia (Presente!) | Semideus | Criatura — Monstro | 6 | 3/5 | Ao morrer: causa 3 de dano ao herói inimigo (tem gente aí dentro) |
| T1 | Carregador de Céu Júnior | Titã | Criatura — Lacaio | 2 | 1/3 | Provocar |
| T2 | Ninfa de Oceano | Titã | Criatura — Lacaio | 2 | 2/2 | Ao entrar em campo: cura 3 de vida do seu herói |
| T3 | Fogo de Prometeu (Sem Nota) | Titã | Feitiço | 3 | — | Causa 3 de dano a uma criatura e compra 1 carta |
| T4 | Hora do Lanche de Cronos | Titã | Feitiço | 4 | — | Causa 2 de dano a um alvo; −1 de renda do adversário por 2 turnos |
| T5 | Talos, o Portão de Bronze | Titã | Criatura — Monstro | 6 | 4/6 | Provocar |
| T6 | Gigante de Pedra Sonolento | Titã | Criatura — Monstro | 4 | 2/6 | Provocar (dorme em serviço, mas dorme na frente) |
| T7 | Amnésia de Mnemósine | Titã | Feitiço | 3 | — | −1 de renda do adversário por 2 turnos; compra 1 carta |
| T8 | Atlas, o Carregador Sênior | Titã | Criatura — Monstro | 5 | 3/6 | Provocar (foi ele quem treinou o Júnior) |
| T9 | Cobrador de Pedágio do Tártaro | Titã | Criatura — Lacaio | 3 | 2/3 | Enquanto estiver na mesa: −1 de renda do adversário |
| T10 | Colo de Gaia | Titã | Feitiço | 3 | — | +3 de vida permanente em uma criatura aliada; cura 3 de vida do seu herói |

Identidade das classes: Deus = dano direto e cura, cartas caras e fortes; Semideus = ataques rápidos e buffs baratos; Titã = defesa (Provocar, vida alta) e controle da renda do adversário.

## 7. Interface do usuário

| Item | Definição |
| --- | --- |
| Janela | 1366×768 |
| Disposição | Campo do jogador embaixo, IA em cima |
| Interação | Clicar na carta e depois no alvo |
| Cartas | Arte, custo, ataque/vida e texto do efeito |
| Log de eventos | Canto esquerdo da tela |
| Fundos | Vista do Olimpo nos menus; mesa de mármore no mulligan e na partida |
| Balões de batalha | Sobem sobre a carta ou o herói: vermelho = vida, azul = escudo, verde = cura, roxo = bônus, amarelo = Proteção perdida |
| Opções na partida | Aba "Opções" com o botão "Desistir", a pausa da IA e o relógio do turno |

Fluxo de telas:

1. Menu inicial — Jogar, Regras, Histórico, Sair.
2. Seleção de herói — os 9 personagens com vida, escudo e poder.
3. Mulligan — mão inicial com troca de cartas.
4. Partida.
5. Resultado — vitória ou derrota com resumo; volta ao menu.
6. Histórico e estatísticas — acessado pelo menu.
7. Regras ("Como jogar") — acessada pelo menu; resume as regras deste documento.

### 7.1 Galeria

Capturas da v1.2, com a partida da demonstração (`--semente 14174`).

| | |
| --- | --- |
| ![Menu](imagens/tela_1_menu.jpg) Menu inicial | ![Seleção de herói](imagens/tela_2_selecao_heroi.jpg) Seleção de herói |
| ![Mulligan](imagens/tela_3_mulligan.jpg) Mulligan | ![Partida, escolhendo o alvo](imagens/tela_4_partida.jpg) Partida: escolhendo o alvo de um feitiço |
| ![Partida, com balões](imagens/tela_5_baloes.jpg) Partida: balões de batalha | ![Partida, com criaturas dos dois lados](imagens/tela_6_mesa_cheia.jpg) Partida: criaturas dos dois lados |
| ![Resultado](imagens/tela_7_resultado.jpg) Resultado | ![Histórico e estatísticas](imagens/tela_8_historico.jpg) Histórico e estatísticas |
| ![Regras](imagens/tela_9_regras.jpg) Regras, com a legenda dos balões | |

## 8. Persistência de dados

| Arquivo | Conteúdo | Operação |
| --- | --- | --- |
| cartas.txt | As 40 cartas: tipo, categoria, classe, custo, atributos e efeitos | Leitura ao iniciar |
| herois.txt | Classes e personagens: vida, escudo e poder | Leitura ao iniciar |
| historico.txt | Uma linha por partida: data, herói e classe do jogador, herói da IA, resultado, turnos | Gravação ao fim da partida; leitura na tela de histórico |
| opcoes.txt | Preferências do jogador (pausa da IA e relógio do turno) | Leitura e gravação |

Formato: texto, uma linha por registro, campos separados por ponto e vírgula. Estatísticas por herói são calculadas a partir do histórico, sem arquivo próprio. Se a pasta do jogo não permitir gravar, o jogo avisa uma vez, ao abrir, e continua funcionando.

## 9. Arquitetura e modelagem

| Camada | Responsabilidade | Tecnologia |
| --- | --- | --- |
| Interface | Exibir o estado, capturar cliques, timers de turno e da IA | Qt Widgets |
| Modelo | Regras do jogo, turnos, combate, efeitos e IA | C++ puro |
| Persistência | Ler cartas, heróis e opções; gravar o histórico | ifstream/ofstream + stringstream |

A interface depende do modelo, nunca o contrário. Diagrama de classes, dicionário de classes, relacionamentos, decisões de projeto e rastreabilidade dos conceitos de POO: [MODELAGEM_UML.md](MODELAGEM_UML.md).

## 10. Critérios de aceite da v1

A conferência de cada critério, com a evidência, está no [CHECKLIST_V1.md](CHECKLIST_V1.md). As versões seguintes mantêm todos eles; a v1.2 só mudou o número de cartas.

- [ ] Partida completa funcional, com timer e desistência (RF04–RF11, RN01–RN09)
- [ ] 3 classes de herói e 9 personagens (RF02, RN14–RN17)
- [ ] Todas as cartas da seção 6 com arte, entre Criaturas e Feitiços: 20 na v1, 40 desde a v1.2
- [ ] Palavras-chave, gatilhos e efeitos da seção 5.5
- [ ] IA simples jogando com pausa (RF12, RN32–RN34)
- [ ] Telas da v1 (RF01, RF13, RF14, seção 7)
- [ ] Persistência em arquivos de texto (RF15–RF17, seção 8)

## 11. Itens em aberto

1. ~~Revisar o catálogo de cartas (seção 6): nomes, custos, atributos e efeitos.~~ **Concluído** na Etapa B da v1.1: simulações de 3.000 partidas por confronto mostraram a Titã forte demais (vencia 93% contra Deus e 98% contra Semideus com a mesma IA nos dois lados). Mudaram só 4 números: a vida da Titã (40 → 35), o Carregador de Céu Júnior (1/4 → 1/3) e o Talos (4/8 com Provocar e Proteção → 4/6 só com Provocar). Agora cada classe vence entre 46% e 54% contra cada uma das outras. As medições estão no [relatório da Etapa B](relatorios/v1_1_etapaB_equilibrio.md).
2. ~~Revisar a modelagem UML.~~ **Concluído** na Etapa 4 da v1: as seções 3 a 6 da [MODELAGEM_UML.md](MODELAGEM_UML.md) foram reescritas a partir do código final, e os diagramas do Astah foram gerados de novo. Na v1.2, o documento foi reestruturado em fichas e conferido membro por membro com o código.
3. ~~Equilibrar o deck de 20.~~ **Concluído** na Etapa 4 da v1.2: as mesmas simulações, com 10 números ajustados, todos de cartas novas. Cada confronto fica entre 46% e 54%. As medições estão no [relatório da Etapa 4](relatorios/v1_2_etapa4_deck20.md).

## 12. Backlog de melhorias

| Melhoria | Descrição | Status |
| --- | --- | --- |
| Classe Criatura (renomear, ex.: Besta) | Classe de herói extra do briefing original | Ideia |
| Classe Seres da Natureza | Classe de herói extra do briefing original | Ideia |
| Classe Mercenários | Dano rápido, armadilhas e roubo de Dracmas | Ideia |
| Classe Comerciantes | Bônus, feitiços e combos que aumentam geração e rendimento de Dracmas | Ideia |
| Carta Armadilha | Carta oculta acionada por gatilhos e combos; destrói ou causa dano de surpresa | Ideia |
| Carta Equipamento | Definir se é aplicada no herói ou numa criatura e o que altera | Ideia |
| Carta Arma | Diferenciar de Equipamento | Ideia |
| Carta Personagem | Ser ou herói diferente do herói do jogador; definir diferença mecânica para Criatura | Ideia |
| Poderes além de dano | Cura, regenerar escudo, gerar Dracma | Ideia |
| Raridade funcional | Raridade passa a indicar cartas mais raras e mais poderosas | Ideia |
| Palavras-chave extras | Roubo de vida, veneno, furtividade | Ideia |
| Efeitos extras | Destruir, invocar, regenerar escudo; buff em cartas na mão ou no deck; buff temporário (por N turnos) | Ideia |
| Gatilhos extras | Início e fim de turno | Ideia |
| Tribos | Criaturas de um mesmo grupo que se fortalecem entre si | Ideia |
| Combos entre tipos | Sequências Monstro → Feitiço → Armadilha com efeito extra | Ideia |
| Deck maior | De 10 para 20 cartas | Implementado (v1.2) |
| Deck de 30 cartas | Depende da montagem de baralho e de mais cartas | Ideia |
| Alvos mais seguros | Hoje o poder e os feitiços podem mirar o próprio lado, como no Hearthstone. Três opções: o poder só em inimigos (a RN16 o chama de ataque); alvos por tipo de efeito, com dano só em inimigos e cura e buff só em aliados (novos valores de `TipoAlvo`); ou confirmação na tela antes de causar dano a si mesmo | Ideia |
| IA mais complexa | Níveis de dificuldade | Ideia |
| Montagem de baralho | Jogador escolhe as cartas do deck | Ideia |
| Tela de Regras | Como jogar | Implementada (v1.1) |
| Tela de Opções completa | Velocidade da IA, ligar/desligar timer | Implementada (v1.1) |
| Salvar partida em andamento | Gravar e reconstruir o estado completo (mão, mesa, deck, efeitos) | Ideia |

## 13. Histórico de revisões

| Versão | Data | Alterações |
| --- | --- | --- |
| 1.5 | 10/12/2026 | v1.2: deck de 20 e catálogo de 40 cartas (RF03, RN02 e seções 1.2, 1.3, 6, 8, 10 e 11); balões e fundos (RF13 e seção 7); aviso de pasta sem gravação (seção 8); regras interpretadas reunidas na seção 5.9; "Alvos mais seguros" no backlog |
| 1.4 | 04/12/2026 | RNF07: arte gerada por IA aceita, com a autorização do professor; arte das 20 cartas e dos 9 heróis incluída |
| 1.3 | 04/12/2026 | Tela de Regras e opção de ligar e desligar o relógio do turno (backlog implementado): RF01, RF10, RF17, RN07 e seções 7, 8 e 12 |
| 1.2 | 04/12/2026 | Equilíbrio das classes: Titã com 35 de vida, Carregador de Céu Júnior 1/3, Talos 4/6 só com Provocar; item 1 da seção 11 concluído |
| 1.1 | 29/11/2026 | Este arquivo passa a ser a versão oficial; RNF07 sem CC0; colunas do historico.txt conferidas com o código; contagem de criaturas e feitiços da seção 6 corrigida (12 e 8); glossário com os 4 gatilhos; RN19 sem raridade na v1; item 2 da seção 11 concluído; revisão de texto |
| 1.0 | 28/11/2026 | Documento reestruturado como documentação de projeto; modelagem UML criada |
| 0.3 | 28/11/2026 | Simulação de balanceamento (renda máx. 6, estoque máx. 10); catálogo de 20 cartas |
| 0.2 | 28/11/2026 | Regras fechadas em rodadas de esclarecimento; escopo da v1 definido |
| 0.1 | 27/11/2026 | Escolha do projeto, tema MITOMAGIA e briefing inicial |
