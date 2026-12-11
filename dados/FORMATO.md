# Formato dos arquivos de dados

Os arquivos são texto UTF-8, com **uma linha por registro** e **campos separados por `;`**. Eles podem ser editados sem recompilar o jogo (RNF06).

Regras comuns a todos os arquivos:

- Linhas vazias e linhas que começam com `#` são ignoradas (servem para comentários).
- Espaços no início e no fim de cada campo são descartados.
- Uma linha inválida é **ignorada e avisada**, com o número da linha e o motivo (veja [onde os avisos aparecem](#onde-os-avisos-aparecem)). A leitura continua e o jogo nunca aborta por causa de uma linha ruim.
- `-` significa "campo vazio".
- Os nomes de valores fixos (tipo, classe, gatilho…) são escritos exatamente como as enumerações do código, sem acento: `Tita`, `Feitico`, `Protecao`.
- O texto livre (nome da carta, frase, personagem) pode ter acentos, mas não pode conter `;`.

### Onde os avisos aparecem

O aviso é uma linha como `[aviso] dados/cartas.txt, linha 31 ignorada: custo invalido: abc`, escrita na saída de erro do programa.

| Como o jogo foi aberto | Onde ler o aviso |
| --- | --- |
| Pelo Qt Creator, em Debug ou Release | No painel **Saída da aplicação** (Application Output) |
| Build Debug, por um terminal | No próprio terminal: no Debug, o `MITOMAGIA.exe` é um programa de console |
| Build Release ou pacote, com dois cliques | Em lugar nenhum: o Release não abre a janela de console. Para ver os avisos, abra o Prompt de Comando (`cmd`) na pasta do jogo e rode `MITOMAGIA.exe 2> avisos.txt`; os avisos ficam no `avisos.txt` |
| `mitomagia_testes` | No console, junto com o resultado dos testes. Os testes leem arquivos com linhas erradas de propósito, então esses avisos são esperados |

Ao editar um `.txt`, rode o jogo pelo Qt Creator e confira a Saída da aplicação.

## cartas.txt

```
id;nome;tipo;categoria;classe;custo;ataque;vida;palavrasChave;efeitos;frase
```

| Coluna | Valores | Observação |
| --- | --- | --- |
| id | texto único (`N1`, `D3`…) | Também dá nome à arte: `recursos/arte/cartas/<id>.png` |
| nome | texto | Nome exibido na carta |
| tipo | `Criatura`, `Feitico` | |
| categoria | `Monstro`, `Lacaio` | Só para criaturas; use `-` no feitiço |
| classe | `Neutra`, `Deus`, `Semideus`, `Tita` | |
| custo | inteiro de 0 a 10 | Dracmas para jogar |
| ataque | inteiro ≥ 0 | Só para criaturas; `-` no feitiço |
| vida | inteiro ≥ 1 | Só para criaturas; `-` no feitiço |
| palavrasChave | lista separada por `,` com `Provocar`, `Investida`, `Protecao`; ou `-` | Só para criaturas |
| efeitos | lista separada por `\|`; ou `-` | Formato de cada efeito abaixo |
| frase | texto (opcional) | Frase de humor; pode ficar vazia ou ser omitida |

### Efeitos

Cada efeito tem 4 ou 5 partes separadas por `:`:

```
Gatilho:Tipo:valor:Alvo[:duracao]
```

| Parte | Valores |
| --- | --- |
| Gatilho | `AoJogar` (feitiços), `AoEntrarEmCampo`, `AoMorrer`, `EnquantoNaMesa` (criaturas) |
| Tipo | `Dano`, `Cura`, `ComprarCarta`, `GanharDracmas`, `Buff`, `AumentarRenda`, `RoubarDracmas`, `ReduzirRenda` |
| valor | inteiro ≥ 0. No `Buff` é `ataque/vida`, por exemplo `2/0` ou `1/1` |
| Alvo | `Escolhido` (criatura ou herói), `CriaturaEscolhida`, `CriaturaAliada`, `ProprioHeroi`, `HeroiInimigo`, `Nenhum` |
| duracao | opcional. Número de turnos dos efeitos de renda ("por N turnos"). Sem ela, um efeito de renda vale só na próxima renda; nos outros tipos, ela não é usada |

Regras conferidas na leitura:

- Feitiço só tem efeitos `AoJogar`, e criatura nunca tem.
- `EnquantoNaMesa` só vale para `AumentarRenda` e `ReduzirRenda`. O efeito dura enquanto a criatura estiver em campo.
- `RoubarDracmas` e `ReduzirRenda` sempre agem sobre o adversário. Por convenção, o alvo deles é `HeroiInimigo`.

Exemplos:

```
D3;Sacerdote Dizimista;Criatura;Lacaio;Deus;3;2;3;-;EnquantoNaMesa:AumentarRenda:1:Nenhum;
T4;Hora do Lanche de Cronos;Feitico;-;Tita;4;-;-;-;AoJogar:Dano:2:Escolhido|AoJogar:ReduzirRenda:1:HeroiInimigo:2;
```

## herois.txt

Há dois tipos de linha, identificados pelo primeiro campo. A ordem entre eles não importa.

```
CLASSE;nome;vida;escudo;danoPoder;custoPoder
PERSONAGEM;nome;classe
```

- **CLASSE** define os números de uma classe de herói: `Deus`, `Semideus` ou `Tita`. Vida ≥ 1; escudo, dano e custo do poder ≥ 0.
- **PERSONAGEM** cria um herói com o nome dado e os números da classe (RN14). A classe precisa ter uma linha `CLASSE`.

## historico.txt (gerado pelo jogo)

Uma linha por partida terminada, gravada junto do executável:

```
data;heroiJogador;classeJogador;heroiIA;resultado;turnos
28/11/2026 21:40;Zeus;Deus;Cronos;Vitoria;14
```

`resultado` é `Vitoria` ou `Derrota`, sempre do ponto de vista do jogador. A classe é gravada junto para calcular as estatísticas por classe mesmo que `herois.txt` mude depois.

## opcoes.txt (gerado pelo jogo)

Uma preferência por linha, no formato `chave;valor`:

```
pausaIA;1000
relogioLigado;1
```

- `pausaIA` é a pausa entre as ações da IA, em milissegundos. Os valores ficam entre 200 e 5000; um valor fora da faixa é ajustado para o limite mais próximo.
- `relogioLigado` liga (`1`) ou desliga (`0`) o relógio de 60 s do turno. Outro valor é ignorado.

Uma chave que falta fica com o valor padrão (pausa de 1000 ms e relógio ligado). Assim, um `opcoes.txt` antigo, só com a pausa, continua valendo.
