# Rascunho da UML da v1.2 (entrada da Etapa 6)

Escrito pelo Claude do chat em 10/12/2026, a partir do commit `57ea3c6` (Etapa 3). **Esta pasta é apagada no fim da Etapa 6.**

| Arquivo | Substitui | O que mudou |
| --- | --- | --- |
| `MODELAGEM_UML.md` | `docs/MODELAGEM_UML.md` | Reestruturado para quem está começando em POO: guia de leitura e legenda da notação, 10 diagramas menores, "como as classes conversam" (uma jogada e o turno da IA, posse de memória), uma ficha por classe com **todos** os membros públicos, relacionamentos corrigidos, DP12 e DP13 novos, DP05 e DP07 ajustados |
| `HISTORICO_DA_MODELAGEM.md` | Seção 7.1 da modelagem antiga | Vai para `docs/uml/HISTORICO_DA_MODELAGEM.md`. Tem os desvios da v1, v1.1 e v1.2, as correções feitas nesta reestruturação e as regras interpretadas |
| `gerar_uml_astah.js` | `docs/uml/gerar_uml_astah.js` | Dados das 36 classes e 12 enumerações, relações corrigidas e os 10 diagramas. O motor (funções de criação e layout) é o mesmo |

## Como foi feito

- As assinaturas das fichas e do script foram **extraídas dos `.h`** por um programa, não digitadas. Os textos (para que serve, POO, relações) foram escritos à mão.
- O script foi executado contra uma imitação da API do Astah: 36 classes, 12 enumerações, 81 relações, 0 avisos, nenhuma caixa sem posição e nenhuma caixa sobreposta nos 10 diagramas. Ele **não** foi rodado no Astah de verdade.

## O que a Etapa 6 ainda precisa fazer

1. **Conferir contra o código final** (com as ferramentas de símbolos do `qtcreator`), porque as Etapas 4 e 5 vieram depois deste rascunho. O código vence.
2. **Etapa 4:** atualizar a ficha do `Catalogo` (constantes do deck) e as duas linhas "a preencher" do histórico. Os textos do rascunho evitam o tamanho do deck de propósito.
3. **Etapa 5:** registrar no histórico, se alguma classe mudou.
4. **Regras interpretadas:** estão no fim do histórico. Avalie levá-las para o `DOCUMENTO_DE_PROJETO.md` (são regras do jogo, não de classes) e deixe um link.
5. **Diagramas:** os PNG têm nomes novos (`01_camadas.png` a `10_componentes_da_interface.png`), listados na seção 2. Os 7 PNG antigos saem. O autor gera tudo de novo no Astah.
6. **Links:** a modelagem aponta para `uml/HISTORICO_DA_MODELAGEM.md`; o histórico aponta para `../MODELAGEM_UML.md`. Confira depois de mover os arquivos.
