# v1 · Extra — Diagramas, guia da arte, roteiro e testes de equilíbrio

> **Montado a partir dos originais.** Este relatório junta o trabalho feito depois do fechamento da v1, a pedido do autor. As fontes são as mensagens originais do Claude Code em 28 e 29/11 e a parte datada do antigo `docs/STATUS_E_ROADMAP.md` (seções "Onde paramos" e "Testes de hoje"), que saiu de lá na reestruturação da Etapa 0 da v1.1.

| | |
| --- | --- |
| Datas | 28/11/2026 (noite) e 29/11/2026 |
| Pedido | Mensagens do autor depois da aprovação da Etapa 4 (não houve prompt próprio) |
| Commits | `bf10d89`, `2302779`, `5a0cae8`, `abc030b` (e `7d024a9`, `03f1bd4`, feitos pelo autor no GitHub) |
| Aprovação | Aprovados pelo autor, que fez os commits e o push |

## 1. Objetivo

Fechar o que ficou pendente da v1 (diagramas e guia da arte), preparar a apresentação e procurar bugs jogando muitas partidas.

## 2. O que foi feito

### 2.1 Diagramas UML (28/11, commit `bf10d89`)

1. O script `docs/uml/gerar_uml_astah.js` rodou no Script Editor do Astah sem erros: 29 classes, 8 enumerações e 57 relações.
2. Os 7 PNGs foram exportados com o `astah-command` e copiados para `docs/uml/diagramas/` com os mesmos nomes, junto com o novo `docs/uml/MITOMAGIA.asta`.
3. Mudaram o `.asta` e os PNGs 3 a 7. Os diagramas 1 e 2 saíram iguais aos antigos, porque o conteúdo deles não mudou.

O projeto antigo, que estava aberto no Astah com mudanças não salvas, foi guardado fora do repositório, em `C:\build\astah\MITOMAGIA_backup_antes_etapa4.asta`.

### 2.2 Guia da arte (28/11, commit `2302779`)

- [recursos/arte/LEIAME.md](../../recursos/arte/LEIAME.md): regras de origem (RNF07), formato (cartas em 2:1, sugestão de 400 × 200 px; heróis quadrados, 256 × 256 px), a lista das 29 imagens com uma ideia para cada e um comando de PowerShell que lista as imagens que faltam.
- [recursos/arte/CREDITOS.md](../../recursos/arte/CREDITOS.md): uma linha por imagem, para registrar autor, origem e licença.
- Teste: um PNG chamado `Hércules.png` entrou no executável como `:/arte/herois/Hércules.png`, então nomes com acento funcionam. O arquivo de teste foi apagado.

### 2.3 Roteiro da apresentação (28/11, commit `5a0cae8`)

- [docs/ROTEIRO_APRESENTACAO.md](../ROTEIRO_APRESENTACAO.md): preparação, abertura, demonstração em 12 passos, código a mostrar (com link para a linha de cada conceito), testes, perguntas prováveis e pontos fracos.
- **Semente da demo:** um programa descartável, fora do repositório, percorreu as sementes de 0 a 500 com o Zeus. A escolhida foi a `--semente 251`: você começa, contra o Jasão; a mão inicial tem Hoplita, Mercador e Raio; as próximas compras são Sacerdote, Ciclope e Néctar. A semente 45 (Zeus contra Cronos) ficou de reserva.

### 2.4 Testes de 29/11 e correção do log (commit `abc030b`)

| Teste | Resultado |
| --- | --- |
| `mitomagia_testes` | 143 OK (1 novo, para a correção abaixo) |
| **45 mil partidas simuladas** com jogadas aleatórias (3,3 milhões de ações), conferindo cartas, limites, Dracmas e vida a cada ação | **0 violações**; nenhuma partida travou (a mais longa teve 77 turnos) |
| **27 mil partidas** com o lado humano jogando com estratégia (carta mais cara, alvo certo, ataque) | 0 violações; usadas para medir o equilíbrio |
| Partidas pela interface | Duas: uma completa (Cronos contra Hércules, até a desistência) e o início da demo com `--semente 251`, que bateu com o roteiro. Testados: mulligan, jogar com e sem alvo, Provocar, poder, fim do turno pelo relógio de 60 s, deck refeito com o descarte, aba Opções, desistência, resultado e histórico após reiniciar |

O simulador foi um programa descartável, fora do repositório (`C:\build\fuzz`), ligado à biblioteca do modelo.

**Bug corrigido:** o log da Cura mostrava o valor da carta, não o que foi curado. Por exemplo, dizia "Cronos recupera 3 de vida" com o Cronos já de vida cheia. O mesmo valia para "ganha X Dracmas" com o estoque no limite. Agora o log mostra o valor real (`Efeito.cpp`, com o auxiliar privado `vidaDoAlvo`).

### 2.5 Status e roadmap (29/11, commit `abc030b`)

Foi criado o `docs/STATUS_E_ROADMAP.md`, com o estado da v1 e o roteiro de versões a partir do backlog (v1.1, v1.2, v2.0 e v2.x). O autor depois editou no GitHub o README (`7d024a9`) e o status (`03f1bd4`).

## 3. Como testar

- **Demo:** rode o jogo com `--semente 251`, escolha o Zeus e não troque cartas no mulligan. A mão e as compras devem ser as da seção 2.3.
- **Correção do log:** jogue a Ninfa de Oceano com o herói de vida cheia. O log deve dizer "recupera 0 de vida".

## 4. Build e testes

- Build pelo Qt Creator: 0 erros e 0 avisos.
- `mitomagia_testes`: 143 verificações, 0 falhas.

## 5. Desvios da UML e pendências

Nenhum desvio público: `vidaDoAlvo` é um método auxiliar privado do `Efeito`.

**Achados pequenos, não corrigidos** (viraram a Etapa A da v1.1):
1. **Dano causado:** a estatística da tela de resultado soma o dano nominal, inclusive o que a Proteção anulou e o que passou da vida do alvo.
2. **Diálogo "Desistir?":** os botões aparecem em inglês ("Yes"/"No").
3. **Textos do log:** "1 Dracmas", no plural; "Mercador de Azeite é destruída", no feminino; "Hoplita ataca Hoplita", sem dizer de quem é cada uma.
4. **Deck refeito:** o log não avisa quando o descarte vira deck.
5. **Cor da classe Titã:** é um verde parecido com a borda de "pode jogar", o que pode confundir.
6. **"Renda 1 (base 0)":** aparece para quem ainda não jogou o primeiro turno.
7. **Layout:** o centro da tela muda um pouco de altura quando a mensagem do turno ocupa duas linhas.

**Equilíbrio entre as classes** (viraram a Etapa B da v1.1). A tabela mostra a % de vitórias do lado humano jogando com estratégia; a linha é a classe do humano e a coluna, a classe da IA.

| Humano \ IA | Deus | Semideus | Titã |
| --- | --- | --- | --- |
| Deus | 17% | 32% | 3% |
| Semideus | 15% | 30% | 1% |
| **Titã** | **58%** | **79%** | 14% |

Leia as diferenças entre linhas e colunas, não o valor absoluto: a IA joga melhor que este jogador simulado. Mesmo assim, o sinal é claro:
- **Titã é forte demais:** 40 de vida, Talos e Carregador com Provocar e redução de renda.
- **Semideus é a classe mais fraca:** só 20 de vida.

Isso bate com o histórico do autor, em que a única vitória foi com o Cronos. A sugestão foi começar o ajuste pelos dados: Titã com 35 de vida e Semideus com 22.

**Outras pendências:** a arte das 29 imagens e a resposta do professor sobre o `static_cast`.

## 6. Commits

- `bf10d89` "update UML": diagramas.
- `2302779` "Guia da arte: formato, lista das 29 imagens e registro de créditos".
- `5a0cae8` "Roteiro da apresentação".
- `abc030b` "Att V1": correção do log e o status.
