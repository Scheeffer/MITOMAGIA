# MITOMAGIA — Status e roteiro de atualizações

29/11/2026 · Faltam 12 dias para a apresentação (11/12/2026).

## 1. Status em uma frase

A **v1 está completa e estável**: as 4 etapas foram aprovadas, o jogo roda partidas inteiras contra a IA e grava o histórico. Só falta a **arte** das 29 imagens (critério 3 da seção 10).

| Item | Situação |
| --- | --- |
| Código | Modelo (3,6 mil linhas), persistência (1,2 mil) e interface Qt (2,8 mil); 21 classes de modelo e persistência e 8 de interface |
| Build | 0 erros e 0 avisos (`-Wall -Wextra`) no kit Qt 6.12.1 MinGW |
| Testes | 143 verificações, 0 falhas |
| Documentação | UML e diagramas do Astah atualizados, checklist da v1, roteiro da apresentação, guia da arte |
| Critérios de aceite | 6 de 7 atendidos; falta a arte |

## 2. Onde paramos

- **Git:** o `main` local está 2 commits à frente do GitHub (guia da arte e roteiro), mais 4 arquivos sem commit: a correção do log abaixo (`Efeito.h`, `Efeito.cpp` e um teste em `TestesPartida.cpp`) e este relatório. Falta o seu commit e o push.
- **Arte:** o guia está em `recursos/arte/LEIAME.md`; ainda não há nenhuma imagem.
- **Seção 11 do Documento de Projeto:** "revisar o catálogo de cartas" continua em aberto. Os testes de equilíbrio abaixo mostram que vale fazer.

## 3. Testes de hoje

| Teste | Resultado |
| --- | --- |
| `mitomagia_testes` | 143 OK (1 novo, para a correção abaixo) |
| **45 mil partidas simuladas** com jogadas aleatórias (3,3 milhões de ações), conferindo cartas, limites, Dracmas e vida a cada ação | **0 violações**; nenhuma partida travou (a mais longa teve 77 turnos) |
| **27 mil partidas** com o lado humano jogando com estratégia (carta mais cara, alvo certo, ataque) | 0 violações; usadas para medir o equilíbrio |
| Partidas pela interface | Duas: uma completa (Cronos contra Hércules, até a desistência) e o início da demo com `--semente 251`, que bate com o roteiro. Testados: mulligan, jogar com e sem alvo, Provocar, poder, fim do turno pelo relógio de 60 s, deck refeito com o descarte, aba Opções, desistência, resultado e histórico após reiniciar |

**Bug corrigido:** o log da Cura mostrava o valor da carta, não o que foi curado. Por exemplo, "Cronos recupera 3 de vida" com o Cronos já de vida cheia. O mesmo valia para "ganha X Dracmas" com o estoque no limite. Agora o log mostra o valor real (`Efeito.cpp`).

**Achados pequenos, ainda não corrigidos** (entram na v1.1):

1. **Dano causado:** a estatística da tela de resultado soma o dano nominal, inclusive o que a Proteção anulou e o que passou da vida do alvo.
2. **Diálogo "Desistir?":** os botões aparecem em inglês ("Yes"/"No").
3. **Textos do log:** "1 Dracmas", no plural; "Mercador de Azeite é destruída", no feminino; "Hoplita ataca Hoplita", sem dizer de quem é cada uma.
4. **Deck refeito:** o log não avisa quando o descarte vira deck.
5. **Cor da classe Titã:** é um verde parecido com a borda de "pode jogar", o que pode confundir.
6. **"Renda 1 (base 0)":** aparece para quem ainda não jogou o primeiro turno.
7. **Layout:** o centro da tela muda um pouco de altura quando a mensagem do turno ocupa duas linhas.

**Equilíbrio entre as classes** (% de vitórias do lado humano com estratégia; linha = classe do humano, coluna = classe da IA):

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 17% | 32% | 3% |
| Semideus | 15% | 30% | 1% |
| **Titã** | **58%** | **79%** | 14% |

Leia as diferenças entre linhas e colunas, não o valor absoluto: a IA joga melhor que este jogador simulado. Mesmo assim, o sinal é claro:
- **Titã é forte demais:** 40 de vida, Talos e Carregador com Provocar, redução de renda.
- **Semideus é a classe mais fraca:** só 20 de vida.

Isso bate com o seu histórico, em que a única vitória foi com o Cronos.

## 4. Próximos passos até a apresentação

1. **Commit e push** do que está no `main` local.
2. **Arte:** fazer ou conseguir as 29 imagens, seguindo `recursos/arte/LEIAME.md`.
3. **Equilíbrio:** ajustar números em `dados/cartas.txt` e `dados/herois.txt`, sem recompilar. Por exemplo, Titã com 35 de vida e Semideus com 22. Depois, medir de novo.
4. **`static_cast`:** confirmar com o professor.
5. **Congelar o código** por volta de 05/12 e ensaiar com o `docs/ROTEIRO_APRESENTACAO.md`.

## 5. Roteiro de atualizações

O backlog da seção 12 do Documento de Projeto foi organizado em versões, da mais segura para a mais trabalhosa. A coluna "POO" diz o que cada item acrescenta para mostrar na disciplina.

### v1.1 — Polimento (antes de 11/12, baixo risco)

| Melhoria | Esforço | POO |
| --- | --- | --- |
| Corrigir os 7 achados pequenos da seção 3 | Baixo | — |
| Equilíbrio das classes (só dados) | Baixo | Mostra o ganho de as classes serem dados (DP03) |
| **Tela de Regras** (backlog) | Baixo | Mais uma tela no QStackedWidget |
| **Tela de Opções completa** (backlog): ligar/desligar o timer, além da pausa da IA | Baixo | Opcoes ganha um atributo |

### v1.2 — Mais estratégia (após a apresentação, ou antes se sobrar tempo)

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **Poderes além de dano** (cura, regenerar escudo, gerar Dracma) | Médio | O poder vira um Efeito, reaproveitando a classe existente |
| **Gatilhos extras** (início e fim de turno) | Médio | Novos valores de Gatilho; a Partida dispara no começo e no fim do turno |
| **Palavras-chave extras** (roubo de vida, veneno, furtividade) | Médio | Novos atributos e regras em Criatura |
| **Efeitos extras** (destruir, invocar, regenerar escudo, buff por N turnos) | Médio | Novos TipoEfeito (DP08); o buff temporário exige desfazer o efeito (DP10) |
| **Deck de 15 cartas** | Baixo | Só dados e uma constante |

### v2.0 — Conteúdo novo

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **Carta Armadilha** | Alto | Terceira subclasse de Carta: reforça o polimorfismo de `jogar()` e `podeSerJogada()` |
| **Equipamento e Arma** | Alto | Nova subclasse de Carta, ou um efeito no herói (decidir) |
| **Novas classes** (Mercenários, Comerciantes, Seres da Natureza, Besta) | Médio cada | Linhas novas em `herois.txt` e cartas novas; sem código, se os efeitos já existirem |
| **Tribos e Combos** | Alto | Nova consulta na Mesa e um registro das jogadas do turno |
| **Raridade funcional** | Baixo | Atributo novo em Carta e regra na montagem do deck |

### v2.x — Sistemas maiores

| Melhoria | Esforço | POO |
| --- | --- | --- |
| **IA com níveis de dificuldade** | Médio | Subclasses de JogadorIA (fácil, normal, difícil) sobrescrevendo as escolhas: bom exemplo de herança e polimorfismo |
| **Montagem de baralho** | Alto | Nova tela e um Deck salvo em arquivo |
| **Salvar partida em andamento** | Alto | Gravar e reconstruir todo o estado; o mais arriscado do backlog |
| **Deck de 30 cartas** | Médio | Exige montagem de baralho e mais cartas |

**Recomendação:** até 11/12, fazer só a v1.1 e a arte, que melhoram a apresentação sem risco. Se sobrar tempo, o item de maior valor para a nota é a **IA com níveis**: mostra herança e polimorfismo em uma classe nova, sem mexer nas regras. A Carta Armadilha também serve, mas mexe no fluxo da partida.
