# Imagens da documentação

Esta pasta guarda as imagens usadas no `README.md` e nos documentos de `docs/`: a capa, o logo e as capturas de tela. A arte que aparece **dentro do jogo** (cartas, heróis e fundos) fica em outro lugar, [recursos/arte/](../../recursos/arte/LEIAME.md), porque é embutida no executável.

Um documento só aponta para uma imagem depois que ela existe nesta pasta. Enquanto isso, a imagem fica na lista abaixo, com a situação "falta".

Prefira PNGs leves, com menos de 300 KB cada. A capa é a exceção (1,4 MB): fica em PNG para manter a qualidade. Os originais grandes ficam fora do git, em `arte_originais/documentacao/`, e o [preparar_arte.ps1](../../recursos/arte/preparar_arte.ps1) gera as versões reduzidas.

## Geradas no Google Gemini

Os prompts estão em [docs/prompts/imagem/arte_do_jogo_gemini.md](../prompts/imagem/arte_do_jogo_gemini.md), na seção "Capa e logo do repositório".

| Arquivo | Onde aparece | Situação |
| --- | --- | --- |
| `capa.png` | Topo do `README.md` | pronta (1200×509) |
| `logo.png` | Topo do `docs/DOCUMENTO_DE_PROJETO.md` | pronta (512×512) |

## Capturas de tela

Lista da Etapa 7 da v1.2. O autor tira as capturas, e elas entram no `README.md` e no Documento de Projeto.

Como tirar:
- abra o `demo_semente_14174.bat` do pacote (ou rode o jogo com `--semente 14174`) e escolha o **Zeus**, para que as capturas possam ser refeitas iguais;
- a janela abre em 1366×768. Capture só a janela (Win+Shift+S, modo janela) e salve como PNG;
- os passos citados são os da seção 2 do [roteiro da apresentação](../ROTEIRO_APRESENTACAO.md). Não troque cartas no mulligan;
- os **balões** somem em menos de 1 segundo. Grave a janela com a Ferramenta de Captura (Win+Shift+R) e tire o quadro do vídeo.

| Arquivo | Tela | Momento | Onde aparece | Situação |
| --- | --- | --- | --- | --- |
| `tela_1_menu.png` | Menu, com o fundo do Olimpo | Ao abrir o jogo | `README.md` (topo da seção 1) e galeria da seção 7 do Documento de Projeto | falta |
| `tela_2_selecao_heroi.png` | Seleção de herói, com os retratos emoldurados | Depois de clicar em Jogar | Galeria | falta |
| `tela_3_mulligan.png` | Mulligan, com a mesa de mármore | Depois de escolher o Zeus: Néctar, Sacerdote e Hoplita, sem marcar nenhuma | Galeria | falta |
| `tela_4_partida.png` | Partida, escolhendo o alvo | Turno 3 (passo 5): a Flecha selecionada e o Pégaso com a borda vermelha | `README.md` ("Controles") e galeria | falta |
| `tela_5_baloes.png` | Partida, com dois balões | Turno 2 (passo 4): "−Proteção" no Pégaso e "−2" onde estava o Hoplita | `README.md` ("O que há de novo") e galeria | falta |
| `tela_6_mesa_cheia.png` | Partida, com criaturas dos dois lados | Começo do turno 11 (passo 12): Sacerdote e Cérbero contra Teseu e Minotauro | Galeria | falta |
| `tela_7_resultado.png` | Resultado | Fim da demonstração (passo 13) | Galeria | falta |
| `tela_8_historico.png` | Histórico | Logo depois, pelo menu | Galeria | falta |
| `tela_9_regras.png` | Regras, com a legenda dos balões | Pelo menu | Galeria | falta |

## Já existentes em outras pastas

- **Diagramas UML:** [docs/uml/diagramas/](../uml/diagramas/), exportados do Astah. Aparecem no `README.md` e no `docs/MODELAGEM_UML.md` (diagramas 1 e 2); os outros são links na seção 2 da modelagem.
- **Arte do jogo:** `recursos/arte/`. O Zeus, o Perseu e o Cronos (um herói por classe) aparecem na tabela das classes do `README.md`, junto com três cartas de exemplo.
