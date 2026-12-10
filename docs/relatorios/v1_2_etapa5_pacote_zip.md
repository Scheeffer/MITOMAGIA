# v1.2 · Etapa 5 — Pacote portátil zipado

| | |
| --- | --- |
| Data | 10/12/2026 |
| Prompt | [03_acabamento_v1_2.md](../prompts/desenvolvimento/03_acabamento_v1_2.md), Etapa 5 |
| Situação | Aprovada pelo autor em 10/12/2026. Falta o teste num PC sem o Qt (seção 3) |

## 1. Objetivo

Um arquivo só, `MITOMAGIA_v1.2_windows.zip`: a pessoa extrai, dá dois cliques em `MITOMAGIA.exe` e joga, num Windows sem o Qt.

## 2. O que foi feito

### 2.1 Alvo `pacote` ([`CMakeLists.txt`](../../CMakeLists.txt))

- **Gera dois itens na pasta de build**, com a versão vinda do `project()`:
  - a pasta `MITOMAGIA_v1.2/`;
  - o `MITOMAGIA_v1.2_windows.zip`, feito com `cmake -E tar --format=zip`. Dentro dele há uma pasta só, então a extração não espalha arquivos.
- **Só existe no Release.** Em outra configuração, o alvo para com a mensagem:

  ```
  [pacote] So existe na configuracao Release; esta e a 'Debug'.
  [pacote] No Qt Creator: troque para Release, rode o CMake e compile o alvo pacote.
  ```

- **Licenças das fontes:** a pasta `licencas/` leva os textos da SIL OFL da Cinzel e da Nunito. A licença pede que eles acompanhem as fontes (pendência da Etapa 2).
- **`.gitignore`:** `MITOMAGIA_v*/` e `MITOMAGIA_v*.zip`.

### 2.2 Tamanho e conteúdo

| | Antes | Agora |
| --- | --- | --- |
| Pasta | 50,9 MB | **47,4 MB** |
| Zip | não existia | **24,5 MB** |

O que o `windeployqt` copia agora:

| Onde | Arquivo | Para que serve |
| --- | --- | --- |
| raiz | `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll` | o Qt usado pelo jogo |
| raiz | `libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll` | o compilador (MinGW) |
| `platforms/` | `qwindows.dll` | abrir janelas no Windows |
| `styles/` | `qmodernwindowsstyle.dll` | aparência dos controles |
| `imageformats/` | `qico.dll`, `qjpeg.dll` | o ícone da janela e os dois fundos |

**O que saiu:** `Qt6Network.dll`, `Qt6Svg.dll` e as pastas `tls/`, `networkinformation/`, `generic/` e `iconengines/`, além dos leitores de SVG e GIF.

**Por que tenho certeza de que não são usados:**
- listei as DLLs que cada arquivo importa: só os plugins removidos dependiam da rede e do SVG;
- o jogo só abre PNG, JPG e ICO;
- com o pacote novo aberto, as telas são iguais às do antigo.

### 2.3 Pasta sem permissão de gravação

**Como era**, testado com o pacote anterior numa pasta protegida:
- mudar uma opção falhava **em silêncio**;
- o histórico só avisava no fim da partida, quando ela já estava perdida, e repetia o aviso em todas;
- a mensagem era "Não foi possível gravar historico.txt.", sem dizer o que fazer.

**Como ficou:** o jogo confere ao abrir e avisa **uma vez por execução**, antes de qualquer partida:

> O jogo não consegue gravar nesta pasta:
> (caminho da pasta)
>
> Você pode jogar, mas o histórico de partidas e as opções não serão salvos.
>
> Para salvar, feche o jogo e mova a pasta dele para um lugar seu, como Documentos ou a Área de Trabalho.

**No código:**
- [`Historico::podeGravar`](../../src/persistencia/Historico.h) abre o `historico.txt` para acrescentar no fim, o que não apaga nada, e devolve se conseguiu.
- [`JanelaPrincipal`](../../src/interface/JanelaPrincipal.cpp) chama `podeGravar` ao abrir. Se uma gravação falhar depois (por exemplo, um pendrive retirado), usa o mesmo aviso, que também só aparece uma vez.
- A regra de sempre continua: erro de arquivo com `is_open()` e `bool`, sem exceções. A persistência não conhece a interface: devolve `false`, e quem avisa é a janela.

**Efeito colateral:** na primeira vez que o jogo abre, o `historico.txt` é criado vazio.

### 2.4 `pacote/LEIAME.txt`

Reescrito para quem vai jogar: extrair e abrir, o aviso "O Windows protegeu o computador", onde ficam o histórico e as opções, o que fazer se não der para gravar ou se o jogo não abrir, o `.bat` da apresentação e os créditos.

O nome do repositório no GitHub continua nele. Se o repositório for privado, quem baixar o zip não consegue abrir o link.

## 3. Como testar

**Gerar o zip no Qt Creator:**
1. Troque para a configuração **Release** e rode o CMake.
2. Na árvore do projeto, botão direito no alvo **pacote** → **Compilar**.
3. O zip aparece em `C:\build\MITOMAGIA-Release\MITOMAGIA_v1.2_windows.zip`. Ele já está lá, gerado com o código desta etapa.

**Lista para testar num PC sem o Qt** (ou no Windows Sandbox):
- [ ] Copiar só o `.zip` e extrair (botão direito → Extrair Tudo) numa pasta com acento, como `Área de Trabalho`.
- [ ] Abrir o `MITOMAGIA.exe`. Se vier o aviso do Windows: **Mais informações → Executar assim mesmo**.
- [ ] Jogar uma partida inteira.
- [ ] Conferir se o `historico.txt` ganhou uma linha.
- [ ] Fechar, mover a pasta, abrir de novo e ver a partida em Histórico.
- [ ] Abrir pelo `demo_semente_14174.bat` e escolher o Zeus: a IA deve ser o Hércules.
- [ ] Copiar a pasta para `C:\Arquivos de Programas` e abrir: o aviso de gravação deve aparecer uma vez.

Esse teste num computador sem o Qt é o único que não consigo fazer daqui. Vale fazê-lo antes da apresentação, no computador da sala ou no Sandbox.

## 4. Build e testes

| Configuração | Build | Testes |
| --- | --- | --- |
| Debug (Debug2) | 0 erros, 0 avisos | 218 verificações, 0 falhas |
| Release | 0 erros, 0 avisos | 218 verificações, 0 falhas |

**3 verificações novas** em `TestesPersistencia.cpp`: `podeGravar()` não apaga as partidas gravadas; sem poder gravar, `podeGravar()` e `salvar()` devolvem `false` no histórico, e `salvar()` também nas opções.

**"Windows sem Qt", neste computador.** Extraí o zip pelo próprio Windows (o mesmo que "Extrair Tudo") e abri assim:

```powershell
$env:PATH = "C:\Windows;C:\Windows\System32"
Start-Process "C:\build\teste_etapa5\Área de jogos\MITOMAGIA_v1.2\MITOMAGIA.exe"
(Get-Process MITOMAGIA).Modules | Where-Object FileName -notlike "C:\Windows\*"
```

| Teste | Resultado |
| --- | --- |
| DLLs carregadas | Todas da pasta extraída ou do Windows; nenhuma do Qt instalado |
| Partida inteira, até a derrota (16 turnos) | Terminou normalmente e gravou a linha no `historico.txt` |
| Mover a pasta e abrir pelo `.bat` | Abriu com `--semente 14174`, e o Histórico mostrou a partida anterior |
| Pasta protegida | Aviso ao abrir; depois de mudar uma opção e terminar uma partida, nenhum aviso repetido |

A pasta protegida foi simulada negando a gravação numa pasta comum, para não precisar de administrador. O efeito para o jogo é o mesmo de "Arquivos de Programas".

**Revisão de código** (`engineering:code-review`): nada crítico e nenhum recurso proibido. Achados pequenos, que não corrigi por estarem fora do escopo:

| Achado | Situação |
| --- | --- |
| A tela de Histórico mostra "1 partidas" quando há uma só | Antigo, em [`TelaHistorico.cpp`](../../src/interface/TelaHistorico.cpp) |
| As setas do campo de pausa, na aba Opções, quase não aparecem no fundo escuro | Antigo; igual no pacote anterior |
| Se o disco encher no meio da gravação, `salvar()` ainda devolve `true` | Antigo e raro; os arquivos têm poucos bytes |

## 5. Desvios da UML e pendências

### Desvios da UML (para a Etapa 6)

| Classe | Membro | Assinatura exata | Tipo | Motivo |
| --- | --- | --- | --- | --- |
| Historico | `podeGravar` | `+podeGravar(caminho: string): bool {query}` | novo | Saber antes da primeira partida se a pasta permite gravar |
| JanelaPrincipal | `conferirGravacao` | `+conferirGravacao(): void` | novo | Chamado pelo `main.cpp` ao abrir o jogo |
| JanelaPrincipal | `avisarSemGravacao` | `-avisarSemGravacao(): void` | novo | Um aviso só para todas as falhas de gravação |
| JanelaPrincipal | `avisouSemGravacao` | `-avisouSemGravacao: bool` | novo | Não repetir o aviso na mesma execução |

### Links do roteiro que ficaram desatualizados

| Link no roteiro | Agora está em |
| --- | --- |
| `JanelaPrincipal.cpp:201` (`liberarPartida`, em Ownership) | linha 226 |

### Pendências

1. **README, seção 4.6 (Etapa 6):** ainda descreve a pasta `MITOMAGIA_pacote` e o `.bat` antigo.
2. **Pasta antiga:** `C:\build\MITOMAGIA-Release\MITOMAGIA_pacote` não é mais gerada. Pode apagá-la, para não levar o pacote errado no pendrive.
3. **Testar num PC sem o Qt** (lista da seção 3).
4. **Da Etapa 4, resolvido aqui:** o branch entrou no `main`, e o índice, o relatório e o `STATUS_E_ROADMAP.md` dizem isso.

## 6. Commit sugerido

```
Etapa 5 da v1.2: pacote portátil zipado e aviso de pasta sem gravação

- Alvo pacote só no Release: gera MITOMAGIA_v1.2/ e MITOMAGIA_v1.2_windows.zip,
  com a versão do project(), as licenças das fontes e sem as partes do Qt que o
  jogo não usa (47,4 MB; zip de 24,5 MB)
- O jogo confere ao abrir se a pasta permite gravar e avisa uma vez, com a
  solução (Historico::podeGravar e JanelaPrincipal::conferirGravacao)
- pacote/LEIAME.txt reescrito para quem vai jogar
- 3 verificações novas (218 no total)
```
