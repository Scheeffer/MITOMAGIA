# v1 · Etapa 3 — Interface Qt

> **Relatório original.** O Claude Code o entregou ao fim da etapa. Aqui ele foi reorganizado no modelo único dos relatórios, com a lista de arquivos e o commit acrescentados. Só saíram as frases de conversa.

| | |
| --- | --- |
| Data | 28/11/2026 |
| Prompt | [01_desenvolvimento_v1.md](../prompts/desenvolvimento/01_desenvolvimento_v1.md), Etapa 3 |
| Commit | `ca8a353` "Etapa 3" (o mesmo commit reúne as Etapas 2, 3 e 4) |
| Aprovação | Aprovada pelo autor em 28/11/2026, depois de jogar 2 partidas pela interface |

## 1. Objetivo

Criar as telas do jogo em Qt Widgets, de modo que uma partida completa possa ser jogada contra a IA, com o histórico gravado em arquivo.

## 2. O que foi feito

- **As 8 classes de interface da UML**, em [src/interface/](../../src/interface/): `JanelaPrincipal`, `TelaMenu`, `TelaSelecaoHeroi`, `TelaMulligan`, `TelaPartida`, `TelaResultado`, `TelaHistorico` e `WidgetCarta`. Há também um arquivo de apoio, `Estilo`, com as cores, os nomes das classes e o visual das telas.
- **Fluxo das telas:** Menu → Herói → Mulligan → Partida → Resultado → Menu, e Menu → Histórico.
- **`TelaPartida.cpp`:**
  - layout com a IA em cima, você embaixo, o log à esquerda e a aba "Opções" com Desistir e a pausa da IA;
  - jogar é clicar na carta e depois no alvo;
  - o relógio de 60 s vale para os dois lados, e a IA faz uma ação por pausa;
  - bordas: verde é jogada disponível, amarela é seleção e vermelha é alvo válido.
- **Arte:** enquanto não houver imagem, cada carta mostra a cor da classe e o nome. Nenhuma imagem foi baixada.
- **Histórico:** é gravado em `historico.txt` ao fim de cada partida.
- **Semente fixa:** com `--semente N`, todas as partidas daquela execução usam a semente N.

**Arquivos:**
- Criados: as 8 classes e o `Estilo` em `src/interface/` e o `recursos/recursos.qrc`.
- Alterados: `CMakeLists.txt`, `src/main.cpp`, `Partida`, `Carta`, `Criatura`, `Feitico`, `Jogador`, os testes e `docs/MODELAGEM_UML.md` (seção 7.1).

## 3. Como testar na interface

1. Jogue até a vitória ou a derrota, ou use Opções → Desistir.
2. Feche o jogo, abra de novo pelo Qt Creator e vá em Histórico: a partida deve aparecer.
3. Para repetir a mesma partida, ponha `--semente 42` nos argumentos da configuração de execução `mitomagia`.

## 4. Build e testes

- Build pelo Qt Creator: 0 erros e 0 avisos.
- `mitomagia_testes`: 138 verificações, 0 falhas.

## 5. Desvios da UML e pendências

Os desvios estão registrados na seção 7.1 da [MODELAGEM_UML.md](../MODELAGEM_UML.md):
- **`Partida`:** novas consultas `podeJogarCarta`, `podeAtacar` (duas versões, como `atacar`) e `podeUsarPoder`. As ações usam essas consultas antes de agir, e a tela as usa para destacar jogadas e alvos. Assim, nenhuma regra fica na interface.
- **`Carta::descricaoTipo()`:** novo método virtual. Mostra "Criatura — Monstro" ou "Feitiço" na carta sem precisar de cast.
- **`WidgetCarta`:** novos métodos `setCarta`, `setDestaque` e `setEstado`. Sem carta, desenha o verso, usado na mão da IA.
- **Telas que guardam a partida:** ganharam `desligar()`. A `JanelaPrincipal` limpa esses ponteiros antes de destruir a partida.
- **`recursos.qrc`:** lista as pastas `arte/cartas` e `arte/herois` em vez de cada imagem, porque o rcc recusa um arquivo que não existe. Uma imagem nova entra rodando o CMake de novo.

**Pendências:**
- **Partida completa e histórico após reiniciar:** não foram verificados pelo Claude Code (o pedido de acesso à tela expirou). Era o critério de aceite que dependia do autor, que depois jogou 2 partidas e aprovou.
- **Painel de testes do Qt Creator:** ficou com a lista vazia depois de rodar o CMake de novo. Os testes passaram a rodar direto pelo servidor do Qt Creator, com a pasta do Qt no PATH.
- **Diagramas do Astah:** a regeração fica para a Etapa 4, como planejado.

## 6. Commit

`ca8a353` "Etapa 3", feito pelo autor no fim da Etapa 4, com as Etapas 2, 3 e 4 juntas.
