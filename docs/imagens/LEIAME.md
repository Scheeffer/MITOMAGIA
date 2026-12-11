# Imagens da documentação

Esta pasta guarda as imagens usadas no `README.md` e nos documentos de `docs/`: a capa, o logo e as capturas de tela. A arte que aparece **dentro do jogo** (cartas, heróis e fundos) fica em outro lugar, [recursos/arte/](../../recursos/arte/LEIAME.md), porque é embutida no executável.

Um documento só aponta para uma imagem depois que ela existe nesta pasta. Enquanto isso, a imagem fica na lista abaixo, com a situação "falta".

Prefira imagens leves, com menos de 300 KB cada: JPG nas capturas, por causa dos fundos, e PNG no resto. A capa é a exceção (1,4 MB): fica em PNG para manter a qualidade. Os originais grandes ficam fora do git, em `arte_originais/documentacao/`, e o [preparar_arte.ps1](../../recursos/arte/preparar_arte.ps1) gera as versões reduzidas.

## Geradas no Google Gemini

Os prompts estão em [docs/prompts/imagem/arte_do_jogo_gemini.md](../prompts/imagem/arte_do_jogo_gemini.md), na seção "Capa e logo do repositório".

| Arquivo | Onde aparece | Situação |
| --- | --- | --- |
| `capa.png` | Topo do `README.md` | pronta (1200×509) |
| `logo.png` | Topo do `docs/DOCUMENTO_DE_PROJETO.md` | pronta (512×512) |

## Capturas de tela

Tiradas em 11/12/2026, na Etapa 7 da v1.2, do jogo do pacote publicado, com as partidas do autor no Histórico. São 9 imagens de 1366×799, em JPG.

Para refazer uma delas:
- abra o `demo_semente_14174.bat` do pacote (ou rode o jogo com `--semente 14174`) e escolha o **Zeus**, para que as capturas possam ser refeitas iguais;
- a janela abre em 1366×768. Capture só a janela (Win+Shift+S, modo janela) e salve em JPG;
- os passos citados são os da seção 2 do [roteiro da apresentação](../ROTEIRO_APRESENTACAO.md). Não troque cartas no mulligan;
- os **balões** somem em menos de 1 segundo. Grave a janela com a Ferramenta de Captura (Win+Shift+R) e tire o quadro do vídeo.

| Arquivo | Tela | Momento | Onde aparece | Situação |
| --- | --- | --- | --- | --- |
| `tela_1_menu.jpg` | Menu, com o fundo do Olimpo | Ao abrir o jogo | `README.md` (topo da seção 1) e galeria da seção 7 do Documento de Projeto | pronta |
| `tela_2_selecao_heroi.jpg` | Seleção de herói, com os retratos emoldurados | Depois de clicar em Jogar | Galeria | pronta |
| `tela_3_mulligan.jpg` | Mulligan, com a mesa de mármore | Depois de escolher o Zeus: Néctar, Sacerdote e Hoplita, sem marcar nenhuma | Galeria | pronta |
| `tela_4_partida.jpg` | Partida, escolhendo o alvo | Turno 3 (passo 5): a Flecha selecionada e o Pégaso com a borda vermelha | `README.md` ("Controles") e galeria | pronta |
| `tela_5_baloes.jpg` | Partida, com dois balões | Turno 2 (passo 4): "−Proteção" no Pégaso e "−2" onde estava o Hoplita | `README.md` ("O que há de novo") e galeria | pronta |
| `tela_6_mesa_cheia.jpg` | Partida, com criaturas dos dois lados | Começo do turno 11 (passo 12): Sacerdote e Cérbero contra Teseu e Minotauro | Galeria | pronta |
| `tela_7_resultado.jpg` | Resultado | Fim da demonstração (passo 13) | Galeria | pronta |
| `tela_8_historico.jpg` | Histórico | Logo depois, pelo menu | Galeria | pronta |
| `tela_9_regras.jpg` | Regras, com a legenda dos balões | Pelo menu | Galeria | pronta |

## Já existentes em outras pastas

- **Diagramas UML:** [docs/uml/diagramas/](../uml/diagramas/), exportados do Astah. Aparecem no `README.md` e no `docs/MODELAGEM_UML.md` (diagramas 1 e 2); os outros são links na seção 2 da modelagem.
- **Arte do jogo:** `recursos/arte/`. O Zeus, o Perseu e o Cronos (um herói por classe) aparecem na tabela das classes do `README.md`, junto com três cartas de exemplo.
