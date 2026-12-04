# v1.1 · Etapa F — Fechamento e congelamento

| | |
| --- | --- |
| Data | 04/12/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa F |
| Commit | Feito pelo Claude Code depois da aprovação, com a mensagem da seção 6; o hash está no [índice](LEIAME.md) |
| Aprovação | Aprovada pelo autor em 04/12/2026 |

## 1. Objetivo

Fechar a v1.1 e congelar o código até a apresentação de 11/12/2026. A etapa tem quatro partes:
- revisar o código que mudou da Etapa A até a E;
- repetir a regressão completa;
- deixar os documentos finais coerentes com o código;
- revisar todos os textos sem tocar no código.

## 2. O que foi feito

### 2.1 Revisão de código (skill `engineering:code-review`)

**Escopo:** o diff de `src/`, `testes/` e `CMakeLists.txt` entre o fim da Etapa 0 (`168a275`) e o fim da Etapa E (`a5c12e8`). São 34 arquivos, com 580 linhas novas e 109 removidas.

| Foco | Resultado |
| --- | --- |
| Restrições de linguagem (RNF04) | Nenhum recurso proibido no código inteiro (não só no diff). As únicas ocorrências de "friend" e "try/catch" são comentários que explicam por que não são usados. Nenhum `connect` com lambda |
| Ownership (DP01) | Os `new` e `delete` do modelo continuam os mesmos: cartas via `clonar()` → `Jogador::~Jogador`, modelos → `Catalogo::~Catalogo`, jogadores → `Partida::~Partida`. Os widgets novos (`TelaRegras`, caixa do relógio) ficam com a posse por parent do Qt, pelo layout |
| Interface sem regras (DP11) | A `TelaRegras` só mostra texto e lê o catálogo. O relógio já era um QTimer da interface, e a opção só decide se ele corre. A renda base escondida antes do 1º turno só lê o estado (`getRenda() > 0`) |
| Correção | Dano efetivo: escudo, Proteção, excesso e contra-ataque conferidos no código e nos testes. O aviso do deck refeito sai antes da compra. A ordem de inicialização dos membros da `JanelaPrincipal` bate com a declaração (0 avisos) |
| Convenções | Comentários de uma linha `/* */`, constantes com nome (`LINHAS_DA_MENSAGEM`, `MOEDA_SINGULAR`, `VALOR_LIGADO`…), getters `const` |

**Problemas críticos:** nenhum.

**Sugestões, sem mudança agora (código congelado):**
- **Números do texto da Tela de Regras:** renda 6, estoque 10, 60 s, mão 10 e mesa 7 estão escritos no texto. Se uma constante do modelo mudar, o texto tem de mudar junto. Isso foi aceito, porque o prompt pede um texto fixo tirado do Documento.
- **Dano mostrado no log:** o log do ataque ao herói e do poder mostra o dano nominal, e a estatística usa o efetivo. A decisão está registrada no relatório da Etapa A.

**Veredito:** aprovado.

### 2.2 Regressão

| Verificação | Resultado |
| --- | --- |
| Build pelo Qt Creator (Debug2, kit MinGW 64-bit) | 0 erros e 0 avisos |
| `mitomagia_testes` | 161 verificações, 0 falhas |
| Simulação longa: **45 mil partidas** (5 mil por herói), com o lado humano jogando ao acaso pela mesma API da interface | **0 violações** em 3,17 milhões de ações; nenhuma partida travou (a mais longa teve 60 turnos; 774 terminaram em desistência) |
| Pacote de reserva (alvo `pacote`) | Gerado de novo, já com a arte: 57 MB (antes, 67,5 MB) |

O simulador da regressão é novo e descartável: está fora do repositório, em `C:\build\equilibrio\regressao.cpp`, e foi escrito com as mesmas restrições de C++ do projeto. O simulador de 29/11 usava `static`, `<random>` e `auto`. Ele usa o modelo verdadeiro, sem nenhuma mudança, e confere a cada ação:
- cartas conservadas e nenhuma carta em duas zonas;
- mão de até 10 e mesa de até 7;
- estoque entre 0 e 10, renda entre 0 e 6 e renda efetiva entre 1 e 6;
- vida e escudo válidos e nenhuma criatura morta na mesa;
- dano causado nunca negativo;
- a cada consulta que permite uma ação, a ação é aceita;
- ações inválidas recusadas sem mudar nada;
- vitória só com o herói da IA morto.

### 2.3 Documentos finais

- **`docs/CHECKLIST_V1.md`:**
  - 161 verificações, com a conta de onde vieram;
  - a simulação de 45 mil partidas como evidência;
  - critérios 1 (relógio desligável), 6 (Tela de Regras) e 7 (persistência do relógio);
  - critério 3 (arte) já ✅ desde a Etapa E;
  - os diagramas do Astah pendentes.
- **`docs/STATUS_E_ROADMAP.md`:**
  - v1.1 concluída em 04/12/2026 e **código congelado**: só entra mudança de código para corrigir um defeito;
  - Etapa F concluída;
  - nova lista do que depende de você.
- **`docs/ROTEIRO_APRESENTACAO.md`:**
  - 161 testes e a simulação de 45 mil partidas;
  - links `arquivo:linha` conferidos (sem mudanças desde a Etapa C);
  - a demo da semente 251, que segue igual;
  - a dica de desligar o relógio se a banca interromper, e a de mostrar a Tela de Regras se sobrar tempo;
  - o Plano B com o pacote;
  - **4 perguntas novas:** dano efetivo, Tela de Regras e catálogo, onde fica a regra do relógio, e como as classes foram equilibradas;
  - o ponto fraco da "arte provisória" deu lugar à nota sobre a arte gerada por IA.
- **`README.md`:** a situação (v1.1 concluída) e as próximas atualizações, com o link para os relatórios.
- **`docs/imagens/LEIAME.md`:** agora é o momento de tirar as capturas.
- **`docs/MODELAGEM_UML.md`:** sem mudança nesta etapa. Os desvios da v1.1 já estão na seção 7.1 (linhas "v1.1 A" e "v1.1 C"); nenhuma classe mudou nas Etapas B, D ou E.

### 2.4 Revisão final dos textos

Revisei os 24 arquivos de texto (todos os `.md` fora de `docs/prompts/`, que são registro, mais o `pacote/LEIAME.txt`), procurando:
- nome da moeda com inicial minúscula, herói sem acento e Titã escrito sem til;
- tabelas com número errado de colunas;
- palavras repetidas e espaços duplos ou no fim da linha.

**Correções:** nenhuma precisou ser feita nesta passada. Os 4 avisos que sobraram não são erros: `int dracmas` é o nome de um parâmetro na UML, duas frases citam um intervalo de etapas (o verificador lê a letra A como palavra repetida) e uma tabela cita entre aspas o erro antigo.

**Conferência com o código e os dados:**
- números de testes (161) no checklist e no roteiro;
- Titã com 35 no README e no Documento;
- equilíbrio de 46% a 54% no Documento, no roteiro e no status;
- arquivos e comandos citados;
- links e imagens.

Os relatórios da v1 e da v1.1 guardam os números da época de cada etapa, de propósito.

**Arquivos alterados nesta etapa:** `README.md`, `docs/CHECKLIST_V1.md`, `docs/ROTEIRO_APRESENTACAO.md`, `docs/STATUS_E_ROADMAP.md`, `docs/imagens/LEIAME.md`, o índice e este relatório.

## 3. Como testar

1. No Qt Creator, compile e rode o `mitomagia_testes`: 161 verificações, 0 falhas.
2. Siga a seção 2 do [roteiro](../ROTEIRO_APRESENTACAO.md) com `--semente 251`: a partida bate com a tabela.
3. Gere o pacote (alvo `pacote`), copie a pasta para outro lugar e abra o `demo_semente_251.bat`.

## 4. Build e testes

- **Build pelo Qt Creator:** 0 erros e 0 avisos, rodado de novo depois da revisão dos textos.
- **`mitomagia_testes`:** 161 verificações, 0 falhas.
- **Código intacto na Etapa F:** o `git diff --name-only` mostra só `README.md`, `docs/CHECKLIST_V1.md`, `docs/ROTEIRO_APRESENTACAO.md`, `docs/STATUS_E_ROADMAP.md` e `docs/imagens/LEIAME.md`, mais este relatório e o índice. Nenhum arquivo de `src/`, `testes/`, `CMakeLists.txt`, `dados/*.txt`, `recursos.qrc` nem imagem mudou.
- **Links e imagens dos `.md`:** todos apontam para arquivos que existem.

## 5. Desvios da UML e pendências

**Desvios da UML:** nenhum novo. A seção 7.1 já tem os da v1.1.

**Diagramas do Astah para gerar de novo** (o script já tem todos os dados):
- **3**, Partida e jogadores (Etapa A);
- **4**, Cartas e efeitos (Etapa A);
- **5**, Persistência (Etapa C);
- **7**, Interface (Etapa C).

Basta rodar o `gerar_uml_astah.js` uma vez num projeto novo do Astah e exportar os PNGs.

**Pendências (todas do autor):**
- **Capturas de tela:** as 7 de [docs/imagens/LEIAME.md](../imagens/LEIAME.md). Quando estiverem na pasta, eu as ponho no README e na seção 7 do Documento.
- **`static_cast`:** confirmar com o professor. Se ele não aceitar, a troca descrita no prompt fica pronta antes da apresentação.
- **Ensaio** com o roteiro. Se possível, num computador sem Qt, usando o pacote.
- **Push** dos commits locais.

## 6. Commit

```
Etapa F da v1.1: fechamento e congelamento do código

- revisão de código das Etapas A a E: sem problema crítico (RNF04, DP01, DP11)
- regressão: build sem avisos, 161 testes, 45 mil partidas simuladas sem violação
- pacote de reserva gerado de novo com a arte
- checklist, status (código congelado), roteiro (perguntas novas) e README finais
- revisão final dos textos, sem tocar no código
```
