# CLAUDE.md — Contexto do projeto MITOMAGIA

Este arquivo orienta o Claude Code neste repositório. Leia-o inteiro antes de qualquer tarefa.

## O projeto

MITOMAGIA é um jogo de cartas por turnos, estilo Hearthstone, com tema de mitologia grega (tom cômico), em que 1 jogador enfrenta a IA. É o **projeto final da disciplina PRG203405 — Programação Orientada a Objetos (IFSC)**. O professor vai **ler o código, ver o jogo funcionando e fazer perguntas sobre as decisões de POO**. Por isso, clareza e justificativa das decisões valem tanto quanto o jogo funcionar.

Apresentação: **11/12/2026**.

## Fontes da verdade (leia antes de codar)

| Arquivo | O que define |
| --- | --- |
| `docs/DOCUMENTO_DE_PROJETO.md` | Requisitos (RF01–RF17, RNF01–RNF09), regras de negócio (RN01–RN34), catálogo das 20 cartas, interface, persistência, critérios de aceite |
| `docs/MODELAGEM_UML.md` | Camadas, dicionário de classes (atributos e métodos), enumerações, relacionamentos e multiplicidades, decisões de projeto (DP01–DP11), rastreabilidade dos conceitos de POO |
| `docs/uml/diagrama_classes.png` | Visão geral do diagrama de classes |

**A UML é o artefato autoritativo.** O código segue a modelagem, não o contrário. Se durante a implementação um método, atributo ou relação precisar mudar, **implemente a mudança mínima, registre-a no relatório da etapa e atualize `docs/MODELAGEM_UML.md`** — nunca desvie em silêncio.

Onde a documentação não define uma regra, vale a regra do Hearthstone.

## Ambiente

- C++17, **Qt 6.12.1 (Qt Widgets)**, CMake, Qt Creator 21, Windows.
- O compilador é o do kit Qt instalado (MSVC 2022 ou MinGW 64-bit): o `CMakeLists.txt` deve funcionar com os dois.
- Avisos do compilador ligados: `-Wall -Wextra` (GCC/MinGW) ou `/W4` (MSVC). O código deve compilar **sem avisos**.

## Restrições de linguagem (obrigatórias — RNF03/RNF04)

O código deve usar **apenas o que foi visto no semestre**.

**Permitido:** classes, encapsulamento (`private`/`public`, getters `const`), construtores e destrutores, lista de inicialização, herança pública, classe abstrata, `virtual`/`override`, método virtual puro, destrutor virtual, sobrecarga de métodos, de construtores e de operadores (`+`, `==`, `<<`), parâmetros padrão, `new`/`delete` com ownership explícito, `nullptr`, `std::vector`, `std::string`, `enum class`, `switch`, `std::ofstream`/`std::ifstream`/`std::stringstream`/`std::getline`/`std::stoi`, referências e ponteiros crus.

**Proibido:** `unique_ptr`/`shared_ptr`/`make_unique`, templates próprios, `std::map`/`std::set`/`std::unordered_*`, `<algorithm>` (`std::sort`, `std::shuffle`, `find_if`…), lambdas, `try`/`catch`/`throw`, `dynamic_cast`, herança múltipla, `friend`, membros `static`, move semantics, `auto` usado para esconder tipos.

Na camada de interface, o uso de Qt é livre (QObject, sinais/slots, QTimer, layouts, QStackedWidget etc.), mas sem lambdas em `connect` — use slots nomeados.

Embaralhamento: implemente **Fisher-Yates à mão** em `PilhaDeCartas::embaralhar()`, usando o `GeradorAleatorio`.

## Arquitetura (resumo — detalhes em `docs/MODELAGEM_UML.md`)

| Camada | Pasta | Pode depender de |
| --- | --- | --- |
| Modelo | `src/modelo/` | Só C++ padrão. **Única exceção:** `GeradorAleatorio` encapsula o `QRandomGenerator` (Qt6::Core) |
| Persistência | `src/persistencia/` | Modelo + `<fstream>`/`<sstream>`. Sem Qt |
| Interface | `src/interface/` | Modelo, persistência, Qt Widgets |

- A interface **só lê o estado e chama métodos públicos** da `Partida`. Nenhuma regra do jogo dentro das telas.
- **Ownership (DP01):** cada `Jogador` é o único dono de suas cartas (cria e faz `delete` no destrutor). `PilhaDeCartas` (deck, mão, descarte) e `Mesa` só guardam ponteiros. Mover carta entre zonas nunca cria nem destrói objetos.
- O `Catalogo` é dono dos modelos lidos de `cartas.txt`; o deck recebe **cópias via `clonar()`**.
- A `Partida` cria `JogadorHumano` e `JogadorIA` com `new` e os destrói no próprio destrutor.
- `JogadorIA::executarProximaAcao()` executa **uma ação por chamada** (a interface chama com `QTimer` para dar a pausa entre jogadas).

## Estrutura de pastas

```
CMakeLists.txt        alvos: mitomagia_modelo (biblioteca: modelo + persistência),
                             mitomagia (jogo Qt) e mitomagia_testes (console)
src/modelo/           uma classe por par .h/.cpp, nomes iguais aos da UML
src/persistencia/     Catalogo, Historico, RegistroPartida, Opcoes
src/interface/        JanelaPrincipal, telas e WidgetCarta
src/main.cpp
dados/                cartas.txt, herois.txt (copiados para junto do executável no build)
recursos/arte/        cartas/<id>.png e herois/<personagem>.png + recursos.qrc
testes/               testes do modelo, sem framework externo
docs/                 documentação (atualize ao desviar da UML)
```

Arquivos gerados em tempo de execução (`historico.txt`, `opcoes.txt`) ficam junto do executável e não entram no git.

## Convenções de código

- **Idioma:** identificadores e comentários em português, **sem acentos nos identificadores** (`Feitico`, `Tita`, `ClasseHeroi`). Nomes exatamente como na UML.
- Classes em `PascalCase`; métodos e variáveis em `camelCase`; constantes em `MAIUSCULAS_COM_UNDERLINE`.
- Uma classe por par `.h`/`.cpp`, com include guards (`#ifndef NOME_H`). Enumerações podem ficar juntas em `src/modelo/Enumeracoes.h`.
- **Documentação no estilo de blocos separadores, não Doxygen:**
  - seções do arquivo com `// ------------------- NOME DA SEÇÃO --- //`
  - comentário de método em uma linha com `/* ... */`
- Getters `const`; parâmetros de objetos por referência `const` quando não forem alterados.
- Sem números mágicos: limites do jogo (renda 6, estoque 10, mão 10, mesa 7, deck 10, tempo 60 s) como constantes nomeadas.
- Erros de arquivo tratados com `is_open()` e retorno `bool`, nunca com exceções.

## Forma de trabalhar

- O desenvolvimento é feito **em etapas**. **Ao fim de cada etapa, pare**, compile, rode os testes e entregue um relatório curto: o que foi feito, como testar, desvios da UML e pendências. Só siga para a próxima etapa quando o autor aprovar.
- **Não faça commit nem push** sem pedido explícito.
- Não crie funcionalidades do backlog (seção 12 do Documento de Projeto) sem pedido.
- Não baixe imagens da internet. Enquanto não houver arte, desenhe um placeholder (cor da classe + nome da carta) e deixe o caminho previsto em `recursos/arte/`.
- Se uma regra estiver ambígua ou faltar informação, pergunte em vez de inventar.

## Skills úteis (se disponíveis nesta instalação)

| Skill | Quando usar |
| --- | --- |
| `engineering:testing-strategy` | Planejar os testes do modelo antes de implementar a etapa |
| `engineering:debug` | Investigar crash, vazamento ou `delete` duplicado |
| `engineering:architecture` | Registrar um desvio da UML como decisão (alternativas e justificativa) |
| `engineering:code-review` | Revisar o código ao fim de cada etapa, antes do relatório |
| `engineering:documentation` | Atualizar README e documentação |

## Definição de pronto (v1)

Todos os critérios de aceite da seção 10 do `docs/DOCUMENTO_DE_PROJETO.md`, mais:

- compila sem avisos nos dois compiladores suportados;
- `mitomagia_testes` passa sem falhas;
- nenhum vazamento conhecido (todo `new` tem um dono que faz `delete`);
- nenhum recurso da lista proibida;
- `docs/MODELAGEM_UML.md` reflete o código final.
