# Arte do MITOMAGIA

Guia para produzir e colocar as 31 imagens do jogo: 20 cartas, 9 heróis e 2 fundos de tela. Enquanto uma imagem não existe, o jogo desenha um placeholder: a cor da classe e o nome, nas cartas e nos heróis, e a cor sólida da v1.1, nos fundos. Por isso, cada imagem pode entrar sozinha, sem mudar código.

## Regras (RNF07)

- **Origem:** imagem **própria** (desenhada ou fotografada por você), de **licença livre** (domínio público) ou **gerada por IA**. Nada de arte de outros jogos, filmes ou livros, nem imagem "achada no Google".
- **Arte da v1.1:** gerada no Google Gemini (modelo Nano Banana 2) a partir dos prompts de [docs/prompts/imagem/arte_do_jogo_gemini.md](../../docs/prompts/imagem/arte_do_jogo_gemini.md). O professor autorizou o uso de imagens geradas por IA (registrado em 04/12/2026).
- **Arte da v1.2 (fundos):** mesma ferramenta, com os prompts de [docs/prompts/imagem/arte_v1_2_gemini.md](../../docs/prompts/imagem/arte_v1_2_gemini.md).
- **Registro:** cada arquivo tem uma linha em [CREDITOS.md](CREDITOS.md), com autor, origem (ferramenta e data) e licença.

## Formato

| | Cartas | Heróis | Fundos |
| --- | --- | --- | --- |
| Pasta | `recursos/arte/cartas/` | `recursos/arte/herois/` | `recursos/arte/fundos/` |
| Nome do arquivo | `<id>.png` (ex.: `N1.png`) | `<personagem>.png`, igual ao `dados/herois.txt`, **com acento** (ex.: `Hércules.png`) | `olimpo.jpg` e `mesa.jpg` |
| Formato | PNG | PNG, fundo transparente opcional | JPG |
| Proporção | **2:1** (largura = 2 × altura) | **Quadrada** | **16:9**, como a janela |
| Tamanho sugerido | 400 × 200 px | 256 × 256 px | Até 1920 px de largura, menos de 500 KB |
| Como aparece | Faixa da arte da carta (mão, mesa e mulligan) | Ícone no botão do herói, com moldura dourada desenhada pelo jogo: 72 px na seleção e 48 px na partida | Fundo inteiro da tela, atrás dos painéis escuros |

- **Enquadramento:** a imagem é ampliada até cobrir a faixa e as sobras são cortadas a partir do centro. Na mão o corte tira um pouco das laterais; na mesa, um pouco de cima e de baixo (menos de 5% de cada lado). Deixe o assunto no meio.
- **Fundos:** valem a mesma escala "cobrir" e o corte a partir do centro, feitos pelo jogo a cada mudança de tamanho da janela. Por isso o fundo entra sem corte e o centro dele (céu no Olimpo, tampo liso na mesa) fica sempre no centro da tela.
- **Retratos:** o jogo desenha a moldura dourada por cima do retrato. Não desenhe moldura na imagem.
- **Peso:** as imagens são embutidas no executável. Prefira arquivos com menos de 200 KB cada (fundos: menos de 500 KB).

## Como colocar no jogo

O Gemini entrega imagens grandes e, nas cartas, em 16:9. O script [preparar_arte.ps1](preparar_arte.ps1) corta a partir do centro e reduz para o formato da tabela acima:

1. Guarde o original em `arte_originais/cartas/<id>.jpg`, `arte_originais/herois/<personagem>.jpg` ou `arte_originais/fundos/<nome>.jpg`, na raiz do repositório. Essa pasta não entra no git.
2. Na raiz do repositório, rode `powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1` (ou, para algumas imagens só, acrescente `-Somente N1` ou `-Somente olimpo,mesa`). O arquivo pronto vai para a pasta certa, e o script avisa se passar do limite: 200 KB nas cartas e nos heróis. Nos fundos, o script mantém a proporção, reduz para no máximo 1920 px de largura e grava em JPG, baixando a qualidade (de 90 até 60) até ficar abaixo de 500 KB.
3. Atualize a linha da imagem em [CREDITOS.md](CREDITOS.md).

Se você já tiver o PNG no formato certo, pule o script:

1. Salve o PNG na pasta certa, com o nome exato da tabela abaixo. Maiúsculas e acentos contam.
2. No Qt Creator: **Build → Run CMake** (em português, **Compilar → Executar CMake**). Sem isso, o `.qrc` não vê o arquivo novo.
3. Compile e rode. Nome errado não dá erro: a carta continua com o placeholder.

Para ver quais imagens ainda faltam, rode no PowerShell, na raiz do repositório:

```powershell
$cartas = "N1","N2","N3","N4","N5","D1","D2","D3","D4","D5","S1","S2","S3","S4","S5","T1","T2","T3","T4","T5" | ForEach-Object { "recursos/arte/cartas/$_.png" }; $herois = (Get-Content dados/herois.txt -Encoding UTF8 | Where-Object { $_ -like "PERSONAGEM;*" } | ForEach-Object { "recursos/arte/herois/" + $_.Split(";")[1] + ".png" }); $cartas + $herois | Where-Object { -not (Test-Path -LiteralPath $_) }
```

## Cartas (20)

A coluna "Ideia" é só uma sugestão, a partir do nome e da frase da carta.

| Arquivo | Carta | Tipo | Classe | Ideia |
| --- | --- | --- | --- | --- |
| `N1.png` | Hoplita Estagiário | Criatura — Lacaio | Neutra | Hoplita novato lendo o manual, com o escudo de cabeça para baixo |
| `N2.png` | Mercador de Azeite | Criatura — Lacaio | Neutra | Mercador sorridente entre ânforas de azeite |
| `N3.png` | Centauro Atrasado | Criatura — Monstro | Neutra | Centauro galopando, suado, olhando um relógio de sol |
| `N4.png` | Oráculo com Spoiler | Feitiço | Neutra | Oráculo de Delfos na fumaça, com cara de quem vai contar o final |
| `N5.png` | Imposto do Olimpo | Feitiço | Neutra | Coletor com ábaco e um saco de Dracmas |
| `D1.png` | Raio Mal Calibrado | Feitiço | Deus | Raio caindo ao lado do alvo e queimando uma oliveira |
| `D2.png` | Néctar Vencido | Feitiço | Deus | Taça de néctar com mosca e etiqueta de validade |
| `D3.png` | Sacerdote Dizimista | Criatura — Lacaio | Deus | Sacerdote com cesto de oferendas e uma plaquinha "dízimo" |
| `D4.png` | Ciclope Ferreiro | Criatura — Monstro | Deus | Ciclope na bigorna, faíscas, óculos de proteção num olho só |
| `D5.png` | Cérbero Carente | Criatura — Monstro | Deus | Cão de três cabeças pedindo carinho |
| `S1.png` | Argonauta Remador | Criatura — Lacaio | Semideus | Argonauta remando sozinho, com o remo ao contrário |
| `S2.png` | Treino com Quíron | Feitiço | Semideus | Quíron (centauro) de apito, como personal trainer |
| `S3.png` | Pégaso sem Freio | Criatura — Monstro | Semideus | Pégaso derrapando entre nuvens |
| `S4.png` | Velo de Ouro Falsificado | Feitiço | Semideus | Velo dourado com a tinta descascando |
| `S5.png` | Hidra Indecisa | Criatura — Monstro | Semideus | Hidra com as cabeças discutindo para que lado ir |
| `T1.png` | Carregador de Céu Júnior | Criatura — Lacaio | Titã | Titã jovem segurando um pedacinho de céu |
| `T2.png` | Ninfa de Oceano | Criatura — Lacaio | Titã | Ninfa nas ondas segurando um jarro de água |
| `T3.png` | Fogo de Prometeu (Sem Nota) | Feitiço | Titã | Prometeu passando a tocha escondido, sem nota fiscal |
| `T4.png` | Hora do Lanche de Cronos | Feitiço | Titã | Cronos à mesa, de guardanapo, olhando o relógio |
| `T5.png` | Talos, o Portão de Bronze | Criatura — Monstro | Titã | Gigante de bronze parado como um portão |

## Fundos (2)

| Arquivo | Telas | Como deve ser |
| --- | --- | --- |
| `olimpo.jpg` | Menu, seleção de herói, histórico, regras e resultado | Vista do Monte Olimpo; o centro, só céu e nuvens, fica atrás do painel escuro. O jogo põe um véu escuro leve por cima (`VEU_OLIMPO`, no `Estilo.h`) |
| `mesa.jpg` | Mulligan e partida | Tampo de mármore branco visto de cima, com o centro liso para as cartas. Sem véu: os textos ficam em painéis escuros |

## Heróis (9)

Retrato ou busto, de frente, bem recortado: no ícone de 48 px só o rosto e um símbolo aparecem.

| Arquivo | Classe | Símbolo sugerido |
| --- | --- | --- |
| `Zeus.png` | Deus | Raio |
| `Poseidon.png` | Deus | Tridente |
| `Hades.png` | Deus | Elmo e chamas azuis |
| `Hércules.png` | Semideus | Pele de leão e clava |
| `Perseu.png` | Semideus | Escudo espelhado |
| `Jasão.png` | Semideus | Velo de ouro |
| `Cronos.png` | Titã | Foice |
| `Oceano.png` | Titã | Ondas e chifres de touro |
| `Hiperião.png` | Titã | Sol |
