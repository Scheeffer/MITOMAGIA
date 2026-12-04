# v1.1 · Etapa B — Equilíbrio das classes

| | |
| --- | --- |
| Data | 04/12/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa B |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 04/12/2026 |

## 1. Objetivo

Deixar as três classes de herói com a mesma força, mudando só `dados/herois.txt` e `dados/cartas.txt`. As medições de 29/11 ([relatório extra](v1_0_extra_testes_e_equilibrio.md#5-desvios-da-uml-e-pendências)) mostravam a Titã forte demais e o Semideus fraco.

**Critérios de aceite:**
- **Cenário (a), IA contra IA:** cada classe vence entre 40% e 60% contra cada uma das outras.
- **Cenário (b), humano com estratégia contra a IA:** a diferença entre a melhor e a pior linha da matriz cai pelo menos pela metade.

## 2. O que foi feito

### 2.1 Como foi medido

Um simulador descartável, fora do repositório (`C:\build\equilibrio`), escrito com as mesmas restrições de C++ do projeto:
- sem `static`, `auto`, lambdas, `<algorithm>` nem `<random>`;
- a aleatoriedade vem do `GeradorAleatorio`.

Ele usa uma **cópia** do modelo em que uma única linha muda: o lado "humano" também é um `JogadorIA`.

- **Cenário (a), IA contra IA:** os dois lados usam exatamente a mesma IA do jogo (mulligan e jogadas). Mede a força das classes.
- **Cenário (b), humano com estratégia:** o lado humano usa a mesma estratégia gulosa de 29/11 (carta mais cara, alvo certo, poder no inimigo, ataque). Do outro lado está a IA do jogo.
- **3.000 partidas por confronto** (9 confrontos por cenário: 54 mil partidas por medição), com **quem começa alternado exatamente**: 1.500 partidas para cada lado.
- No cenário (a), a chance de uma classe vencer a outra junta as partidas dos dois lados ("combinado").

### 2.2 Antes

Medido com o simulador novo, nos dados de antes da etapa.

**Cenário (a), IA contra IA:**

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 52,2% | 49,9% | 6,8% |
| Semideus | 49,6% | 50,1% | 2,5% |
| Titã | 92,9% | 98,2% | 48,8% |

Combinado: Deus vence Semideus em 50,2%; **Deus vence Titã em 6,9%; Semideus vence Titã em 2,1%**.

**Cenário (b), humano com estratégia contra a IA:**

| Humano \ IA | Deus | Semideus | Titã | Média da linha |
| --- | --- | --- | --- | --- |
| Deus | 15,7% | 30,8% | 2,4% | 16,3% |
| Semideus | 16,0% | 29,6% | 0,5% | 15,4% |
| Titã | 58,5% | 80,3% | 13,4% | 50,7% |

Diferença entre a melhor e a pior linha: **35,4 pontos**. A medição de 29/11, com o simulador antigo e quem começa sorteado, dava 35,0: as duas medições batem.

### 2.3 Em busca da causa

Variantes testadas com 1.000 a 2.000 partidas por confronto. Na coluna (b), a diferença entre a melhor e a pior linha.

| Variante | Deus × Semideus | Deus × Titã | Semideus × Titã | (b) |
| --- | --- | --- | --- | --- |
| Antes | 50,2% | 6,9% | 2,1% | 35,4 |
| Titã 35 de vida e Semideus 22 (sugestão de 29/11) | 49,0% | 8,2% | 4,1% | 31,5 |
| Talos sem Proteção | 50,8% | 26,4% | 11,2% | 14,7 |
| Talos com 6 de vida | 50,8% | 12,5% | 6,4% | 23,4 |
| Carregador 1/3 | 50,8% | 6,0% | 3,5% | 32,4 |
| Carregador custando 3 | 50,8% | 6,8% | 2,4% | 34,2 |
| Hora do Lanche sem reduzir renda | 50,8% | 14,5% | 2,8% | 31,0 |
| Ninfa curando 2 | 50,8% | 6,8% | 2,5% | 35,1 |
| Titã sem escudo | 50,8% | 8,0% | 3,5% | 32,4 |
| Poder da Titã custando 3 | 50,8% | 8,9% | 3,0% | 35,3 |
| Titã sem nenhum Provocar | 50,8% | 36,3% | 40,9% | 22,6 |
| Talos 4/6 só com Provocar, Titã 35, Semideus 22 | 49,0% | 50,5% | 42,0% | 11,4 |
| Idem, com Semideus 22 a 24 | 47% a 49% | 52% a 53% | 41% a 43% | 10,4 a 11,4 |
| Idem, com Velo de Ouro custando 3 | **37,9%** | 52,2% | 47,3% | 16,3 |
| **Talos 4/6 só com Provocar, Titã 35, Carregador 1/3** | 50,3% | 53,2% | 48,5% | 13,0 |

**O que as medições mostram:**
- A vida dos heróis quase não muda o resultado; a sugestão de 29/11 sozinha não basta.
- A causa é o **Talos com Provocar e Proteção juntos**. A IA ataca primeiro a criatura com Provocar, e o Talos (4/8) absorve o primeiro golpe e aguenta os seguintes.
- Tirar a Proteção do Talos e baixar a vida dele resolve Deus contra Titã.
- O Semideus contra a Titã só sobe quando a parede de Provocar fica mais fraca. O Carregador 1/3 faz isso sem tirar o Provocar.
- Mexer no Semideus (vida ou Velo de Ouro) desequilibra o confronto com o Deus.

### 2.4 A mudança escolhida (4 números, nos dois arquivos de dados)

| Onde | Antes | Depois |
| --- | --- | --- |
| `herois.txt`: vida da Titã | 40 | **35** |
| `cartas.txt`: T1 Carregador de Céu Júnior | 1/4, Provocar | **1/3**, Provocar |
| `cartas.txt`: T5 Talos, o Portão de Bronze | 4/8, Provocar e Proteção | **4/6, só Provocar** |

A identidade da Titã continua a mesma: defesa (Provocar e mais vida que as outras classes) e controle da renda do adversário. O Semideus ficou com 20 de vida; a sugestão de 22 não ajudou e mudaria mais um número.

### 2.5 Depois

3.000 partidas por confronto, com a mudança da seção 2.4.

**Cenário (a), IA contra IA:**

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 52,2% | 49,9% | 53,7% |
| Semideus | 49,6% | 50,1% | 49,8% |
| Titã | 46,6% | 51,8% | 50,7% |

Combinado: **Deus vence Semideus em 50,2%; Deus vence Titã em 53,5%; Semideus vence Titã em 49,0%.** Os três confrontos ficam dentro de 40% a 60%.

**Cenário (b), humano com estratégia contra a IA:**

| Humano \ IA | Deus | Semideus | Titã | Média da linha |
| --- | --- | --- | --- | --- |
| Deus | 15,7% | 30,8% | 25,3% | 24,0% |
| Semideus | 16,0% | 29,6% | 26,7% | 24,1% |
| Titã | 7,6% | 15,3% | 10,3% | 11,1% |

Diferença entre a melhor e a pior linha: **13,0 pontos**, contra 35,4 antes: caiu 63%, mais que a metade pedida.

A pior linha agora é a da Titã. O jogador simulado só sabe jogar a carta mais cara e atacar, e isso aproveita mal uma classe de defesa. A força das classes em si é a do cenário (a), em que os dois lados jogam igual.

### 2.6 Demo do roteiro (semente 251)

Um programa descartável refez pelo modelo, sem interface, os passos da seção 2 do roteiro:
- Zeus, sem mulligan;
- jogar Hoplita, Mercador, Raio, Sacerdote e Ciclope;
- atacar e usar o poder.

O log dos 14 primeiros turnos ficou **idêntico** com os dados antigos e com os novos. A demo é Zeus contra Jasão, que não usam nenhuma carta nem número da Titã. Herói da IA, mão inicial, compras e jogadas da IA não mudaram, e o roteiro não precisa de mudança. A demo continua mostrando:
- Provocar;
- gatilho de entrada;
- feitiço com alvo;
- renda;
- ataque e poder;
- o aviso novo do deck refeito.

**Arquivos alterados:**
- `dados/herois.txt` e `dados/cartas.txt`;
- `testes/DadosDeTeste.cpp`, com os valores esperados dos 9 personagens e das 20 cartas;
- `docs/DOCUMENTO_DE_PROJETO.md`: seções 5.3 e 6, item 1 da seção 11 concluído e versão 1.2;
- `README.md`: tabela das classes e próximas atualizações;
- `docs/STATUS_E_ROADMAP.md`: só o resultado final;
- este relatório e o índice.

## 3. Como testar na interface

1. Jogar → a coluna Titã mostra **Vida 35**.
2. Numa partida contra a Titã, passe o mouse no Talos: **4/6, Provocar**, sem Proteção. O Carregador de Céu Júnior aparece como **1/3**.
3. Com a semente 251, a demo do roteiro continua igual: Zeus contra Jasão; mão Hoplita, Mercador e Raio.

A IA continua difícil: venceu cerca de 80% das partidas simuladas contra o jogador guloso, com qualquer classe.

## 4. Build e testes

- Build pelo Qt Creator (Debug2): 0 erros e 0 avisos.
- `mitomagia_testes`: **157 verificações, 0 falhas**. Os testes "as 20 cartas do arquivo batem com a seção 6" e "os 9 personagens batem com a seção 5.3" conferem os números novos nos três lugares: dados, Documento e testes.
- Simulador: 54 mil partidas por medição, nenhuma inacabada (limite de 200 turnos).

## 5. Desvios da UML e pendências

**Desvios da UML:** nenhum. Só dados mudaram, e nenhum diagrama precisa ser gerado de novo.

**Pendências:**
- **Prazo:** a meta era terminar tudo em quarta, 02/12, e hoje é 04/12. Faltam as Etapas C (Tela de Regras e timer), D (pacote de reserva), E (arte) e F (fechamento). Proponho terminá-las até domingo, 06/12, para sobrar a semana do ensaio antes de 11/12.
- **Imagens:** vi que as 20 cartas, os 9 heróis, a capa e o logo já estão nas pastas, como `.jpg`. A exceção são o Zeus e o Poseidon, em `.png`. O jogo procura `.png`, então a Etapa E converte, corta e reduz. Ela só começa quando você avisar que as imagens estão prontas.
- **`docs/prompts/imagem/contexto_gemini.md`:** ainda descreve o Talos com "Provocar e Proteção". O arquivo tem edições suas sem commit, e os prompts são registro, então não mexi. A arte do Talos não depende disso.

## 6. Commit

```
Etapa B da v1.1: equilíbrio das classes só com dados

- Titã com 35 de vida (era 40)
- Carregador de Céu Júnior 1/3 (era 1/4)
- Talos, o Portão de Bronze 4/6 só com Provocar (era 4/8 com Provocar e Proteção)
- IA contra IA: cada classe vence entre 46% e 54% contra as outras
  (antes a Titã vencia 93% e 98%)
- Documento de Projeto 1.2 (seções 5.3, 6 e 11), dados dos testes e README
```
