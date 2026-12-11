# Fontes do MITOMAGIA

O jogo usa duas famílias de fonte livres, na combinação "Olimpo clássico" escolhida pelo autor: a **Cinzel** para títulos, nomes de carta e números, e a **Nunito** para o resto do texto. Os arquivos TTF desta pasta são embutidos no executável pelo `recursos/recursos.qrc` e registrados no `src/main.cpp` com `QFontDatabase::addApplicationFont`. Não é preciso instalar nada no Windows.

## Arquivos e créditos

| Arquivo | Fonte | Autores | Licença | Origem |
| --- | --- | --- | --- | --- |
| `Cinzel-Regular.ttf` | Cinzel Regular | The Cinzel Project Authors (Natanael Gama) | SIL Open Font License 1.1 ([OFL_Cinzel.txt](OFL_Cinzel.txt)) | Google Fonts; repositório oficial [github.com/NDISCOVER/Cinzel](https://github.com/NDISCOVER/Cinzel) |
| `Cinzel-Bold.ttf` | Cinzel Bold | The Cinzel Project Authors (Natanael Gama) | SIL Open Font License 1.1 ([OFL_Cinzel.txt](OFL_Cinzel.txt)) | Google Fonts; repositório oficial [github.com/NDISCOVER/Cinzel](https://github.com/NDISCOVER/Cinzel) |
| `Cinzel-Black.ttf` | Cinzel Black | The Cinzel Project Authors (Natanael Gama) | SIL Open Font License 1.1 ([OFL_Cinzel.txt](OFL_Cinzel.txt)) | Google Fonts; repositório oficial [github.com/NDISCOVER/Cinzel](https://github.com/NDISCOVER/Cinzel) |
| `Nunito-Regular.ttf` | Nunito Regular | The Nunito Project Authors (Vernon Adams, Cyreal, Jacques Le Bailly) | SIL Open Font License 1.1 ([OFL_Nunito.txt](OFL_Nunito.txt)) | Google Fonts; repositório oficial [github.com/googlefonts/nunito](https://github.com/googlefonts/nunito) |
| `Nunito-Bold.ttf` | Nunito Bold | The Nunito Project Authors (Vernon Adams, Cyreal, Jacques Le Bailly) | SIL Open Font License 1.1 ([OFL_Nunito.txt](OFL_Nunito.txt)) | Google Fonts; repositório oficial [github.com/googlefonts/nunito](https://github.com/googlefonts/nunito) |

Os direitos autorais, como aparecem nas licenças: "Copyright 2020 The Cinzel Project Authors" e "Copyright 2014 The Nunito Project Authors".

A licença OFL permite usar, embutir e redistribuir as fontes num programa, inclusive vendido, desde que a licença acompanhe cada cópia. Por isso os arquivos `OFL_*.txt` ficam nesta pasta, e o alvo `pacote` do CMake os copia para a pasta `licencas/` do `.zip`.

## Onde cada fonte aparece

| Papel no código (`PapelDaFonte`, em `src/interface/Estilo.h`) | Fonte | Onde |
| --- | --- | --- |
| `Titulo` | Cinzel Bold | Título do menu, cabeçalhos das telas, títulos das tabelas e dos blocos de regras, nomes das abas (Log e Opções), turno |
| `Subtitulo` | Cinzel Regular | Subtítulos do menu e das regras |
| `Destaque` | Cinzel Black | Nome e custo na carta, ataque e vida, valores dos heróis na partida, relógio |
| `Texto` e `TextoNegrito` | Nunito Regular e Bold | Fonte padrão do programa: efeitos das cartas, regras, log, botões, tabelas e mensagens |

Os nomes de família ficam nas constantes `FAMILIA_TITULOS`, `FAMILIA_DESTAQUE` e `FAMILIA_TEXTO` do `Estilo.h`. Se um arquivo faltar, o jogo usa a fonte do sistema e avisa uma vez no console.
