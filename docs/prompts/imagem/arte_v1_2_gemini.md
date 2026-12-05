# Prompts de imagem — arte da v1.2 (Google Gemini)

Prompts para as imagens novas da v1.2: os **2 fundos** das telas e a arte das **20 cartas novas**. O estilo é o mesmo da v1.1; o bloco de estilo, a imagem de referência e as regras gerais estão em [arte_do_jogo_gemini.md](arte_do_jogo_gemini.md).

- **Ferramenta:** Google Gemini, modelo Nano Banana 2. No plano gratuito, são cerca de 20 imagens por dia.
- **Onde salvar:** os originais vão para `arte_originais/` (fora do git), com o nome exato da tabela, em JPG ou PNG, como o Gemini baixar. O `recursos/arte/preparar_arte.ps1` gera as versões menores que entram no jogo.
- **Créditos:** registre cada imagem em `recursos/arte/CREDITOS.md`, como na v1.1.

## Lições da v1.1 (já aplicadas nos prompts abaixo)

- Mesmo com "sem moldura", o Gemini às vezes desenha moldura preta e margem cor de papel (aconteceu no Zeus, no Poseidon, na T4 e na T5). Por isso, os prompts pedem que a ilustração **ocupe a imagem inteira, até as bordas**.
- Se aparecer a recusa sobre "interesses dos fornecedores de conteúdo de terceiros", siga o passo 8 de [arte_do_jogo_gemini.md](arte_do_jogo_gemini.md#como-usar).

## Fundos (2)

Pasta: `arte_originais/fundos/` · Formato: paisagem **16:9** · Salve no formato em que o Gemini baixar (JPG ou PNG), com o nome da tabela.

**Como usar:**
1. Abra uma **conversa nova** no Gemini.
2. Envie, numa mensagem só:
   - o **bloco de estilo** de [arte_do_jogo_gemini.md](arte_do_jogo_gemini.md#bloco-de-estilo);
   - o **adendo de fundo** abaixo;
   - o prompt do fundo.
3. Anexe a **N1** aprovada (`arte_originais/cartas/N1.png` ou `recursos/arte/cartas/N1.png`) como referência de estilo.
4. **Antes de salvar, confira:**
   - não há texto;
   - a imagem chega até as quatro bordas;
   - no Olimpo, o centro é só céu e nuvens;
   - na mesa, a vista é de cima, sem perspectiva, e o centro é liso e vazio.

   Se algum item falhar, peça uma nova versão citando o item.

**Adendo de fundo** (envie junto com o bloco de estilo):

```text
Agora a imagem não é uma carta: é um cenário de fundo para uma tela do jogo. Estas regras substituem as do bloco de estilo onde houver conflito:
- não há personagem nem assunto principal; nenhuma pessoa, animal ou criatura;
- a ilustração ocupa a imagem inteira, até as quatro bordas, sem moldura, sem margem, sem vinheta escura e sem borda de papel;
- nenhum texto, letra, número, símbolo de interface, logotipo ou marca d'água;
- o centro da imagem fica calmo e com pouco detalhe, porque elementos do jogo vão ficar por cima dele; o interesse visual fica nas laterais e nas bordas;
- mesmo traço da imagem de referência: cartoon com contorno limpo, cores chapadas e sombreamento suave;
- formato paisagem 16:9.
```

| Arquivo | Usado em | Prompt |
| --- | --- | --- |
| `olimpo` | Menu, seleção de herói, histórico, regras e resultado | Vista panorâmica do alto do Monte Olimpo, acima de um mar de nuvens, no fim da tarde. Nas laterais esquerda e direita, templos gregos de mármore branco com colunas, escadarias e oliveiras, sobre penhascos que se erguem das nuvens; ao fundo, picos nevados banhados de luz dourada. No centro da imagem, de cima a baixo, só o céu dourado e alaranjado e nuvens fofas, com pouquíssimo detalhe: essa área precisa ficar livre e calma, porque um painel escuro vai ficar por cima dela. Iluminação quente de pôr do sol, clima grandioso e um pouco cômico, como as cartas da referência. Nenhum personagem. A ilustração ocupa a imagem inteira, até as bordas, sem moldura. Formato paisagem 16:9. |
| `mesa` | Mulligan e partida | Tampo de uma mesa de mármore branco clássico, estilo Grécia antiga, visto exatamente de cima, sem perspectiva, preenchendo a imagem inteira. O mármore é branco-creme, com veios cinza-claros suaves e poucos. Em toda a volta, uma faixa larga de borda entalhada com o padrão de grega (meandro), em tom de pedra cinza com detalhes discretos em bronze, e uma roseta grega em cada canto. A área central, que ocupa cerca de 70% da imagem, é lisa, uniforme e completamente vazia: sem objetos, sem rachaduras, sem manchas, sem reflexos fortes e sem sombras, porque as cartas do jogo vão ficar por cima dela. Luz suave e uniforme vinda de cima. Nenhum objeto sobre a mesa, nenhum personagem. A ilustração ocupa a imagem inteira, até as bordas, sem moldura. Formato paisagem 16:9. |

**Se a mesa vier em perspectiva** (vista de lado ou em 3/4), responda: "Refaça com a câmera exatamente de cima, olhando para baixo, como uma foto aérea do tampo: sem pés da mesa, sem chão e sem perspectiva."

**Se o centro do Olimpo vier com templo ou pico no meio**, responda: "Mova os templos para as laterais e deixe a faixa central só com céu e nuvens."

## Cartas novas (20)

Pasta: `arte_originais/cartas/` · Formato: paisagem **16:9** · Nome do arquivo: a id da carta (ex.: `N6.jpg`), em JPG ou PNG, como o Gemini baixar.

O desenho de cada carta (nome, efeito e piada visual) foi aprovado pelo autor em 05/12/2026 no [anexo das cartas novas](../desenvolvimento/03_anexo_cartas_novas.md).

**Como usar:**
1. Abra uma **conversa nova** no Gemini e envie o **bloco de estilo** de [arte_do_jogo_gemini.md](arte_do_jogo_gemini.md#bloco-de-estilo) junto com o primeiro prompt.
2. **Anexe a N1 aprovada** em todos os prompts (`arte_originais/cartas/N1.jpg` ou `recursos/arte/cartas/N1.png`) como referência de estilo.
3. Faça uma classe por vez, na ordem da tabela, para a cor de destaque não misturar. Se o estilo desviar, abra outra conversa e cole o bloco de estilo de novo.
4. **Antes de salvar, confira:**
   - não há texto nem números na imagem;
   - a ilustração chega às quatro bordas, sem moldura e sem margem clara;
   - o assunto está no centro, com folga em cima e embaixo. O jogo corta a imagem para 2:1, tirando um pouco de cima e de baixo.
5. **Cota:** são cerca de 20 imagens por dia no plano gratuito. Se precisar refazer alguma, comece pelas cartas com mais detalhe (D9, S10, T7).
6. Depois de salvar, a Etapa 4 do Claude Code roda o `preparar_arte.ps1`, que gera os PNG de 400 × 200 px.

| Arquivo | Carta | Prompt |
| --- | --- | --- |
| `N6` | Sátiro Flautista Desafinado | Carta "Sátiro Flautista Desafinado", criatura neutra. Um sátiro magrelo, metade homem e metade bode, tocando uma flauta de Pã com as bochechas exageradamente infladas; notas musicais tortas e amassadas saem da flauta, e um passarinho num galho de oliveira tapa os ouvidos com as asas. Cor de destaque: cinza-azulado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N7` | Flecha no Calcanhar | Carta "Flecha no Calcanhar", feitiço neutro. Um guerreiro grego musculoso pulando num pé só e segurando o calcanhar com as duas mãos, onde está grudada uma flecha de ventosa de brinquedo, com uma careta de dor exagerada e cômica. Cor de destaque: cinza-azulado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N8` | Harpia Trombadinha | Carta "Harpia Trombadinha", criatura neutra. Uma harpia (mulher com asas e garras de pássaro) fugindo pelo ar com uma bolsinha de moedas presa nas garras, moedas de bronze caindo para trás e um sorriso travesso de quem aprontou. Cor de destaque: cinza-azulado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N9` | Grifo do Correio Olímpico | Carta "Grifo do Correio Olímpico", criatura neutra. Um grifo (corpo de leão, cabeça e asas de águia) de boné de carteiro e bolsa a tiracolo, entregando com orgulho um pergaminho lacrado com cera, sem nenhum texto. Cor de destaque: cinza-azulado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `N10` | Minotauro Perdido | Carta "Minotauro Perdido", criatura neutra. Um minotauro grandalhão dentro de um labirinto de muros de pedra, segurando um mapa de pergaminho de cabeça para baixo, sem texto, e coçando a cabeça entre os chifres com cara de confuso. Cor de destaque: cinza-azulado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D6` | Ganimedes, o Copeiro | Carta "Ganimedes, o Copeiro", criatura da classe Deus. Um jovem copeiro de túnica servindo néctar dourado e brilhante de uma jarra, enchendo demais a taça e derramando, com um sorriso prestativo e atrapalhado. Cor de destaque: dourado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D7` | Coruja de Atena, Fiscal de Prova | Carta "Coruja de Atena, Fiscal de Prova", criatura da classe Deus. Uma coruja de óculos redondos e uma pequena toga, segurando uma pena com uma asa e uma folha de prova sem texto com a outra, olhando por cima dos óculos com cara de fiscal rigorosa. Cor de destaque: dourado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D8` | Águia Fofoqueira do Olimpo | Carta "Águia Fofoqueira do Olimpo", criatura da classe Deus. Uma águia dourada majestosa cochichando, com uma asa na frente do bico e os olhos arregalados de quem tem uma fofoca quentíssima para contar. Cor de destaque: dourado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D9` | Ira Divina Parcelada | Carta "Ira Divina Parcelada", feitiço da classe Deus. Uma nuvem de tempestade com cara de brava lançando um raio dourado grande; atrás dela, uma fila de raios menores esperando a vez, como prestações, sem nenhum número. Cor de destaque: dourado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `D10` | Fênix com Seguro de Vida | Carta "Fênix com Seguro de Vida", criatura da classe Deus. Uma fênix de chamas douradas, tranquila e confiante, segurando com uma asa um pergaminho de apólice sem texto e com a outra uma boia salva-vidas. Cor de destaque: dourado. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S6` | Ícaro, Piloto Estagiário | Carta "Ícaro, Piloto Estagiário", criatura da classe Semideus. Um jovem com asas de penas coladas com cera voando perto de um sol sorridente, com cara de pânico; algumas penas se soltando e gotas de cera pingando. Cor de destaque: azul. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S7` | Sandálias Aladas de Segunda Mão | Carta "Sandálias Aladas de Segunda Mão", feitiço da classe Semideus. Um par de sandálias gregas com asinhas remendadas com fita, voando torto porque uma asa bate mais que a outra, deixando um rastro de poeira. Cor de destaque: azul. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S8` | Atalanta, Treinadora de Corrida | Carta "Atalanta, Treinadora de Corrida", criatura da classe Semideus. Uma corredora atlética de túnica curta e apito na boca, correndo de lado e incentivando com o braço um soldado ofegante que vem atrás dela. Cor de destaque: azul. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S9` | Teseu e o Novelo Embolado | Carta "Teseu e o Novelo Embolado", criatura da classe Semideus. Um jovem herói grego todo enrolado num novelo de lã vermelha embolado, tentando se soltar com cara de frustrado, com a entrada escura de um labirinto de pedra atrás dele. Cor de destaque: azul. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `S10` | Cavalo de Troia (Presente!) | Carta "Cavalo de Troia (Presente!)", criatura da classe Semideus. Um grande cavalo de madeira com um laço de presente vermelho na cabeça; por uma portinha entreaberta na barriga, vários pares de olhos curiosos espiam do escuro. Cor de destaque: azul. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T6` | Gigante de Pedra Sonolento | Carta "Gigante de Pedra Sonolento", criatura da classe Titã. Um gigante feito de blocos de pedra, dormindo em pé encostado numa muralha, com uma bolha de sono saindo do nariz e um passarinho pousado no ombro. Cor de destaque: bronze e terra. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T7` | Amnésia de Mnemósine | Carta "Amnésia de Mnemósine", feitiço da classe Titã. Uma titã de túnica, cercada de pergaminhos espalhados, com vários barbantes amarrados nos dedos para lembrar das coisas, olhando confusa para um baú de moedas trancado. Cor de destaque: bronze e terra. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T8` | Atlas, o Carregador Sênior | Carta "Atlas, o Carregador Sênior", criatura da classe Titã. Um titã musculoso e grisalho segurando o globo celeste nos ombros com uma mão só, sem esforço, e fazendo sinal de positivo com a outra, com cara tranquila de veterano. Cor de destaque: bronze e terra. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T9` | Cobrador de Pedágio do Tártaro | Carta "Cobrador de Pedágio do Tártaro", criatura da classe Titã. Um titã gordo e mal-humorado sentado numa cabine de pedra na entrada de uma caverna escura, com a mão estendida cobrando uma moeda de quem quer passar. Cor de destaque: bronze e terra. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
| `T10` | Colo de Gaia | Carta "Colo de Gaia", feitiço da classe Titã. Uma deusa-terra gigante feita de colinas, grama e flores, segurando com carinho de mãe um pequeno guerreiro grego nas mãos em concha. Cor de destaque: bronze e terra. A ilustração ocupa a imagem inteira, até as bordas, sem moldura e sem margem. Formato paisagem 16:9, assunto no centro, mesmo estilo da imagem de referência. |
