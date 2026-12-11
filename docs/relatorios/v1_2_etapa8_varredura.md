# v1.2 · Etapa 8 — Varredura do repositório

| | |
| --- | --- |
| Data | 11/12/2026 |
| Origem | Etapa 8 do [status](../STATUS_E_ROADMAP.md): varrer o repositório em rodadas, até não sobrar informação errada nem resto antigo. O autor pediu que o Claude Code a fizesse |
| Situação | Aprovada pelo autor em 11/12/2026 |

## 1. Objetivo

Achar e corrigir informação errada, desatualizada ou sem uso. Os prompts e os relatórios antigos são registros: neles, só os links foram conferidos.

## 2. O que foi feito

### 2.1 As rodadas

| Rodada | O que foi conferido | Achados |
| --- | --- | --- |
| 1 | Por programa: todo nome entre crases nos 18 textos vivos existe no código ou nas pastas; toda regra e decisão citada (RF, RNF, RN, DP) existe; toda "seção N" aponta para o lugar certo | 1 |
| 2 | Leitura de cada texto vivo contra o código | 8 |
| 3 | Por programa: membros e constantes sem uso, `#include` sem uso, comentários com cara de antigos, arquivos soltos | 4 e uma observação (seção 2.3) |
| 4 | Tudo da rodada 1 e 3 de novo, mais os links, as fichas da UML e as linhas citadas no roteiro | 0 |
| 5 | 34 fatos contra o código e os dados (limites, classes, cartas, telas, enumerações…) e os links externos públicos. Os do próprio repositório, que é privado, não foram testados | 0 |

As duas últimas não acharam nada, e a varredura parou.

### 2.2 O que foi corrigido

| Onde | O que estava | O que ficou |
| --- | --- | --- |
| `src/modelo/Enumeracoes.h` (comentário) | "seção 4 da MODELAGEM_UML.md" | Seção 5, onde as enumerações estão desde a Etapa 6 |
| `src/modelo/JogadorIA.cpp` (comentário) | "Na v1 cada carta tem no máximo um efeito com alvo" | Vale para as 40 cartas; conferi no `cartas.txt` |
| `testes/DadosDeTeste.h` (comentário) | "Até a Etapa 2, as cartas são criadas direto no código" | O motivo atual: os testes das regras não dependem dos arquivos |
| `dados/FORMATO.md` | Sem duração, "o efeito é imediato" | Um efeito de renda sem duração vale só na próxima renda |
| `DOCUMENTO_DE_PROJETO.md`, seção 10 | Critérios de aceite desmarcados | Marcados: o checklist mostra os 7 atendidos |
| `DOCUMENTO_DE_PROJETO.md` e `README.md` | Persistência "grava o histórico" | Ela lê e grava o histórico e as opções |
| `CLAUDE.md` | Instruções de antes de o projeto existir ("Enquanto não existir `CMakeLists.txt`…"), "Definição de pronto (v1)", sem o `Campos` | Atualizado |
| `STATUS_E_ROADMAP.md` | "Até 11/12, só a v1.2" | A v1.2 é a versão da apresentação |
| `recursos/fontes/LEIAME.md` | As licenças "devem ir" no pacote | Elas já vão, na pasta `licencas/` |
| `prompts/LEIAME.md` | O `contexto_gemini.md` não aparecia em índice nenhum | Incluído |
| `ROTEIRO_APRESENTACAO.md` | Simulação só da Etapa 4 | Etapas 4 e 7; e um ponto fraco a mais (seção 2.3) |
| `.gitignore` | `docs/uml/_to_delete/`, pasta que não existe mais | Removido |
| `testes/.gitkeep` | Arquivo vazio, de quando a pasta não tinha testes | Removido |

### 2.3 Métodos que ninguém chama

Seis consultas públicas não são usadas pelo jogo nem pelos testes:
- `Criatura::getCategoria()`, `Criatura::getBase()` e `Criatura::temProtecao()`;
- `Efeito::getDuracao()`;
- `PilhaDeCartas::getLimite()`;
- `Feitico::precisaDeAlvoAoJogar()`.

**Não as removi.** São getters e consultas corretos, que completam a interface das classes, e tirá-los mudaria o código publicado, a UML e os diagramas no dia da apresentação. Entraram nos "Pontos fracos para assumir" do roteiro, para o caso de o professor perguntar. Na v1.3, vale decidir se saem.

O `Feitico::precisaDeAlvoAoJogar()` merece atenção: a modelagem o usa como exemplo de ocultação de nome evitada. O exemplo está certo, mas o método em si não tem quem o chame.

## 3. Como conferir

1. Abra o `git diff` desta etapa: em `src/` e `testes/`, só há comentários.
2. No README e no Documento de Projeto, confira os trechos da tabela acima.

## 4. Build e testes

| Configuração | Build | Testes |
| --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 218 verificações, 0 falhas |
| Release | 0 erros, 0 avisos | 218 verificações, 0 falhas |

**O jogo publicado continua valendo.** Gerei o pacote de novo e comparei com o da [Release v1.2](https://github.com/Scheeffer/MITOMAGIA/releases/tag/v1.2): o `MITOMAGIA.exe` é o mesmo (só mudam os 4 bytes de data e verificação), e o `dados/FORMATO.md` tem a frase corrigida. Não é preciso publicar de novo.

**Outras conferências:** 356 links relativos, nenhum quebrado; 36 fichas da UML iguais ao código; 31 links de código do roteiro na linha certa.

## 5. Desvios da UML e pendências

**Desvios:** nenhum.

**Pendências, todas do autor:**
1. Testar o `.zip` num computador sem o Qt.
2. Confirmar com o professor se o `static_cast<int>` é aceito.
3. Confirmar se a T8, a T9 e a T10 vieram do Nano Banana 2, como dizem os créditos.
4. Decidir se o repositório fica privado. Enquanto for, só quem tem acesso baixa o `.zip`.

## 6. Commit sugerido

```
Etapa 8 da v1.2: varredura do repositório

- Comentários, documentos e índices desatualizados corrigidos em 5 rodadas;
  as duas últimas sem achados
- Critérios de aceite marcados; CLAUDE.md sem instruções de antes do projeto
- Roteiro com as seis consultas públicas que ninguém chama
- Removidos testes/.gitkeep e uma regra morta do .gitignore
```
