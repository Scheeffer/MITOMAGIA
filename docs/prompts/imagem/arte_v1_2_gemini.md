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

Os prompts das 20 cartas entram aqui depois que o autor aprovar o desenho das cartas (nome, efeito e piada visual de cada uma), no mesmo formato da tabela de cartas de [arte_do_jogo_gemini.md](arte_do_jogo_gemini.md#cartas-20).
