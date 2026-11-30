# v1 · Etapa 4 — Fechamento

> **Relatório original.** O Claude Code o entregou ao fim da etapa. Aqui ele foi reorganizado no modelo único dos relatórios, com a lista de arquivos e o commit acrescentados. Só saíram as frases de conversa.

| | |
| --- | --- |
| Data | 28/11/2026 |
| Prompt | [01_desenvolvimento_v1.md](../prompts/desenvolvimento/01_desenvolvimento_v1.md), Etapa 4 |
| Commit | `ca8a353` "Etapa 3" (o mesmo commit reúne as Etapas 2, 3 e 4) |
| Aprovação | Aprovada pelo autor em 28/11/2026, fechando a v1 |

## 1. Objetivo

Revisar todo o código, deixar a documentação igual ao código final e entregar a checklist dos critérios de aceite.

## 2. O que foi feito

**O que a revisão achou e corrigiu:**
- **Ponteiro solto:** depois que a partida era apagada, os widgets de carta das telas de partida e de mulligan continuavam apontando para cartas que não existiam mais. Agora o `desligar()` das duas telas tira a carta de cada widget.
- **Campo da pausa da IA:** aceitava de 0 a 9999 ms, mas o `Opcoes` só guarda de 200 a 5000 e corrigia o valor depois. O `Opcoes` ganhou `getPausaIAMinima()` e `getPausaIAMaxima()`, e o campo usa essa faixa.
- **Números mágicos:** o `Catalogo` usava números para as colunas do `herois.txt` e para as partes de cada efeito, e o `WidgetCarta` tinha alguns espaçamentos soltos. Todos viraram constantes com nome.
- **Comentários:** 12 comentários `/* */` de várias linhas viraram uma linha só, como pede o `CLAUDE.md`.
- **Testes novos:** o efeito Cura (Néctar Vencido e Ninfa de Oceano) e o Reduzir renda (Hora do Lanche) não tinham teste. Agora os 8 efeitos da seção 5.5 têm.

**O que a revisão conferiu e estava certo:**
- Nenhum recurso proibido em `src/` nem em `testes/`.
- Todo `new` tem um dono que faz `delete`.
- `Carta` e `Jogador` têm destrutor virtual.
- Todos os getters são `const`. Os que também têm versão não `const` são os desvios já aprovados.

**Documentação:**
- [MODELAGEM_UML.md](../MODELAGEM_UML.md): as seções 3 a 6 foram reescritas para mostrar o código final. Antes, os desvios só apareciam na seção 7.1; agora estão também nas tabelas de cada classe. Entraram uma tabela das funções livres e linhas novas na seção 8 (parâmetros padrão e objetos não copiáveis).
- [gerar_uml_astah.js](../uml/gerar_uml_astah.js): os dados das classes foram atualizados e a sintaxe do JavaScript foi conferida.
- [README.md](../../README.md): controles da partida, uso de `--semente N`, onde pôr a arte e como rodar fora do Qt Creator.
- [CHECKLIST_V1.md](../CHECKLIST_V1.md): os critérios da seção 10, com a evidência e como conferir cada item.

**Arquivos alterados:** `src/interface/TelaPartida`, `TelaMulligan`, `WidgetCarta`, `src/persistencia/Opcoes`, `Catalogo.cpp`, comentários em vários arquivos, `testes/TestesPartida.cpp`, `docs/MODELAGEM_UML.md`, `docs/uml/gerar_uml_astah.js`, `README.md`. Criado: `docs/CHECKLIST_V1.md`.

## 3. Como testar na interface

| # | Critério da seção 10 | Situação |
| --- | --- | --- |
| 1 | Partida completa, com timer e desistência | ✅ |
| 2 | 3 classes e 9 personagens | ✅ |
| 3 | 20 cartas com arte | ⚠️ as 20 cartas estão certas, mas ainda não há arte, só o desenho provisório |
| 4 | Palavras-chave, gatilhos e efeitos | ✅ |
| 5 | IA jogando com pausa | ✅ |
| 6 | Telas da v1 | ✅ |
| 7 | Persistência em arquivos de texto | ✅ |

O item 1 tem uma parte que nenhum teste cobre: o fim do turno aos 60 s. Para conferir, fique 60 s sem jogar.

## 4. Build e testes

- Build pelo Qt Creator: 0 erros e 0 avisos.
- `mitomagia_testes`: 142 verificações, 0 falhas.

## 5. Desvios da UML e pendências

As duas mudanças desta etapa (`getPausaIAMinima`/`getPausaIAMaxima` e o `desligar()` que limpa as cartas) entraram na seção 7.1 da UML.

**Pendências:**
- **Diagramas do Astah:** o Astah estava fechado. Era preciso rodar o script num projeto novo do Astah (Tools → Script Editor) e exportar de novo os PNGs. Isso foi feito depois, no commit `bf10d89` (veja o [relatório extra](v1_0_extra_testes_e_equilibrio.md)).
- **Arte das cartas:** precisa ser própria ou de licença livre (RNF07). As imagens vão em `recursos/arte/cartas/<id>.png` e `recursos/arte/herois/<personagem>.png`.
- **`static_cast<int>(v.size())`:** aparece 54 vezes, para comparar o tamanho de um vetor com um índice `int` sem gerar aviso. Não está na lista de permitidos nem na de proibidos; o autor vai confirmar com o professor.
- **Histórico depois de reiniciar o jogo:** ainda não tinha sido conferido na interface. O teste de gravar e reler passa, e o `historico.txt` real já tinha as 2 partidas do autor.

## 6. Commit

`ca8a353` "Etapa 3", feito pelo autor logo depois da aprovação, com as Etapas 2, 3 e 4 juntas.
