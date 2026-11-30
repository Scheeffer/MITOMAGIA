# Prompt de finalização e reestruturação — v1.1 do MITOMAGIA (prazo: quarta, 02/12/2026)

> Como usar: com o Qt Creator aberto (uma única janela, projeto carregado), abra o Claude Code na pasta do repositório e envie: **"Leia e execute docs/prompts/desenvolvimento/02_finalizacao_reestruturacao_v1_1.md"**. Cada etapa termina com um relatório e espera a sua aprovação.

---

## Objetivo

Até **quarta, 02/12**, em três passos:

1. **Reestruturar o repositório** para que alguém no início do estudo de programação consiga se orientar sozinho nele (Etapa 0):
   - documentação enxuta e com imagens;
   - prompts organizados em subpastas;
   - o relatório de cada etapa do desenvolvimento numa subpasta de `docs/`;
   - todos os textos revisados, conferidos e corrigidos, sem tocar no código.
2. **Continuar de onde paramos:** a finalização da v1.1 já planejada (Etapas A a F):
   - os 7 achados resolvidos;
   - o equilíbrio das classes;
   - a Tela de Regras e a opção de ligar/desligar o timer;
   - o pacote executável de reserva para a sala;
   - a arte integrada, quando eu fornecer as imagens;
   - a documentação coerente com o código e o código congelado.
3. **Terminar na quarta** para sobrar folga até a apresentação de 11/12: tempo para melhorias e para eu estudar o código e a arquitetura.

## Contexto

- Leia o `CLAUDE.md` inteiro. Depois leia:
  - `docs/STATUS_E_ROADMAP.md`: estado atual e o roteiro da v1.1. Os 7 achados e a matriz de equilíbrio estão em `docs/relatorios/v1_0_extra_testes_e_equilibrio.md`;
  - `docs/CHECKLIST_V1.md` e `docs/ROTEIRO_APRESENTACAO.md`;
  - `recursos/arte/LEIAME.md` e `docs/prompts/imagem/arte_do_jogo_gemini.md`;
  - `docs/prompts/desenvolvimento/01_desenvolvimento_v1.md`, que define as 4 etapas da v1;
  - as seções 5.3, 6, 7, 11 e 12 do `docs/DOCUMENTO_DE_PROJETO.md`.
- **Ponto de partida:** v1 completa no `main`. O build não tem avisos e o `mitomagia_testes` passa com 143 verificações e 0 falhas.
- **Arquivos sem commit:** `docs/prompts/` tem dois arquivos novos que ainda não foram commitados: este prompt e `imagem/arte_do_jogo_gemini.md`. Os dois são meus e entram no commit da Etapa 0.
- **Servidor `qtcreator`:** confirme a conexão antes de tudo. Build, execução e testes passam por ele.
- **A UML continua autoritativa.** Toda mudança de classe, atributo ou método vai para:
  - o `docs/MODELAGEM_UML.md`, com o desvio registrado na seção 7.1;
  - os dados do `docs/uml/gerar_uml_astah.js`.

  Quem roda o Astah sou eu: no fim de cada etapa, diga se algum diagrama precisa ser gerado de novo e qual.
- **Esta mensagem é o pedido explícito para os dois itens do backlog da Etapa C** (Tela de Regras e Tela de Opções completa). Nenhum outro item do backlog está autorizado.
- **Caminhos dos documentos:** a Etapa 0 pode mover, juntar ou renomear documentos. Nas etapas seguintes, use os nomes novos que você listar no relatório da Etapa 0.

## Forma de trabalhar

Sete etapas, de 0 a F. **As etapas não têm data fixa:** comece agora pela Etapa 0 e siga a ordem, emendando uma na outra assim que eu aprovar. O único prazo é terminar tudo até quarta, 02/12. A Etapa E depende das minhas imagens: se elas ainda não estiverem prontas quando chegar a vez dela, siga para a F. Quando eu entregar as imagens, rode a E e, no fim dela, repita a regressão e a atualização de documentos da F.

**Pare ao fim de cada etapa** e entregue um relatório, sempre neste modelo:
- objetivo da etapa e data;
- o que foi feito, com os arquivos alterados;
- como eu testo na interface;
- o resultado do build e dos testes;
- os desvios da UML e as pendências;
- uma mensagem de commit sugerida.

Salve o relatório também como arquivo em `docs/relatorios/` (veja a Etapa 0) **antes** de pedir minha aprovação; ele entra no commit da etapa. Só faça o commit quando eu aprovar. Não faça push.

A Etapa 0 tem duas paradas: depois do inventário (Passo 1) e no fim da etapa.

### Etapa 0 — Reestruturação do repositório para iniciantes

**Problema:** o repositório acumulou informação que não ajuda quem chega:
- relatórios datados e estado do git;
- números que mudam a cada etapa;
- texto repetido em vários arquivos;
- documentos de processo misturados com a documentação do projeto.

**Leitor-alvo:** um estudante no início do curso de programação. Ele sabe o que são variável, função e laço, mas ainda não domina POO, Qt nem CMake.

**Resultado esperado:** só com o `README.md`, esse leitor responde:
1. O que é o MITOMAGIA e como se joga, em poucas linhas.
2. Por que ele existe: projeto final da disciplina PRG203405 (POO) do IFSC.
3. Com que linguagem, softwares e ferramentas foi feito, e para que serve cada um: C++17, Qt 6 (Qt Widgets), CMake, Qt Creator com o kit MinGW, Astah (UML), Git e GitHub. A arte é gerada no Google Gemini e tem de ser citada; pergunte se devo citar também as ferramentas de IA usadas no desenvolvimento.
4. Como baixar, compilar e jogar.
5. Como as pastas estão organizadas (incluindo para que servem `CLAUDE.md` e `.mcp.json`) e por onde começar a ler o código.
6. Quais são as próximas atualizações.

**Passo 1 — Inventário. Não altere nenhum arquivo ainda.**
- Monte uma tabela com cada arquivo e pasta fora de `src/` e `testes/`, ou seja: raiz, `docs/`, `dados/` e `recursos/`. Para cada um:
  - o que contém;
  - para quem serve;
  - a proposta: manter, juntar com outro, mover, reescrever ou apagar;
  - o motivo, em uma linha.
- Proponha a estrutura final de `docs/`: quais arquivos ficam, com um único propósito cada.
- Inclua no inventário as propostas dos itens 2.2 a 2.4: os relatórios (quais da v1 serão originais e quais reconstruídos), a estrutura de `docs/prompts/` e o plano de imagens do repositório.
- **Pare e espere a minha aprovação.**

**Passo 2 — Aplicar o que eu aprovar**, nesta ordem: primeiro organize os arquivos (2.1), depois crie as estruturas novas (2.2 a 2.4) e, por último, revise todos os textos já na versão final (2.5).

#### 2.1 Organização dos arquivos e regras gerais
- **Linguagem:** simples, de frases curtas. Explique cada termo técnico na primeira vez que ele aparecer, ou num glossário curto.
- **Sem repetição:** um propósito por arquivo. Em vez de repetir uma informação, use um link.
- **Processo fora da documentação principal:** relatórios datados, estado do git e números que mudam a cada etapa saem dos documentos principais. O que for histórico útil vai para `docs/relatorios/` (item 2.2).
- **Não perca conteúdo que a apresentação usa:**
  - regras e requisitos;
  - modelagem UML e decisões de projeto (DP01–DP11);
  - critérios de aceite;
  - roteiro da apresentação.

  Pode reorganizar e simplificar a linguagem, mas sem mudar o conteúdo técnico.
- **Não mexa em:**
  - código: `src/`, `testes/` e `CMakeLists.txt`, incluindo os comentários e os textos que aparecem no jogo;
  - `recursos/recursos.qrc`;
  - regras do `CLAUDE.md` (só os caminhos e a revisão de texto do item 2.5);
  - `.mcp.json`;
  - `.gitignore` e `.gitattributes` (só ajustes de caminho);
  - `dados/cartas.txt`, `dados/herois.txt` e as imagens de `recursos/arte/`. O `dados/FORMATO.md` é texto e entra na revisão;
  - `docs/uml/`: o `.asta`, o script e os PNGs. A única exceção é o comentário de cabeçalho do script, que cita caminhos.
- Os `.gitkeep` de pastas que já têm arquivos podem sair.
- **Atualize toda referência a arquivo movido:**
  - links do README e dos documentos;
  - a tabela "Fontes da verdade" do `CLAUDE.md`;
  - o cabeçalho do `gerar_uml_astah.js`;
  - os links `arquivo:linha` do roteiro;
  - os caminhos citados neste prompt.
- **Corrija de passagem as contradições já conhecidas:**
  - o roteiro e o checklist falam em 142 verificações, mas hoje são 143;
  - o STATUS diz que há commits sem push e arquivos sem commit, o que já foi resolvido;
  - o checklist marca como pendente gerar de novo os diagramas no Astah, o que já foi feito no commit `bf10d89`.

#### 2.2 Relatórios do desenvolvimento (`docs/relatorios/`)

Crie a subpasta `docs/relatorios/` com um relatório por etapa do desenvolvimento e um `LEIAME.md` de índice. O índice tem uma linha por etapa: data, resumo em uma linha e commit.

- **Etapas já concluídas da v1** (as etapas 1 a 4 do `01_desenvolvimento_v1.md`):
  - se os relatórios originais estiverem disponíveis (no histórico das sessões anteriores do Claude Code neste projeto, ou se eu colar), use-os;
  - se não estiverem, reconstrua cada um a partir do `git log` e dos diffs, da seção 7.1 da UML, do STATUS e do CHECKLIST, e avise no topo do arquivo que é uma reconstrução.
- **Etapas deste pedido (0 a F):** cada relatório é salvo ao fim da etapa, como diz a "Forma de trabalhar".
- **Um só modelo para todos os relatórios:** o da "Forma de trabalhar", com o commit real no lugar da mensagem sugerida.
- **Nomes que mostrem a ordem**, por exemplo `v1_etapa1_modelo.md` e `v1_1_etapa0_reestruturacao.md`.
- **O conteúdo datado do `STATUS_E_ROADMAP.md`** (os testes de um dia, os achados, as medições de equilíbrio) é histórico. Proponha no inventário se ele vira relatório aqui.

#### 2.3 Prompts em subpastas

Hoje os prompts de desenvolvimento ficam soltos em `docs/prompts/`; só os de imagem já estão em `imagem/`. Organize todos em subpastas por tipo:
- `desenvolvimento/`: os prompts usados no desenvolvimento (o `01_desenvolvimento_v1.md` e este) e os de desenvolvimentos futuros;
- `imagem/`: os prompts para gerar as imagens (veja o item 2.4);
- outras subpastas no mesmo estilo, se houver conteúdo para elas (por exemplo, documentação ou apresentação). Não crie pasta vazia.

Coloque em `docs/prompts/` um `LEIAME.md` curto, como índice: o que tem em cada subpasta e em que ordem os prompts foram usados.

Mova este prompt para `desenvolvimento/` e corrija a linha "Como usar" do topo e todas as referências a ele.

#### 2.4 Imagens do repositório

Objetivo: imagens que ajudem o iniciante a entender o projeto sem precisar rodar o jogo. No inventário, proponha quais imagens entram e onde aparecem. Por exemplo:
- uma capa (banner) e um logo do MITOMAGIA no topo do README;
- capturas das telas principais: menu, seleção de herói, mulligan, partida, resultado e histórico;
- os diagramas UML já exportados (`docs/uml/diagramas/`) no README e na documentação da arquitetura;
- algumas cartas e heróis com a arte final (Etapa E), se fizer sentido.

Regras:
- **Você não baixa nem gera imagens.**
  - As imagens feitas por IA (capa, logo e a arte das 20 cartas e dos 9 heróis) já têm prompts prontos em `docs/prompts/imagem/` (veja abaixo). Eu gero as imagens.
  - Para as capturas de tela, me passe uma lista com a tela, o momento da partida, o nome do arquivo e a pasta. Use `--semente 251`, para que as capturas possam ser refeitas. Eu tiro as capturas.
- **Uma pasta só para as imagens da documentação** (por exemplo, `docs/imagens/`), separada da arte do jogo em `recursos/arte/`, que vai embutida no executável.
- **Nada de imagem quebrada:** o README só aponta para imagens que já existem. As que faltarem ficam listadas no relatório e entram nas Etapas E ou F, quando eu entregar.
- Prefira PNGs leves.

Prompts de imagem (`docs/prompts/imagem/`):
- **Já existem:** `docs/prompts/imagem/arte_do_jogo_gemini.md` traz os prompts das 20 cartas, dos 9 heróis, da capa e do logo, com um estilo único, feitos para o Google Gemini (Nano Banana 2). Eu já estou gerando as imagens com eles.
- **Não reescreva.** Confira só se os nomes de arquivo e as pastas batem com o `recursos/arte/LEIAME.md` e com a pasta de imagens da documentação que você definir. Ajuste apenas esses caminhos.
- **Cartas:** o Gemini não gera 2:1 exato. Eu peço 16:9, e o corte para 2:1 fica para a Etapa E.

#### 2.5 Revisão, conferência e correção de todos os textos

Faça este item por último, depois de mover, juntar e criar os arquivos, para revisar a versão final.

**Escopo:** todos os documentos escritos que ficarem no repositório:
- os `.md` da raiz, de `docs/`, de `dados/` e de `recursos/`;
- os LEIAMEs e o `CREDITOS.md`;
- o texto do `CLAUDE.md` (as regras dele continuam as mesmas).

Os prompts de `docs/prompts/` são o registro do que foi pedido: corrija neles só caminhos e links, sem reescrever o conteúdo.

1. **Revisão de texto:**
   - ortografia, acentuação, concordância e pontuação;
   - termos padronizados em todos os arquivos: "Dracma" e "Dracmas"; "Titã" no texto e `Tita` só como identificador; nomes dos heróis com acento, iguais ao `dados/herois.txt`;
   - formatação Markdown consistente: títulos, listas, tabelas e blocos de código.
2. **Conferência com o código e os dados:** toda afirmação de fato tem de bater com o que existe:
   - nomes de classes, métodos e arquivos;
   - números (vida, custos, limites, contagem de testes);
   - comandos de compilação;
   - estrutura de pastas e links.

   Para fatos da implementação, a fonte da verdade é o código e `dados/`. Se a UML e o código divergirem em algo que não está registrado na seção 7.1, isso é um desvio: liste no relatório e pergunte, sem corrigir por conta própria.
3. **Correção:** corrija o texto, nunca o código. Identificadores, comandos e caminhos ficam exatamente como no código.
   - **Atenção às seções 5.3 e 6 do `DOCUMENTO_DE_PROJETO.md`:** os valores dessas tabelas (9 personagens e 20 cartas) estão repetidos em `dados/*.txt` e nos testes (`testes/DadosDeTeste.cpp`), e os três lugares precisam continuar iguais. Na revisão, não altere nomes, números nem frases dessas tabelas; se encontrar um erro, liste e pergunte. Só a Etapa B muda esses números, e nos três lugares ao mesmo tempo.
4. **No relatório da Etapa 0:**
   - as correções feitas, por arquivo;
   - as divergências que precisam de decisão minha.

**Passo 3 — Verificar**
- Rode uma checagem de que todos os links relativos dos `.md` apontam para arquivos que existem.
- **O código está intacto:** `git status` e `git diff --name-only` só podem mostrar `.md`, arquivos movidos ou apagados que foram aprovados no inventário e o cabeçalho do `gerar_uml_astah.js`. Nenhum arquivo de `src/`, `testes/`, `CMakeLists.txt`, `dados/*.txt` ou `recursos/recursos.qrc` pode aparecer. Se aparecer, desfaça antes de seguir.
- Compile e rode os testes pelo `qtcreator`: 0 avisos e o mesmo resultado de antes (143 verificações, 0 falhas).
- Releia o README como o leitor-alvo e confira as 6 perguntas do resultado esperado.

**Relatório da Etapa 0:**
- a árvore final do repositório, incluindo as subpastas de `docs/prompts/`;
- o que saiu, o que foi juntado e o que mudou;
- a lista dos caminhos novos que valem nas próximas etapas;
- as imagens que preciso produzir: quais prompts usar e quais capturas tirar, com nome e pasta de cada uma;
- os relatórios criados em `docs/relatorios/`, dizendo quais são originais e quais foram reconstruídos;
- as correções de texto por arquivo e as divergências que precisam de decisão minha;
- a confirmação de que o código ficou intacto: a saída do `git diff --name-only`, com build e testes iguais aos de antes.

### Etapa A — Os 7 achados

**1. Os 7 achados** (vieram da seção 3 do STATUS de 29/11, hoje em `docs/relatorios/v1_0_extra_testes_e_equilibrio.md`)
1. **Dano causado (tela de resultado):** contar só o dano efetivo, ou seja, o que reduziu escudo e vida do alvo. Não entra o dano anulado pela Proteção nem o que passou da vida restante. Hoje soma o valor nominal: `Efeito.cpp` chama `registrarDanoCausado(valor)`, e os ataques estão em `Criatura.cpp` e `Partida.cpp`. Uma saída possível é `receberDano` devolver o dano efetivo; decida e registre na UML.
2. **Diálogo "Desistir?"** (`TelaPartida.cpp`, `QMessageBox::question`): botões em português, por exemplo "Desistir" e "Continuar jogando".
3. **Textos do log:**
   - singular e plural de Dracma ("1 Dracma", "2 Dracmas"), também no texto do efeito em `Efeito.cpp`;
   - a morte de criatura sem marca de gênero (`Partida.cpp`, "é destruída");
   - ataques dizendo de quem é cada criatura, por exemplo "Hoplita Estagiário (Zeus) ataca Hoplita Estagiário (Jasão)".
4. **Deck refeito:** registrar no log quando o descarte volta a ser deck (`Jogador.cpp`, `transferirTudoPara` + `embaralhar`). O `Jogador` não conhece o log; escolha a mudança mínima (por exemplo, `comprarCarta` informa que refez o deck e a `Partida` registra) e anote na UML.
5. **Cor da classe Titã** (`Estilo.cpp`, `COR_TITA`): hoje se confunde com a borda verde de "pode jogar". Troque por uma cor que não seja verde, como bronze ou terra, com contraste no tema escuro e diferente das outras três.
6. **"Renda 1 (base 0)"** (`TelaPartida.cpp`, perto da linha 874): não mostrar a base enquanto ela não tem significado, isto é, antes do primeiro turno do jogador.
7. **Layout:** o centro da tela não pode mudar de altura quando a mensagem do turno ocupa duas linhas. Use altura fixa ou reserve espaço para duas linhas.

**2. Testes:** testes novos para o que for regra do modelo (achados 1, 3 e 4).

### Etapa B — Equilíbrio das classes

**Problema:** pelas medições de 29/11 (seção 3 do STATUS antes da Etapa 0, hoje em `docs/relatorios/v1_0_extra_testes_e_equilibrio.md`), o Titã é forte demais e o Semideus é fraco.

**1. Meça antes de mudar.**
- Use uma simulação temporária, fora do código entregue: numa pasta ignorada pelo git, mas com as mesmas restrições de C++.
- Alterne quem começa a partida.
- Rode pelo menos 3 mil partidas por confronto, em dois cenários:
  - (a) **IA contra IA**, com a mesma estratégia dos dois lados: mede a força de cada classe;
  - (b) **humano com estratégia contra a IA**: é a matriz das medições de 29/11.

**2. Ajuste só os dados** (`dados/herois.txt` e `dados/cartas.txt`), sem mudar código e com poucos números por vez. Comece pelo que as medições de 29/11 sugeriram (Titã com 35 de vida, Semideus com 22) e repita a medição.

**3. Critério de aceite**
- No cenário (a), cada classe vence entre 40% e 60% contra cada uma das outras (o confronto de uma classe contra ela mesma não conta).
- No cenário (b), a diferença entre a melhor e a pior linha da matriz cai pelo menos pela metade.
- Se não der só com dados, pare e me traga as opções.

**4. Mantenha tudo sincronizado:**
- as seções 5.3 e 6 do `DOCUMENTO_DE_PROJETO.md`;
- os dados esperados nos testes que conferem os 9 personagens e as 20 cartas;
- o README e a UML, se citarem os números;
- o item 1 da seção 11 do Documento (revisar o catálogo de cartas): feche-o com a justificativa.

**5. Registre** as matrizes de antes e de depois e o que mudou no relatório da Etapa B. No documento de status ou roadmap definido na Etapa 0, deixe só o resultado final.

**6. Refaça a demo do roteiro com `--semente 251`** pelo modelo, sem interface, seguindo os mesmos passos da seção 2 do `ROTEIRO_APRESENTACAO.md`. Se algo mudar (herói da IA, mão inicial, compras ou jogadas da IA), atualize as tabelas e os passos do roteiro. Se a demo deixar de mostrar algum conceito (Provocar, gatilho, poder etc.), proponha outra semente.

### Etapa C — Backlog autorizado: Tela de Regras e Opções completa

**1. Tela de Regras ("Como jogar")**
- É uma nova tela no `QStackedWidget`, aberta por um botão "Regras" no menu e com botão de voltar.
- O texto é fixo, tirado do Documento de Projeto:
  - objetivo do jogo;
  - Dracmas, renda e estoque;
  - turno e relógio;
  - mulligan e combate;
  - palavras-chave e gatilhos;
  - as 3 classes.
- Texto curto, no tom cômico, legível em 1366×768. Nenhuma regra nova; o texto vem do Documento de Projeto.

**2. Opção de ligar/desligar o timer**
- A `Opcoes` ganha um atributo novo, gravado em `opcoes.txt`. O padrão é ligado, e um `opcoes.txt` antigo, sem a chave, continua funcionando.
- A aba Opções da partida ganha um controle para ligar e desligar.
- Com o timer desligado, nenhum turno tem limite de tempo: o humano encerra pelo botão, e a IA segue com a pausa normal.

**3. Testes e documentação**
- Testes de persistência da opção nova, incluindo arquivo antigo sem a chave.
- Atualize:
  - a UML: `TelaRegras` na seção 6 e `Opcoes` na seção 3.4;
  - o `gerar_uml_astah.js`;
  - o Documento: backlog com status "Implementada" e a seção 7, se ela listar as telas;
  - o README.

### Etapa D — Pacote de reserva para a apresentação

- Gere uma pasta com o `mitomagia.exe` pronto para rodar num Windows sem Qt, contendo:
  - as dependências do Qt (via `windeployqt` ou `qt_generate_deploy_app_script` do CMake);
  - a pasta `dados/` ao lado do executável;
  - um LEIAME curto explicando como rodar com `--semente 251`. O texto dele fica versionado no repositório, e o script o copia para o pacote.
- Não adivinhe caminhos do Qt: use o kit do Qt Creator e, se precisar do caminho do `windeployqt` ou do CMake, pergunte.
- O pacote não entra no git (ajuste o `.gitignore`). Deixe um script ou alvo do CMake que gere o pacote de novo.
- **Teste:** abra o `.exe` da pasta gerada fora do Qt Creator.

### Etapa E — Arte e imagens do repositório (quando eu avisar que as imagens estão nas pastas)

As imagens serão **geradas por mim no Google Gemini (Nano Banana 2)**, a partir dos prompts de `docs/prompts/imagem/`. As cartas vêm em 16:9 e precisam do corte para 2:1. As capturas de tela também sou eu que tiro. **Você não baixa nem gera imagens.**

1. Atualize as regras de arte para refletir isso, sem mudar o resto:
   - a seção de regras do `recursos/arte/LEIAME.md`;
   - a linha "Arte" dos créditos no `README.md`;
   - a coluna de origem e licença do `recursos/arte/CREDITOS.md`, com a ferramenta e a data;
   - o texto do RNF07 no `DOCUMENTO_DE_PROJETO.md`, só depois que eu confirmar a autorização do professor (eu passo a data e a forma);
   - a linha do RNF07 e o critério 3 do `CHECKLIST_V1.md`: arte gerada por IA, com essa autorização registrada.
2. Confira cada arquivo contra o `recursos/arte/LEIAME.md`:
   - nome exato, com acentos;
   - formato PNG;
   - proporção 2:1 nas cartas e quadrada nos heróis;
   - menos de 200 KB.

   As cartas vão chegar em 16:9 e os arquivos do Gemini são grandes, então o ajuste vale para todas:
   - prepare um script que corte a partir do centro (cartas para 2:1) e reduza o tamanho (cartas 400×200, heróis 256×256);
   - use o que já estiver instalado (por exemplo, Python com Pillow ou PowerShell) e pergunte antes de instalar qualquer coisa;
   - guarde os originais numa pasta ignorada pelo git;
   - mostre o resultado de uma carta e de um herói e espere minha aprovação antes de aplicar em todas.
3. Confira se cada imagem tem sua linha em `recursos/arte/CREDITOS.md` (autor, ferramenta, data) e me liste as que faltarem.
4. Rode o CMake de novo, compile e confirme que as imagens carregam. Liste as que continuam com placeholder.
5. Coloque no README e na documentação as imagens da documentação que eu entregar (capa, logo, capturas), conforme o plano aprovado na Etapa 0. Confira que nenhuma referência está quebrada.

### Etapa F — Fechamento e congelamento

**1. Revisão:** use a skill `engineering:code-review` em tudo o que mudou nas etapas A a E: restrições do RNF04, ownership (DP01) e interface sem regras (DP11).

**2. Regressão**
- Build pelo `qtcreator` com 0 erros e 0 avisos.
- `mitomagia_testes` com 0 falhas.
- Uma simulação longa de partidas sem nenhuma violação, como a de 29/11.

**3. Documentos finais coerentes com o código** (com os nomes definidos na Etapa 0)
- `CHECKLIST_V1.md`: incluindo o critério da arte.
- `STATUS_E_ROADMAP.md`: estado novo, itens da v1.1 concluídos e o código declarado congelado.
- `ROTEIRO_APRESENTACAO.md`:
  - número de testes;
  - links `arquivo:linha` que mudaram de lugar;
  - demo com a semente 251;
  - perguntas prováveis sobre o que entrou (dano efetivo, Tela de Regras, opção do timer).
- `README.md`.
- `MODELAGEM_UML.md`: seção 7.1 com os desvios novos.
- A lista dos diagramas do Astah que preciso gerar de novo.

**4. Revisão final de todos os textos**
- Repita a revisão, a conferência e a correção do item 2.5 da Etapa 0 em todos os `.md` do repositório, inclusive nos criados depois dela: relatórios, LEIAMEs novos, o texto do LEIAME do pacote, `CREDITOS.md` e roteiro.
- Nessa revisão final, o código continua intocado: só arquivos de texto mudam. Confirme com `git diff --name-only` e rode de novo o build e os testes.

## Fora de escopo

- Qualquer item do backlog além dos dois da Etapa C (IA com níveis, Armadilha etc.).
- Mudança de regra de jogo, exceto os números de equilíbrio da Etapa B.
- Os recursos proibidos pelo RNF04, inclusive na simulação temporária, e lambdas em `connect`.
- Baixar ou gerar imagens.
- Mexer nos `static_cast`: estou confirmando com o professor. **Só se eu avisar que ele não aceita**, antes da Etapa F:
  - troque as conversões de `size()` por uma variável `int` com o tamanho (`int total = cartas.size();` e o laço compara com `total`), ou pelo `quantidade()` que a classe já tiver;
  - troque as 3 conversões de medidas do Qt em `WidgetCarta.cpp` por variável `int`;
  - mantenha 0 avisos e rode os testes.
- Commit sem a minha aprovação e qualquer push.

## Critério de aceite (ao fim da Etapa F)

- O README responde às 6 perguntas da Etapa 0 para um iniciante, e nenhum link dos `.md` está quebrado.
- Todos os textos revisados e conferidos com o código, sem erro de ortografia nem informação divergente. As revisões das Etapas 0 e F não alteraram nenhum arquivo de código.
- Os prompts estão em subpastas de `docs/prompts/`, com o índice, e as imagens que eu entregar aparecem no README sem nenhuma imagem quebrada.
- `docs/relatorios/` tem um relatório para cada etapa (as 4 da v1 e as etapas 0 a F) e o índice atualizado.
- 0 erros e 0 avisos no kit Qt 6.12.1 MinGW 64-bit, conferidos pelo `qtcreator`, e `mitomagia_testes` com 0 falhas.
- Os 7 achados corrigidos e conferíveis na interface.
- Equilíbrio dentro do critério da Etapa B, com as matrizes no relatório da Etapa B.
- Tela de Regras e opção do timer funcionando, e a opção persistida.
- O pacote de reserva roda fora do Qt Creator.
- A demo do roteiro com `--semente 251` bate com o jogo.
- Nenhuma contradição entre documentos e código: número de testes, roteiro, UML e checklist.

## Liberdade de abordagem

Você decide a implementação dentro da UML e do `CLAUDE.md`. Quando houver mais de uma solução razoável (por exemplo, como devolver o dano efetivo), escolha a mais simples, registre na seção 7.1 da UML e cite no relatório.

Se o prazo apertar:
- 0, A, B e F são obrigatórias;
- D vem antes de C;
- E depende das minhas imagens.

Avise assim que perceber que algo não cabe até quarta.

**Comece confirmando a conexão com o `qtcreator`. Depois leia os documentos e faça o Passo 1 da Etapa 0: me apresente o inventário antes de alterar qualquer arquivo.**
