# Imagens da documentação

Esta pasta guarda as imagens usadas no `README.md` e nos documentos de `docs/`: a capa, o logo e as capturas de tela. A arte que aparece **dentro do jogo** (cartas e heróis) fica em outro lugar, [recursos/arte/](../../recursos/arte/LEIAME.md), porque é embutida no executável.

Um documento só aponta para uma imagem depois que ela existe nesta pasta. Enquanto isso, a imagem fica na lista abaixo, com a situação "falta".

Prefira PNGs leves, com menos de 300 KB cada. A capa é a exceção (1,4 MB): fica em PNG para manter a qualidade. Os originais grandes ficam fora do git, em `arte_originais/documentacao/`, e o [preparar_arte.ps1](../../recursos/arte/preparar_arte.ps1) gera as versões reduzidas.

## Geradas no Google Gemini

Os prompts estão em [docs/prompts/imagem/arte_do_jogo_gemini.md](../prompts/imagem/arte_do_jogo_gemini.md), na seção "Capa e logo do repositório".

| Arquivo | Onde aparece | Situação |
| --- | --- | --- |
| `capa.png` | Topo do `README.md` | pronta (1200×509) |
| `logo.png` | Topo do `docs/DOCUMENTO_DE_PROJETO.md` | pronta (512×512) |

## Capturas de tela

Como tirar:
- rode o jogo com `--semente 251` e escolha o **Zeus**, para que as capturas possam ser refeitas iguais;
- a janela abre em 1366×768. Capture só a janela (Win+Shift+S, modo janela) e salve como PNG;
- os passos citados são os da seção 2 do [roteiro da apresentação](../ROTEIRO_APRESENTACAO.md). Não troque cartas no mulligan.

| Arquivo | Tela | Momento | Onde aparece | Situação |
| --- | --- | --- | --- | --- |
| `tela_1_menu.png` | Menu | Ao abrir o jogo | Galeria da seção 7 do Documento de Projeto | falta |
| `tela_2_selecao_heroi.png` | Seleção de herói | Depois de clicar em Jogar | Galeria | falta |
| `tela_3_mulligan.png` | Mulligan | Depois de escolher o Zeus: Hoplita, Mercador e Raio, sem marcar nenhuma | Galeria | falta |
| `tela_4_partida.png` | Partida | Seu turno 3 (passo 6 do roteiro), com o Raio selecionado e os alvos com borda vermelha | `README.md` ("Como jogar") e galeria | falta |
| `tela_5_resultado.png` | Resultado | Fim da demonstração (passo 11 do roteiro) | Galeria | falta |
| `tela_6_historico.png` | Histórico | Logo depois, pelo menu | Galeria | falta |
| `tela_7_regras.png` | Regras | Tela "Como jogar", aberta pelo menu (existe a partir da Etapa C da v1.1) | Galeria | falta |

Tire as capturas depois das Etapas A, B e C da v1.1, porque elas mudam a tela (cores, textos, a Tela de Regras e, talvez, a demonstração da semente 251). Se a arte das cartas já estiver pronta (Etapa E), melhor ainda.

## Já existentes em outras pastas

- **Diagramas UML:** [docs/uml/diagramas/](../uml/diagramas/), exportados do Astah. Aparecem no `README.md` (diagramas 1 e 2) e no `docs/MODELAGEM_UML.md` (todos, cada um na sua seção).
- **Arte do jogo:** `recursos/arte/`. O Zeus, o Perseu e o Cronos (um herói por classe) aparecem na tabela das classes do `README.md`, junto com três cartas de exemplo.
