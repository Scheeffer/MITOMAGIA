# v1.2 · Etapa 7 — Regressão e pacote candidato

| | |
| --- | --- |
| Data | 11/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 7 |
| Situação | Aprovada pelo autor em 11/12/2026 |

## 1. Objetivo

Provar que a v1.2 está pronta e gerar o pacote candidato. O código do jogo não mudou nesta etapa: ele é o mesmo da tag `v1.2`.

## 2. Evidências

### 2.1 Build e testes

Recompilei as duas configurações **do zero** (`--clean-first`), porque um build parcial não repete os avisos dos arquivos que já estavam compilados.

| Configuração | Arquivos compilados | Erros | Avisos (`-Wall -Wextra`) | Testes |
| --- | --- | --- | --- | --- |
| Debug (Debug2) | 54 | 0 | 0 | 218 verificações, 0 falhas |
| Release | 54 | 0 | 0 | 218 verificações, 0 falhas |

### 2.2 Simulação longa

A mesma da Etapa F da v1.1, recompilada com o código e os dados exatos do repositório. Um lado joga ao acaso pelos mesmos métodos da interface, e a IA joga do outro.

```
partidas 45000 | acoes 2834325 | desistencias 774 | turnos medio 17 | maior partida 47 turnos
VIOLACOES: 0
```

A cada ação, ela confere:
- **cartas:** nenhuma some, se duplica ou fica em duas zonas;
- **limites:** mão, mesa, estoque e renda;
- **vida e escudo:** sempre válidos, e nenhuma criatura morta na mesa;
- **regras:** a consulta (`podeJogarCarta`…) concorda com a ação, e uma ação recusada não muda nada.

### 2.3 Recursos proibidos

Busquei em `src/` e `testes/` com `git grep -nE`, um padrão por recurso:

| Recurso | Padrão (resumo) | Ocorrências |
| --- | --- | --- |
| Lambda | `[&]`, `[=]`, `[...](...) {` | 0 |
| `auto` | `\bauto\b` | 0 |
| `static` | `\bstatic\b` | 0 |
| `static_cast` que não seja para `int` | `static_cast<` | 0 (os 73 do código são `static_cast<int>`) |
| `<algorithm>` e funções dele | `<algorithm>`, `std::sort`, `std::shuffle`, `std::max`… | 0 |
| `try` / `catch` / `throw` | as três palavras | 0 |
| `dynamic_cast` e outros casts | `dynamic_cast`, `qobject_cast`, `reinterpret_cast`, `const_cast` | 0 no código; 1 num comentário da `Partida.cpp`, que diz que ele **não** é usado |
| `friend` | `\bfriend\b` | 0 |
| `std::map` / `std::set` / `std::unordered_*` | idem | 0 |
| Ponteiros inteligentes | `unique_ptr`, `shared_ptr`, `QPointer`… | 0 |
| `std::move` e `&&` de tipo | idem | 0 |
| Template próprio | `template <` | 0 |
| Herança múltipla | `class A : B, C` | 0 |
| Qt no modelo e na persistência | `#include <Q` | 1, o `QRandomGenerator` do `GeradorAleatorio` (exceção prevista, DP06) |

**Os padrões funcionam:** rodei os mesmos numa amostra com uma violação de cada tipo, e todos acharam.

**O que aparece e é permitido:** quatro `vector.erase(vector.begin() + i)`, para tirar um item do meio de um `std::vector`.

### 2.4 Posse de memória das classes novas

| Classe | Quem cria | Quem destrói |
| --- | --- | --- |
| `EventoBatalha` | A `Partida`, por valor, dentro de um `std::vector` | Automático. `consumirEventos()` devolve uma cópia e esvazia a lista |
| `TelaComFundo` (as 7 telas) | A `JanelaPrincipal`, com `new` | O Qt, pelo `QStackedWidget`. As duas imagens são membros por valor |
| `BalaoDeValor` | A `TelaPartida`, com `new` e a tela como pai | Ele mesmo, no fim da animação (`deleteLater()`); ou `desligar()`, com `delete`; ou a tela, se ela acabar antes |
| `BalaoDeFala` | A `TelaPartida`, uma vez, no construtor | O Qt, junto com a tela |
| `RotuloClicavel` | As telas, com `new` | O Qt, junto com a tela |
| `DialogoManual` | A `TelaMenu`, como variável local | Automático, quando o `exec()` termina |

Duas medições:
- **Modelo:** catálogo, 3 decks de 20 e 200 partidas fizeram 70.494 alocações, e nenhum objeto sobrou.
- **Balões:** um programa à parte criou centenas deles, nos três finais possíveis:

  | Final | Criados | Apagados |
  | --- | --- | --- |
  | A animação termina | 300 | 300 |
  | A partida acaba no meio (`desligar()`) | 100 | 100 |
  | A tela é destruída no meio | 100 | 100 |

**Ponteiros guardados:** `EventoBatalha` e `cartasAntes` apontam para cartas. A tela consome os eventos depois de cada ação e limpa a lista em `desligar()`, que roda antes do `delete` da `Partida`. Nenhum ponteiro fica solto.

### 2.5 Revisão do código desde a v1.1

Reli todo o `git diff be2c7a9..HEAD` de `src/` (45 arquivos) com a skill `engineering:code-review`. **Nada crítico, e nenhuma regra do jogo dentro das telas.**

Os três detalhes abaixo já estavam registrados na Etapa 5. Não os corrigi, porque são pequenos e o código está publicado e congelado para a apresentação:

| Detalhe | Efeito |
| --- | --- |
| O Histórico mostra "1 partidas" quando há uma só | Só texto. Na apresentação não aparece, se o `historico.txt` já tiver partidas |
| As setas do campo de pausa, nas Opções, quase não aparecem | O campo funciona: dá para digitar ou usar a roda do mouse |
| Com o disco cheio, `salvar()` devolve `true` | Raro; os arquivos têm poucos bytes |

**Tamanho da janela:** ela abre em 1366×768 e aceita encolher até 1128×664. Num projetor de 1366×768, maximize a janela: tudo cabe. Acrescentei isso à lista do roteiro.

## 3. Pacote candidato

`C:\build\MITOMAGIA-Release\MITOMAGIA_v1.2_windows.zip` (24,5 MB)

**É o mesmo que já está publicado** na [Release v1.2](https://github.com/Scheeffer/MITOMAGIA/releases/tag/v1.2). Comparei os dois arquivo por arquivo: só mudam 4 bytes do `MITOMAGIA.exe`, a data e a soma de verificação que o compilador grava a cada build. Não é preciso publicar de novo.

## 4. Capturas de tela

O prompt previa que o autor tirasse as capturas. Como eu consigo tirá-las do próprio jogo, fiz as 9 da [lista](../imagens/LEIAME.md), com o pacote e a semente da demonstração. Se preferir outra imagem, é só trocar o arquivo, com o mesmo nome.

| Onde | Imagens |
| --- | --- |
| [`README.md`](../../README.md) | Menu, partida com o alvo e balões |
| [Documento de Projeto, seção 7.1](../DOCUMENTO_DE_PROJETO.md#71-galeria) | As 9, numa galeria |

São JPG de 1366×799, com menos de 210 KB cada. Elas não entram no executável. A do Histórico mostra as 6 partidas do autor e a da demonstração.

### 4.1 Diagramas rearrumados pelo autor

Nesta etapa, o autor arrumou os diagramas 2, 3 e 9 à mão no Astah: levou as notas para os espaços livres e deixou o 3 mais compacto. Nenhuma classe, membro ou relação mudou.
- **`MITOMAGIA.asta`:** é o arquivo salvo por ele.
- **PNG dos diagramas 2, 3 e 9:** exportados de novo. Os outros 7 saíram iguais.
- **`gerar_uml_astah.js`:** recebeu as mesmas posições (opções `posicoes` e `notaEm`), para uma geração nova não desfazer a arrumação. Conferi: 109 das 110 caixas e notas ficam no mesmo lugar e com o mesmo tamanho; a nota do diagrama 3 só sai um pouco menor.

## 5. Como conferir

1. Abra o README no GitHub, depois do push, e veja se as três imagens aparecem.
2. Veja a galeria na seção 7.1 do Documento de Projeto.
3. Se quiser repetir os testes: Qt Creator, alvo **mitomagia_testes** → Executar.

## 6. Desvios da UML e pendências

**Desvios:** nenhum. O código não mudou.

**Pendências:**
1. **Testar o `.zip` num computador sem o Qt** (lista na seção 3 do [relatório da Etapa 5](v1_2_etapa5_pacote_zip.md)).
2. **Confirmar com o professor** se o `static_cast<int>` é aceito. É o único cast do código.
3. **Modelo da T8, da T9 e da T10** nos créditos (pendência da Etapa 4).

## 7. Commit sugerido

```
Etapa 7 da v1.2: regressão final e capturas de tela

- Build do zero sem avisos em Debug e Release; 218 verificações; 45 mil
  partidas sem violação; nenhum recurso proibido; nenhum vazamento
- Pacote candidato igual ao publicado na Release v1.2
- 9 capturas de tela no README e na galeria do Documento de Projeto
- Diagramas 2, 3 e 9 rearrumados no Astah, com as mesmas posições no script
```
