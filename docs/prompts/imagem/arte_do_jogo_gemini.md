# Prompts de imagem — arte do MITOMAGIA (Google Gemini)

Prompts para gerar as 31 imagens do projeto: 20 cartas, 9 heróis, a capa e o logo do repositório.

- **Ferramenta:** Google Gemini, modelo Nano Banana 2. No plano gratuito, são cerca de 20 imagens por dia, e o limite muda com frequência.
- **Formato e regras:** seguem o [guia da arte](../../../recursos/arte/LEIAME.md).

## Como usar

1. **Primeira conversa.** Abra uma conversa nova no Gemini e envie, numa mensagem só, o **bloco de estilo** e o prompt da carta **N1**. Peça novas versões até gostar. A N1 aprovada vira a **imagem de referência**.
2. **Próximas cartas.** Na mesma conversa, envie o prompt da carta e **anexe a N1 aprovada**. Cada prompt termina pedindo o mesmo estilo da referência.
3. **Se o estilo desviar** (ou a conversa ficar longa), abra outra conversa, cole o bloco de estilo de novo e anexe a referência.
4. **Heróis.** Faça o **Zeus** primeiro, numa conversa nova (bloco de estilo, adendo de retrato e prompt do Zeus). O Zeus aprovado vira a referência dos outros 8 heróis.
5. **Formato.**
   - **Cartas:** peça paisagem **16:9**. O jogo usa 2:1, e o corte tira um pouco de cima e de baixo; por isso, o assunto fica no centro, com margem.
   - **Heróis:** quadrado **1:1**.
   - **Tamanho:** não precisa redimensionar. A Etapa E do Claude Code ajusta tamanho e peso.
6. **Salvar.** Salve como PNG, com o **nome exato** da coluna "Arquivo" (com acento) e na pasta indicada.
7. **Créditos.** Registre cada imagem em `recursos/arte/CREDITOS.md`: arquivo, "Google Gemini (Nano Banana 2)" e a data.
8. **Se o Gemini recusar** com a mensagem sobre "interesses dos fornecedores de conteúdo de terceiros", a descrição lembrou uma obra protegida. Foi o caso do primeiro prompt do Hades, cujo cabelo em chamas azuis lembrava um filme de animação. Abra uma conversa nova e troque os detalhes que lembram a obra. Se ainda recusar, troque o nome do personagem por uma descrição (ex.: "o deus grego do mundo dos mortos").

**Ordem sugerida:**
1. N1 (referência);
2. as outras cartas neutras;
3. as cartas de Deus, Semideus e Titã;
4. Zeus (referência dos retratos);
5. os outros 8 heróis;
6. capa e logo.

## Bloco de estilo

Cole no início de cada conversa nova:

```text
Você vai criar ilustrações para um jogo de cartas digital, cômico, sobre mitologia grega. Use sempre o mesmo estilo em todas as imagens:
- ilustração digital em estilo cartoon, com contorno escuro e limpo, cores chapadas, sombreamento suave e uma textura leve de papel;
- personagens com proporções exageradas e expressões engraçadas; humor leve, sem violência gráfica e sem sangue;
- elementos da Grécia Antiga: colunas, oliveiras, ânforas, o mar Egeu e o padrão de grega (meandro); paleta base de terracota, creme e preto, como nos vasos gregos antigos, com cores vivas por cima;
- iluminação quente e fundo simples, pouco detalhado, para o assunto principal se destacar;
- um único assunto principal, centralizado, com espaço livre nas bordas;
- nenhum texto, letra, número, moldura, borda de carta, logotipo ou marca d'água na imagem;
- design original: não imite personagens, jogos, filmes ou artistas existentes.
Cada imagem tem uma cor de destaque, usada na luz e no fundo: Neutra = cinza-azulado; Deus = dourado; Semideus = azul; Titã = bronze e terra.
```

## Cartas (20)

Pasta: `recursos/arte/cartas/` · Formato: paisagem 16:9.

Na primeira (N1), não há referência para anexar. Da segunda em diante, anexe a N1 aprovada.

| Arquivo | Carta | Prompt |
| --- | --- | --- |
| `N1.png` | Hoplita Estagiário | Carta "Hoplita Estagiário", criatura neutra. Um soldado grego novato e magrelo, com o capacete grande demais caindo sobre os olhos, lendo um pergaminho de instruções sem texto legível enquanto segura o escudo de cabeça para baixo, em posição de guarda atrapalhada. Cor de destaque: cinza-azulado. Formato paisagem 16:9, assunto no centro. |
| `N2.png` | Mercador de Azeite | Carta "Mercador de Azeite", criatura neutra. Um mercador gorducho e sorridente entre ânforas de azeite, fazendo sinal de "negócio fechado", com moedas de bronze pulando de um saquinho preso ao cinto. Cor de destaque: cinza-azulado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N3.png` | Centauro Atrasado | Carta "Centauro Atrasado", criatura neutra. Um centauro galopando apressado e suado, olhando aflito para um pequeno relógio de sol preso ao pulso, levantando poeira. Cor de destaque: cinza-azulado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N4.png` | Oráculo com Spoiler | Carta "Oráculo com Spoiler", feitiço neutro. A sacerdotisa do oráculo de Delfos sentada num tripé, envolta em fumaça roxa, tapando a boca para segurar a risada, com cara de quem vai contar o final da história. Cor de destaque: cinza-azulado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N5.png` | Imposto do Olimpo | Carta "Imposto do Olimpo", feitiço neutro. Um coletor de impostos sério, de túnica e ábaco na mão, puxando um saco cheio de moedas de bronze, com uma expressão de "é a lei". Cor de destaque: cinza-azulado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D1.png` | Raio Mal Calibrado | Carta "Raio Mal Calibrado", feitiço da classe Deus. Um raio dourado caindo ao lado do alvo e queimando uma oliveira, enquanto um soldado intacto olha aliviado; a nuvem que lançou o raio tem cara de constrangida. Cor de destaque: dourado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D2.png` | Néctar Vencido | Carta "Néctar Vencido", feitiço da classe Deus. Uma taça dourada de néctar brilhante com uma mosca voando em volta e uma etiqueta de validade pendurada, sem texto legível; o brilho de cura parece meio duvidoso. Cor de destaque: dourado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D3.png` | Sacerdote Dizimista | Carta "Sacerdote Dizimista", criatura da classe Deus. Um sacerdote de sorriso interesseiro estendendo um cesto de oferendas, com uma plaquinha pendurada no pescoço que mostra só o desenho de uma moeda. Cor de destaque: dourado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D4.png` | Ciclope Ferreiro | Carta "Ciclope Ferreiro", criatura da classe Deus. Um ciclope musculoso martelando uma peça incandescente na bigorna, com faíscas voando e óculos de proteção com uma lente só. Cor de destaque: dourado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D5.png` | Cérbero Carente | Carta "Cérbero Carente", criatura da classe Deus. Um cão enorme de três cabeças com olhos pidões, deitado de barriga para cima pedindo carinho, uma das cabeças com a língua de fora. Cor de destaque: dourado. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S1.png` | Argonauta Remador | Carta "Argonauta Remador", criatura da classe Semideus. Um jovem argonauta remando sozinho num barco grego com o remo virado ao contrário, fazendo um esforço exagerado sem sair do lugar. Cor de destaque: azul. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S2.png` | Treino com Quíron | Carta "Treino com Quíron", feitiço da classe Semideus. Um centauro sábio e barbudo de apito na boca e prancheta na mão, como personal trainer, cronometrando um jovem herói que faz flexões. Cor de destaque: azul. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S3.png` | Pégaso sem Freio | Carta "Pégaso sem Freio", criatura da classe Semideus. Um cavalo alado branco derrapando entre nuvens, com as asas abertas de forma desajeitada e um rastro de velocidade atrás. Cor de destaque: azul. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S4.png` | Velo de Ouro Falsificado | Carta "Velo de Ouro Falsificado", feitiço da classe Semideus. Uma pele de carneiro dourada pendurada num galho, com a tinta dourada descascando e mostrando a lã branca por baixo; ao pé da árvore, um pincel e uma lata de tinta. Cor de destaque: azul. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S5.png` | Hidra Indecisa | Carta "Hidra Indecisa", criatura da classe Semideus. Uma serpente de várias cabeças, cada uma apontando para um lado diferente e discutindo com as outras, enquanto uma cabeça nova brota com cara de confusa. Cor de destaque: azul. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T1.png` | Carregador de Céu Júnior | Carta "Carregador de Céu Júnior", criatura da classe Titã. Um titã jovem e forte segurando sobre os ombros um pedacinho de céu estrelado, com cara de esforço e de orgulho ao mesmo tempo. Cor de destaque: bronze e terra. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T2.png` | Ninfa de Oceano | Carta "Ninfa de Oceano", criatura da classe Titã. Uma ninfa do mar entre ondas, segurando um jarro do qual escorre uma água brilhante e curativa, com expressão gentil e divertida. Cor de destaque: bronze e terra. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T3.png` | Fogo de Prometeu (Sem Nota) | Carta "Fogo de Prometeu (Sem Nota)", feitiço da classe Titã. Um titã de capuz passando escondido uma tocha acesa por baixo do manto, olhando desconfiado para os lados, como quem faz contrabando. Cor de destaque: bronze e terra. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T4.png` | Hora do Lanche de Cronos | Carta "Hora do Lanche de Cronos", feitiço da classe Titã. Um titã idoso e barbudo sentado à mesa com guardanapo no pescoço, garfo e faca na mão e um prato vazio à frente, olhando impaciente para um relógio de sol sobre a mesa. Cor de destaque: bronze e terra. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T5.png` | Talos, o Portão de Bronze | Carta "Talos, o Portão de Bronze", criatura da classe Titã. Um gigante de bronze com rebites e placas de metal, parado de braços abertos bloqueando uma passagem entre colunas, como um portão, com expressão séria e entediada. Cor de destaque: bronze e terra. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |

## Heróis (9)

Pasta: `recursos/arte/herois/` · Formato: quadrado 1:1. O nome do arquivo tem acento quando o nome do herói tem.

**Adendo de retrato** (envie junto com o bloco de estilo, antes do primeiro herói):

```text
Agora as imagens são retratos dos heróis do jogo: busto de frente, rosto grande e expressivo, fundo liso com um gradiente na cor de destaque da classe e o símbolo do herói bem visível perto do rosto. A silhueta precisa continuar reconhecível num ícone de 48 pixels. Formato quadrado 1:1.
```

| Arquivo | Classe | Prompt |
| --- | --- | --- |
| `Zeus.png` | Deus | Retrato de Zeus, rei dos deuses: barba branca volumosa, coroa de louros e um raio dourado na mão, com uma expressão de autoridade um pouco exagerada. Cor de destaque: dourado. |
| `Poseidon.png` | Deus | Retrato de Poseidon: barba azul-esverdeada sempre molhada, coroa de conchas e tridente, com um sorriso confiante. Cor de destaque: dourado. Mesmo estilo da imagem de referência. |
| `Hades.png` | Deus | Retrato de Hades, deus do mundo dos mortos: homem de meia-idade, pele de tom natural, cabelo e barba pretos e curtos, coroa simples de ferro escuro e manto roxo-escuro, segurando uma romã aberta e um bidente, com cara de tédio e um meio sorriso sarcástico. Cor de destaque: dourado. Mesmo estilo da imagem de referência. |
| `Hércules.png` | Semideus | Retrato de Hércules: jovem musculoso com a pele de leão sobre a cabeça e a clava apoiada no ombro, com um sorriso convencido. Cor de destaque: azul. Mesmo estilo da imagem de referência. |
| `Perseu.png` | Semideus | Retrato de Perseu: jovem de capacete alado segurando um escudo espelhado e polido que reflete a luz. Cor de destaque: azul. Mesmo estilo da imagem de referência. |
| `Jasão.png` | Semideus | Retrato de Jasão: jovem capitão aventureiro com o velo de ouro sobre os ombros e o mar ao fundo. Cor de destaque: azul. Mesmo estilo da imagem de referência. |
| `Cronos.png` | Titã | Retrato de Cronos: titã idoso de barba longa, segurando uma grande foice e uma ampulheta, com cara de impaciente. Cor de destaque: bronze e terra. Mesmo estilo da imagem de referência. |
| `Oceano.png` | Titã | Retrato de Oceano: titã de barba feita de ondas e chifres de touro, cercado de água. Cor de destaque: bronze e terra. Mesmo estilo da imagem de referência. |
| `Hiperião.png` | Titã | Retrato de Hiperião: titã radiante, com o sol atrás da cabeça como uma auréola e os olhos brilhando de luz. Cor de destaque: bronze e terra. Mesmo estilo da imagem de referência. |

## Capa e logo do repositório (2)

Pasta: `docs/imagens/` (a pasta das imagens da documentação, definida na Etapa 0). Use o bloco de estilo e anexe a N1 e o Zeus como referência.

| Arquivo | Prompt |
| --- | --- |
| `capa.png` | Banner horizontal largo, formato 21:9, para o topo da página do projeto. Exceção à regra de não ter texto: escreva apenas a palavra MITOMAGIA, grande e no centro, em letras douradas com aparência de gravura grega. Atrás do título, cartas de jogo voando em leque; ao fundo, o Monte Olimpo com colunas e um céu dramático ao pôr do sol. Nenhum outro texto. Mesmo estilo das imagens de referência. |
| `logo.png` | Emblema quadrado, formato 1:1: um raio dourado atravessando uma carta de jogo, cercado por uma coroa de louros, sobre fundo liso escuro. Exceção à regra de não ter texto: logo abaixo do emblema, escreva apenas a palavra MITOMAGIA, em letras douradas. Nenhum outro texto. Mesmo estilo das imagens de referência. |
