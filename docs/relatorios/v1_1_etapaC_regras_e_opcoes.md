# v1.1 · Etapa C — Tela de Regras e Opções completa

| | |
| --- | --- |
| Data | 04/12/2026 |
| Prompt | [02_finalizacao_reestruturacao_v1_1.md](../prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md), Etapa C |
| Commit | Sugerido na seção 6 (aguardando aprovação) |
| Aprovação | Aguardando |

## 1. Objetivo

Implementar os dois itens do backlog autorizados no prompt:
- a **Tela de Regras** ("Como jogar");
- a **Tela de Opções completa**: ligar e desligar o relógio do turno, gravando a escolha em `opcoes.txt`.

## 2. O que foi feito

### 2.1 Tela de Regras

- Nova classe **`TelaRegras`** (`src/interface/TelaRegras.h`/`.cpp`), mais uma tela no `QStackedWidget`. É aberta pelo novo botão **Regras** do menu e tem um botão **Voltar**.
- O texto é fixo e vem da seção 5 do Documento de Projeto, em seis blocos:
  1. objetivo;
  2. Dracmas, renda e estoque;
  3. turno e relógio;
  4. mulligan e combate;
  5. palavras-chave e gatilhos;
  6. as três classes.

  O tom é o do jogo ("O manual que ninguém leu, em seis partes"). Nenhuma regra nova.
- **Números das classes:** o bloco 6 lê vida, escudo e poder do `Catalogo` (`herois.txt`), em vez de repeti-los. Se o equilíbrio mudar de novo, a tela acompanha, porque as classes são dados (DP03). O estilo de cada classe vem de `identidadeDaClasse()`, que saiu do `TelaSelecaoHeroi.cpp` para o `Estilo.h`. Assim a seleção de herói e as regras usam o mesmo texto.
- **Tamanho:** a tela cabe inteira na janela de 1366×768, sem rolagem.

### 2.2 Relógio do turno nas Opções

- **`Opcoes`** ganhou `relogioLigado` (padrão: ligado), com `getRelogioLigado()` e `setRelogioLigado(bool)`. A opção é gravada como `relogioLigado;1` ou `relogioLigado;0`.
  - **Arquivo antigo:** um `opcoes.txt` sem a chave mantém o padrão, então o arquivo da v1 continua valendo.
  - **Valor inválido:** um valor diferente de 0 ou 1 é ignorado e avisado no console, como as outras linhas inválidas.
- **Aba Opções da partida:** ganhou a caixa **"Relógio de 60 s por turno"**, com uma explicação curta.
  - **Desligado:** o `timerTurno` não corre e o centro mostra "sem limite de tempo". O seu turno só acaba no botão, e a IA continua com a pausa normal: ela encerra o turno quando não tem mais o que fazer.
  - **Religado no meio de um turno:** o turno ganha 60 s novos.
  - **Desistir:** o relógio só volta a correr depois da pergunta "Desistir?" se estiver ligado.

### 2.3 Testes e documentação

- **4 testes novos** em `TestesPersistencia.cpp`:
  - o relógio começa ligado;
  - o relógio desligado é gravado e relido;
  - um `opcoes.txt` antigo, sem a chave, mantém o relógio ligado e lê a pausa;
  - um valor diferente de 0 ou 1 é ignorado.
- **`docs/MODELAGEM_UML.md`:**
  - seção 1 e contagem de classes: 9 de interface;
  - seção 3.4 (`Opcoes`) e seção 3.5 (`identidadeDaClasse` no `Estilo.h`);
  - seção 6: `TelaMenu`, nova `TelaRegras` e `TelaPartida`;
  - 4 linhas "v1.1 C" na 7.1 e uma regra interpretada sobre o relógio desligado.
- **`docs/uml/gerar_uml_astah.js`:** a `TelaRegras` (com herança e composição), o `Opcoes`, a `TelaMenu` e a `TelaPartida`, com a sintaxe conferida (`node --check`).
- **`docs/DOCUMENTO_DE_PROJETO.md`, versão 1.3:**
  - RF01 (menu com Regras), RF10, RF17 e RN07 (relógio desligável);
  - seção 7 (opções na partida e a tela 7, Regras) e seção 8 (`opcoes.txt`);
  - backlog: os dois itens com o status "Implementada (v1.1)".
- **`README.md`:** controles (relógio), o botão Regras, o `opcoes.txt` e as próximas atualizações.
- **`dados/FORMATO.md`:** a chave `relogioLigado` e o que acontece com um arquivo antigo.
- **`docs/ROTEIRO_APRESENTACAO.md`:** os links `arquivo:linha` que mudaram de lugar.

**Arquivos de código:**
- Novos: `TelaRegras.h` e `TelaRegras.cpp`.
- Alterados:
  - `CMakeLists.txt`;
  - `Opcoes.h` e `Opcoes.cpp`;
  - `TelaPartida.h` e `TelaPartida.cpp`;
  - `TelaMenu.h` e `TelaMenu.cpp`;
  - `JanelaPrincipal.h` e `JanelaPrincipal.cpp`;
  - `Estilo.h` e `Estilo.cpp`;
  - `TelaSelecaoHeroi.cpp`;
  - `TestesPersistencia.cpp`.

## 3. Como testar na interface

1. **Menu → Regras:** a tela "Como jogar" abre com os seis blocos; as classes mostram Titã com vida 35. **Voltar** leva ao menu.
2. **Jogar → Zeus → Confirmar.** Na aba **Opções**, desmarque "Relógio de 60 s por turno". O centro mostra "sem limite de tempo".
3. **Encerrar turno:** a IA joga com a pausa normal e devolve a vez sozinha, sem limite de tempo.
4. Marque a caixa de novo: o relógio volta a contar a partir de 60 s.
5. Feche e abra o jogo: a escolha volta do `opcoes.txt` (linha `relogioLigado;0` ou `relogioLigado;1`).

Os passos 1 a 4 foram conferidos pela interface. Com a semente 251, a partida continua sendo Zeus contra Jasão, com a mesma mão. O `opcoes.txt` que o teste criou na pasta de build foi apagado, porque antes não existia, e o `historico.txt` não mudou.

## 4. Build e testes

- **CMake:** rodado de novo pelo Qt Creator, por causa dos arquivos novos.
- **Build:** 0 erros e 0 avisos.
- **`mitomagia_testes`:** **161 verificações, 0 falhas** (eram 157; 4 novas).
- **Recursos proibidos:** nenhum no código novo. A `TelaRegras` só usa slots e sinais nomeados, sem lambdas.

## 5. Desvios da UML e pendências

**Desvios** (seção 7.1 da [MODELAGEM_UML.md](../MODELAGEM_UML.md), linhas "v1.1 C"):
- nova classe `TelaRegras` e o sinal `TelaMenu::regrasPedido()`;
- no `Opcoes`: `−relogioLigado`, `+getRelogioLigado()` e `+setRelogioLigado(bool)`;
- na `TelaPartida`: o slot `relogioAlterado(bool)` e a caixa na aba Opções;
- `identidadeDaClasse()` foi para o `Estilo.h`.

**Diagramas do Astah para gerar de novo:** o **5** (Persistência: `Opcoes`) e o **7** (Interface: `TelaRegras`, `TelaMenu`, `TelaPartida`). Somados aos da Etapa A, ficam o **3, 4, 5 e 7**. O script já tem todos os dados: basta rodá-lo uma vez num projeto novo do Astah e exportar os PNGs.

**Pendências:**
- **Contagem de testes (161):** o `CHECKLIST_V1.md` e o roteiro só são atualizados na Etapa F.
- **Imagens embutidas:** com o CMake rodado de novo, as imagens `.jpg` que você commitou passaram a ser embutidas no executável pelo `.qrc`, mas o jogo ainda procura `.png`. Só o Zeus e o Poseidon (`.png`) já aparecem na seleção de herói. A Etapa E converte o resto.

## 6. Commit sugerido

```
Etapa C da v1.1: Tela de Regras e opção do relógio do turno

- TelaRegras ("Como jogar") no QStackedWidget, aberta pelo botão Regras
  do menu; texto da seção 5 do documento; números das classes lidos do Catalogo
- Opcoes ganha relogioLigado (relogioLigado;1/0 em opcoes.txt; arquivo antigo
  sem a chave mantém o padrão ligado)
- aba Opções da partida com a caixa "Relógio de 60 s por turno"; desligado,
  nenhum turno tem limite de tempo
- identidadeDaClasse vai para o Estilo (seleção de herói e regras)
- 4 testes novos (161 verificações); UML 7.1, script do Astah, Documento 1.3,
  README e FORMATO
```
