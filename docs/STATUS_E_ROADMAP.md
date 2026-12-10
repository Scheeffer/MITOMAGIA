# MITOMAGIA — Status e roadmap

Este arquivo diz onde o projeto está e o que vem depois. O histórico de cada etapa, com datas, números de testes e medições, fica em [relatorios/](relatorios/LEIAME.md).

## 1. Onde o projeto está

- **v1 completa.** As 4 etapas do desenvolvimento foram aprovadas. O jogo roda partidas inteiras contra a IA, lê as cartas e os heróis de arquivos `.txt` e grava o histórico. Os 7 critérios de aceite estão atendidos; a arte das cartas e dos heróis entrou na v1.1 ([checklist](CHECKLIST_V1.md)).
- **v1.1 concluída** em 04/12/2026, pelo prompt [02_finalizacao_reestruturacao_v1_1.md](prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md): reestruturação do repositório, os 7 achados, o equilíbrio das classes, a Tela de Regras, o pacote para Windows e a arte. Os detalhes estão nos [relatórios](relatorios/LEIAME.md).
- **v1.2 "Acabamento" em andamento**, pelo prompt [03_acabamento_v1_2.md](prompts/desenvolvimento/03_acabamento_v1_2.md). Prazo: **quarta, 09/12/2026**. A quinta fica livre para o ensaio com o [roteiro](ROTEIRO_APRESENTACAO.md), e a apresentação é na sexta, 11/12/2026.

### 1.1 Etapas da v1.2

| Etapa | O que entra | O que mostra de POO | Situação |
| --- | --- | --- | --- |
| 0 | Preparação: push da v1.1, tag `v1.1`, kit Release e este roadmap | — | concluída: tag `v1.1` no commit `be2c7a9`, configuração Release em `C:\build\MITOMAGIA-Release` |
| 1 | Ícone do jogo, executável sem a janela de console, versão 1.2 | — | concluída: `MITOMAGIA.exe` com ícone e versão 1.2.0, Release sem console ([relatório](relatorios/v1_2_etapa1_icone_versao.md)) |
| 2 | Fundos: vista do Olimpo nos menus e mesa de mármore branco na partida | Classe abstrata `TelaComFundo`, com método virtual puro e herança em vários níveis | concluída: 7 telas com fundo e painéis escuros, fontes Cinzel e Nunito, moldura nos retratos ([relatório](relatorios/v1_2_etapa2_fundos.md)) |
| 3 | Balões de dano, cura, bônus e Proteção sobre as cartas e os heróis | Classe de valor `EventoBatalha` com sobrecarga de construtores; a tela só conversa com a `Partida` | concluída: 5 tipos de balão, a `Partida` como único caminho das mudanças, 3 achados corrigidos e 4 easter eggs ([relatório](relatorios/v1_2_etapa3_baloes.md)) |
| 4 | Deck de 20 cartas e 20 cartas novas (catálogo de 40), com novo equilíbrio | Cartas novas só com dados: nenhuma classe nova (DP03 e DP08) | concluída: equilíbrio na meta e semente nova da demo, a 14174 ([relatório](relatorios/v1_2_etapa4_deck20.md)) |
| 5 | Pacote portátil zipado: extrair e clicar em `MITOMAGIA.exe` | — | concluída: zip de 24,5 MB pelo alvo `pacote`, testado com o `PATH` limpo; falta o autor testar num PC sem o Qt ([relatório](relatorios/v1_2_etapa5_pacote_zip.md)) |
| 6 | UML completa e documentos atualizados para a v1.2 | — | pendente |
| 7 | Regressão, pacote candidato e capturas de tela | — | pendente |
| 8 | Varredura do repositório em rodadas, até não sobrar informação errada nem legado; tag `v1.2` | — | pendente |

**Cronograma:**

| Dia | O que acontece |
| --- | --- |
| Sáb 05/12 | Etapas 0 e 1; desenho das 20 cartas novas; imagens de fundo; Etapa 2 |
| Dom 06/12 | Etapas 2 e 3; arte das cartas novas |
| Seg 07/12 | Etapa 4 |
| Ter 08/12 | Decisão sobre o deck de 20 até 12h; Etapas 5 e 6 |
| Qua 09/12 | Etapas 7 e 8; tag `v1.2` |

**Corte:** se o deck de 20 não estiver equilibrado até terça às 12h, a v1.2 sai com o deck de 10 da v1.1, e as cartas novas passam para a v1.3. Nenhuma outra etapa depende da Etapa 4.

**Depende do autor:**
- autorizar o push e as tags;
- gerar no Gemini as 2 imagens de fundo e as artes das cartas novas;
- testar o pacote num Windows sem Qt;
- gerar de novo os diagramas no Astah (Etapa 6);
- tirar as capturas de tela ([lista](imagens/LEIAME.md)) na Etapa 7;
- confirmar com o professor se o `static_cast` é aceito;
- ensaiar com o roteiro.

## 2. Roteiro de versões

O backlog da seção 12 do [Documento de Projeto](DOCUMENTO_DE_PROJETO.md) foi organizado em versões, da mais segura para a mais trabalhosa. A coluna "POO" diz o que cada item acrescenta para mostrar na disciplina.

### v1.3 — Mais estratégia (depois da apresentação)

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **Poderes além de dano** (cura, regenerar escudo, gerar Dracma) | Médio | O poder vira um `Efeito`, reaproveitando a classe existente |
| **Gatilhos extras** (início e fim de turno) | Médio | Novos valores de `Gatilho`; a `Partida` dispara no começo e no fim do turno |
| **Palavras-chave extras** (roubo de vida, veneno, furtividade) | Médio | Novos atributos e regras em `Criatura` |
| **Efeitos extras** (destruir, invocar, regenerar escudo, buff por N turnos) | Médio | Novos `TipoEfeito` (DP08); o buff temporário exige desfazer o efeito (DP10) |
| **Alvos mais seguros:** hoje vale a regra do Hearthstone, e o poder e os feitiços podem mirar o próprio lado. Opções: o poder só em inimigos (a RN16 o chama de ataque); alvos por tipo de efeito (dano só em inimigos, cura e buff só em aliados); ou confirmação antes de causar dano a si mesmo | Baixo a médio | Novos valores de `TipoAlvo` e a regra concentrada em `Efeito::alvoEhValido` e `Partida::podeUsarPoder` |

### v2.0 — Conteúdo novo

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **Carta Armadilha** | Alto | Terceira subclasse de `Carta`: reforça o polimorfismo de `jogar()` e `podeSerJogada()` |
| **Equipamento e Arma** | Alto | Nova subclasse de `Carta`, ou um efeito no herói (a decidir) |
| **Novas classes** (Mercenários, Comerciantes, Seres da Natureza, Besta) | Médio cada | Linhas novas em `herois.txt` e cartas novas; sem código, se os efeitos já existirem |
| **Tribos e Combos** | Alto | Nova consulta na `Mesa` e um registro das jogadas do turno |
| **Raridade funcional** | Baixo | Atributo novo em `Carta` e regra na montagem do deck |

### v2.x — Sistemas maiores

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **IA com níveis de dificuldade** | Médio | Subclasses de `JogadorIA` (fácil, normal, difícil) sobrescrevendo as escolhas: bom exemplo de herança e polimorfismo |
| **Montagem de baralho** | Alto | Nova tela e um deck salvo em arquivo |
| **Salvar partida em andamento** | Alto | Gravar e reconstruir todo o estado; o mais arriscado do backlog |
| **Deck de 30 cartas** | Médio | Exige montagem de baralho e mais cartas |

**Recomendação:** até 11/12, só a v1.2, que melhora a apresentação e a distribuição do jogo. Depois, o item de maior valor para a nota é a **IA com níveis**: mostra herança e polimorfismo numa classe nova, sem mexer nas regras. A Carta Armadilha também serve, mas mexe no fluxo da partida.
