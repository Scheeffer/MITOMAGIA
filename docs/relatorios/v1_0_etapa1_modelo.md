# v1 · Etapa 1 — Build e modelo

> **Relatório original.** O Claude Code o entregou ao fim da etapa. Aqui ele foi reorganizado no modelo único dos relatórios, com a lista de arquivos e o commit acrescentados. Só saíram as frases de conversa, como a pergunta de aprovação.

| | |
| --- | --- |
| Data | 28/11/2026 |
| Prompt | [01_desenvolvimento_v1.md](../prompts/desenvolvimento/01_desenvolvimento_v1.md), Etapa 1 |
| Commit | `dded462` "Criação da base QT do jogo" |
| Aprovação | Aprovada pelo autor em 28/11/2026 |

## 1. Objetivo

Criar o build com CMake e todo o modelo do jogo (as regras), em C++ puro, ainda sem interface gráfica. As regras são conferidas por testes que rodam no terminal.

## 2. O que foi feito

- **Build:** o [CMakeLists.txt](../../CMakeLists.txt) tem os 3 alvos (`mitomagia_modelo`, `mitomagia` e `mitomagia_testes`), com `-Wall -Wextra` e os testes registrados no CTest.
- **Modelo** ([src/modelo/](../../src/modelo/)): as 17 classes da UML e o `Enumeracoes.h`.
  - Turno, Dracmas e modificadores de renda.
  - Escudo e poder do herói.
  - Combate com Provocar, Investida, Proteção e dano mútuo.
  - Limites das zonas, carta comprada com a mão cheia indo para o descarte e descarte embaralhado de volta quando o deck acaba.
  - Os 3 gatilhos e a IA, que faz uma ação por chamada.
- **Persistência:** o `Catalogo` já existe, mas é preenchido por código. A leitura dos arquivos (`carregar()`) fica para a Etapa 2.
- **Testes** ([testes/](../../testes/)):
  - Cobrem todos os itens da lista do prompt.
  - Usam as 20 cartas e os 9 heróis montados em [DadosDeTeste.cpp](../../testes/DadosDeTeste.cpp).
  - Simulam 30 partidas: o humano só encerra o turno, a IA vence todas e nenhuma carta some ou é duplicada.
- **Verificação:** não há nenhum recurso da lista proibida no código, e todo `new` tem um dono que faz `delete`.

**Arquivos:**
- Criados: `CMakeLists.txt`, `src/main.cpp`, as 17 classes de `src/modelo/` mais o `Enumeracoes.h`, `src/persistencia/Catalogo.h`/`.cpp` e os arquivos de `testes/`.
- Alterado: `docs/MODELAGEM_UML.md` (seção 7.1).

## 3. Como testar

No Qt Creator, escolha a configuração de execução **mitomagia_testes** e rode com Ctrl+R. A saída deve terminar com `Total: 99 verificacoes, 0 falha(s)`. Para ver a janela vazia do jogo, troque para **mitomagia**.

## 4. Build e testes

- Build pelo Qt Creator (kit MinGW 64-bit): 0 erros e 0 avisos.
- `mitomagia_testes`: 99 verificações, 0 falhas.

## 5. Desvios da UML e pendências

Os desvios estão todos registrados na seção 7.1 da [MODELAGEM_UML.md](../MODELAGEM_UML.md), cada um com justificativa. São as 4 decisões que o autor aprovou no plano e mais estes pontos:
- **Novo `Carta::podeSerJogada()` (virtual puro).** A Partida confere a jogada antes de cobrar, então uma jogada recusada não muda nada.
- **Novo `Carta::texto()` (virtual).** Gera o texto da carta para a interface.
- **Parâmetro padrão `origem` em `Efeito::aplicar()`.** Serve para os modificadores "enquanto estiver na mesa".
- **Atributo `protecaoAtiva` na Criatura.** Separa a palavra-chave Proteção do estado de já ter absorvido um dano.
- **Novo `PilhaDeCartas::substituir()`.** No mulligan, a carta nova fica na mesma posição.
- **Partida e Mesa ganharam alguns getters e auxiliares.**

As interpretações de regra adotadas no plano também ficaram listadas na seção 7.1.

**Pendências:**
- **Diagramas do Astah:** ainda não refletem os desvios. É preciso atualizar o `gerar_uml_astah.js`; a sugestão foi fazer isso na Etapa 4.
- **`docs/uml/MITOMAGIA.asta` aparecia como modificado no git** sem que o Claude Code tivesse mexido nele. Ficou para o autor conferir se era uma alteração dele no Astah.
- **Revisão de código:** foi manual (recursos proibidos, ownership e avisos); a skill `engineering:code-review` ainda não tinha sido usada.
- **Ferramenta de testes do Qt Creator:** a `test_run` falhou, por isso os testes rodam pela configuração de execução. Funciona, mas a aba de testes do Qt Creator não mostra os resultados.

## 6. Commit

`dded462` "Criação da base QT do jogo", feito pelo autor depois da aprovação.
