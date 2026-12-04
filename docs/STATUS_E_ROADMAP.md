# MITOMAGIA — Status e roadmap

Este arquivo diz onde o projeto está e o que vem depois. O histórico de cada etapa, com datas, números de testes e medições, fica em [relatorios/](relatorios/LEIAME.md).

## 1. Onde o projeto está

- **v1 completa.** As 4 etapas do desenvolvimento foram aprovadas. O jogo roda partidas inteiras contra a IA, lê as cartas e os heróis de arquivos `.txt` e grava o histórico. Os 7 critérios de aceite estão atendidos; a arte das cartas e dos heróis entrou na v1.1 ([checklist](CHECKLIST_V1.md)).
- **v1.1 concluída**, pelo prompt [02_finalizacao_reestruturacao_v1_1.md](prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md). O prazo era 02/12/2026, e as Etapas 0 e A a F terminaram em 04/12/2026.
- **Código congelado** desde 04/12/2026. Até a apresentação de 11/12/2026, o tempo vai para o ensaio com o [roteiro](ROTEIRO_APRESENTACAO.md). Só entra mudança de código para corrigir um defeito.

| Etapa da v1.1 | O que entra | O que mostra de POO | Situação |
| --- | --- | --- | --- |
| 0 | Reestruturação do repositório para iniciantes | — | concluída |
| A | Os 7 achados dos testes de 29/11 ([lista](relatorios/v1_0_extra_testes_e_equilibrio.md#5-desvios-da-uml-e-pendências)) | Cada objeto informa o dano que sofreu de fato (encapsulamento) | concluída |
| B | Equilíbrio das classes, mudando só `dados/herois.txt` e `dados/cartas.txt` | O ganho de as classes serem dados (DP03) | concluída: com a mesma IA nos dois lados, cada classe vence entre 46% e 54% contra as outras ([relatório](relatorios/v1_1_etapaB_equilibrio.md)) |
| C | Tela de Regras e opção de ligar e desligar o relógio do turno (itens do backlog) | Mais uma tela no `QStackedWidget`; `Opcoes` ganha um atributo | concluída |
| D | Pacote do jogo para rodar num Windows sem Qt | — | concluída: alvo `pacote` do CMake (README, seção 4.6) |
| E | Arte das 20 cartas e dos 9 heróis e imagens do README | — | concluída: 29 imagens no jogo, capa e logo no README; faltam só as capturas de tela |
| F | Revisão, regressão e congelamento do código | — | concluída: revisão de código sem problema crítico, 45 mil partidas simuladas sem violação e documentos finais ([relatório](relatorios/v1_1_etapaF_fechamento.md)) |

**Depende do autor:**
- tirar as 7 capturas de tela ([lista](imagens/LEIAME.md)); eu as coloco no README e no Documento;
- gerar de novo no Astah os diagramas 3, 4, 5 e 7 (o script já tem os dados);
- confirmar com o professor se o `static_cast` é aceito;
- gerar o pacote de reserva de novo, se o código mudar, e ensaiar com o roteiro.

## 2. Roteiro de versões

O backlog da seção 12 do [Documento de Projeto](DOCUMENTO_DE_PROJETO.md) foi organizado em versões, da mais segura para a mais trabalhosa. A coluna "POO" diz o que cada item acrescenta para mostrar na disciplina.

### v1.2 — Mais estratégia (depois da apresentação)

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **Poderes além de dano** (cura, regenerar escudo, gerar Dracma) | Médio | O poder vira um `Efeito`, reaproveitando a classe existente |
| **Gatilhos extras** (início e fim de turno) | Médio | Novos valores de `Gatilho`; a `Partida` dispara no começo e no fim do turno |
| **Palavras-chave extras** (roubo de vida, veneno, furtividade) | Médio | Novos atributos e regras em `Criatura` |
| **Efeitos extras** (destruir, invocar, regenerar escudo, buff por N turnos) | Médio | Novos `TipoEfeito` (DP08); o buff temporário exige desfazer o efeito (DP10) |
| **Deck de 15 cartas** | Baixo | Só dados e uma constante |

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

**Recomendação:** até 11/12, fazer só a v1.1, que melhora a apresentação sem risco. Se sobrar tempo depois, o item de maior valor para a nota é a **IA com níveis**: mostra herança e polimorfismo numa classe nova, sem mexer nas regras. A Carta Armadilha também serve, mas mexe no fluxo da partida.
