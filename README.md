# Pinglu

<br>

Repositório para a aula de Compiladores

Jeann Garçoni Alves <br>
Vitor Henrique Pereira Araujo <br>
Mateus Amaro da Silva <br>
Tiago Gabriel da Silva Cruz <br>
Vinicius Alves da Santana <br>
Daniel Ferreira Lopes

## O que o sistema faz

O programa `pinglu` recebe um **padrão** escrito na notação de padrões do Pinglu
e uma ou mais **cadeias**, e responde, para cada cadeia, se ela é aceita. Numa
execução só, cada etapa consome a saída real da anterior:

1. lê o padrão e monta a árvore reduzida ao núcleo (`|`, concatenação e `*`);
2. constrói o AFN pela construção de Thompson;
3. determiniza o AFN pela construção de subconjuntos;
4. minimiza o AFD por refinamento de partições;
5. responde cada cadeia com as três máquinas. A resposta é a do mínimo, e as
   outras duas servem para o sistema se conferir a cada execução.

Para cada padrão, o programa imprime o número de estados do AFN, do AFD e do
AFD mínimo. Um padrão malformado é recusado com a posição do erro. Uma cadeia
com símbolo fora do alfabeto do padrão é recusada com um aviso que diz qual
símbolo e em que posição. Nenhuma biblioteca de expressões regulares nem gerador
de analisadores é usada: o reconhecimento sai das máquinas construídas aqui.

## Como executar

Compile o programa (gera `build/pinglu`, ou `build/pinglu.exe` no Windows). O
mesmo comando funciona em Linux, macOS e Windows (cmd ou PowerShell):

```
python3 scripts/compilar.py pinglu
```

No Windows, o Python costuma se chamar `python` (ou `py`) em vez de `python3`.
Quem tem `make` e um shell POSIX pode usar `make pinglu`, que faz o mesmo.

Execute com o padrão e as cadeias como argumentos. Use aspas no padrão, porque
`|`, `*` e os parênteses têm significado para o shell. A cadeia vazia é o
argumento vazio, `""`.

```
./build/pinglu "<padrao>" <cadeia> [<cadeia> ...]
```

No Windows, o programa é `build\pinglu.exe` (no PowerShell, `.\build\pinglu.exe`).

### Exemplo completo

Padrão `(a|b)*c`, cadeias `ababac`, `abab` e `abdc`:

```
./build/pinglu "(a|b)*c" ababac abab abdc
```

Saída:

```
padrao:   (a|b)*c
alfabeto: { a, b, c }
AFN (Thompson):     10 estados, 12 transicoes (9 vazias)
AFD (subconjuntos): 5 estados
AFD minimo:         3 estados (rodadas 2 -> 3 -> 3)
(as contagens do AFD e do minimo incluem o estado de erro quando ele e alcancavel; a do AFN nao)

cadeia "ababac": aceita (AFN, AFD e minimo concordam)
cadeia "abab": recusada (AFN, AFD e minimo concordam)
cadeia "abdc": recusada (AFN, AFD e minimo concordam)
  aviso: simbolo 'd' fora do alfabeto do padrao { a, b, c } (posicao 2)
    "abdc"
       ^
```

Um padrão malformado é recusado com o cursor sob a posição do erro (contada a
partir de zero):

```
./build/pinglu "(a|b*c" ababac
```

```
erro no padrao:
  (a|b*c
        ^ falta o fecha-parenteses do grupo (posicao 6)
```

Código de saída do programa:

| Código | Significado                                                                             |
| -----: | --------------------------------------------------------------------------------------- |
|      0 | o padrão foi lido e cada cadeia teve resposta (aceita ou recusada, inclusive com aviso) |
|      1 | o padrão foi recusado; a mensagem diz onde                                              |
|      2 | uso incorreto: faltou o padrão ou a cadeia                                              |
|      3 | defeito do sistema: as três máquinas discordaram (nunca deveria acontecer)              |

## Como rodar

Pré-requisitos: `g++` com suporte a C++20 e Python 3.9 ou superior, os dois no
`PATH` (testado com `g++` 13.3 no Linux, `g++` 16.2 do MSYS2 no Windows e Python
3.12). Para usar outro compilador, defina a variável de ambiente `CXX` (por
exemplo, `CXX=clang++`). `make` e shell POSIX não são necessários.

**Um único comando roda todos os testes** (módulos 02 a 06, inclusive as duas
partes da atividade dos módulos 4 e 5 e o sistema integrado):

```
python3 scripts/compilar.py verificar
```

Ele compila o que estiver desatualizado, roda tudo e sai com código diferente
de zero se qualquer caso divergir do esperado. Para rodar só uma parte:

```
python3 scripts/compilar.py regex         # só o analisador de expressões regulares (02)
python3 scripts/compilar.py afd           # só os autômatos finitos determinísticos feitos à mão (03)
python3 scripts/compilar.py afn           # só o AFN, a construção de Thompson e a bateria conferida à mão (04)
python3 scripts/compilar.py determinizar  # módulo 05: determinização, minimização, as três máquinas e a explosão
python3 scripts/compilar.py minimizar     # o mesmo que determinizar
python3 scripts/compilar.py sistema       # o sistema integrado ponta a ponta (06)
python3 scripts/compilar.py pinglu        # só compila o programa, build/pinglu
python3 scripts/compilar.py limpar        # apaga build/
```

Os mesmos alvos existem no `Makefile` (`make verificar`, `make regex`, ...)
para quem tem `make` e um shell POSIX. Os dois compilam as mesmas fontes com as
mesmas opções (`-std=c++20 -Wall -Wextra -Werror`) e rodam os mesmos passos.

A organização das pastas está em `docs/01_organizacao_repositorio.md`.

## Onde está cada parte

| Parte                                   | Interface                     | Implementação                                                             |
| --------------------------------------- | ----------------------------- | ------------------------------------------------------------------------- |
| Árvore sintática (ponto de partida)     | `include/02_regex_pinglu.h`   | `src/02_regex_pinglu.cpp`                                                 |
| Construção de Thompson                  | `include/04_afn.h`            | `src/04_afn.cpp` (`construirThompson`)                                    |
| Fecho vazio, movimento e simulação      | `include/04_afn.h`            | `src/04_afn.cpp` (`fechoVazio`, `mover`, `simular`)                       |
| Determinização (subconjuntos)           | `include/05_determinizacao.h` | `src/05_determinizacao.cpp` (`determinizar`)                              |
| Minimização (refinamento de partições)  | `include/05_minimizacao.h`    | `src/05_minimizacao.cpp` (`completar`, `estadosAlcancaveis`, `minimizar`) |
| Comparação das três máquinas            | `include/05_minimizacao.h`    | `src/05_minimizacao.cpp` (`todasAsCadeias`, `compararAsTres`)             |
| Sistema integrado (pipeline completo)   | `include/06_sistema.h`        | `src/06_sistema.cpp` (`executar`, `formatarExecucao`)                     |
| Programa (argumentos e código de saída) | —                             | `src/pinglu.cpp` (`main`)                                                 |

Os testes:

| O que                                                                                                     | Onde                                    |
| --------------------------------------------------------------------------------------------------------- | --------------------------------------- |
| Bateria conferida à mão (padrão, cadeia, veredito)                                                        | `exemplos/07_casos_afn.txt` (106 casos) |
| Testes de Thompson e da simulação (Parte 1)                                                               | `demos/04_demo.cpp`                     |
| Testes da determinização, da minimização, das três máquinas e da explosão (Parte 2)                       | `demos/05_demo.cpp`                     |
| Testes do sistema integrado: números da atividade, recusas com posição e a bateria pelo pipeline completo | `demos/06_demo.cpp`                     |
| O programa chamado como quem o usa (aceita o padrão da atividade, recusa um malformado)                   | `verificar` (dois últimos passos)       |
| Compilação e execução de todos os testes, sem depender do sistema operacional                             | `scripts/compilar.py`                   |

Decisões e medidas de cada módulo: `docs/04_construcao_thompson.md` e
`docs/05_determinizacao_minimizacao.md`.

## Conferências pedidas pela atividade

Saída de `verificar` (as contagens do AFD e do mínimo incluem o estado de
erro quando ele é alcançável; a do AFN não):

- `(a|b)*c`: AFN com **10 estados, 12 transições e 9 vazias**; aceita `ababac`
  e recusa `abab`. Os mesmos números saem do programa integrado (ver
  "Exemplo completo" acima) e são conferidos por `demos/06_demo.cpp`.
- `(a|b)*c` sobre {a, b, c}: AFN 10 → AFD **5** → mínimo **3** estados
  (contado o de erro); refinamento `2 -> 3 -> 3`.
- Todas as cadeias até o comprimento 4: **121 cadeias**, e as três máquinas
  aceitam **as mesmas 15**.

## O que a comparação das três máquinas prova, e o que não prova

`compararAsTres` (`src/05_minimizacao.cpp`) passa **todas** as cadeias até um
comprimento fixo (não uma amostra) pelo AFN, pelo AFD e pelo mínimo, e guarda
a primeira discordância **de cada salto**: AFN → AFD e AFD → mínimo. Comparar
só as pontas (AFN contra mínimo) esconderia dois erros que se cancelam, um em
cada etapa. As cadeias incluem um símbolo de fora do alfabeto do padrão, porque
as três máquinas também precisam concordar em recusá-lo.

**O que prova:**

- **Uma cadeia em que as máquinas discordam é defeito certo.** Basta uma: as
  três deveriam reconhecer a mesma linguagem, e o salto em que a discordância
  apareceu aponta a etapa errada (determinização ou minimização).
- **Entre o AFD e o mínimo, concordar até um comprimento certo é prova.** Dois
  AFDs completos com n₁ e n₂ estados que concordam em todas as cadeias até o
  comprimento n₁ + n₂ − 2 são equivalentes. Para `(a|b)*c` (AFD com 5 estados,
  mínimo com 3) são as **1093 cadeias até o comprimento 6**, e
  `demos/05_demo.cpp` as confere. Esse limite vale só para esse padrão: não é
  calculado para cada padrão que o programa recebe.

**O que não prova:**

- **Concordar em todas as cadeias testadas é evidência, e não prova**, entre o
  AFN e o AFD. Um defeito que só aparecesse em cadeias mais longas que o
  comprimento testado passaria. Nesse salto, a garantia vem do argumento da
  construção de subconjuntos (indução no comprimento da cadeia, em
  `docs/05_determinizacao_minimizacao.md`), e a comparação confere que o
  **código** segue o argumento.
- **A comparação não diz se as máquinas reconhecem a linguagem certa.** As três
  saem do mesmo AFN: se a leitura do padrão ou a construção de Thompson
  estivessem erradas, as três errariam juntas e concordariam. Quem confere isso
  é a **bateria conferida à mão** (`exemplos/07_casos_afn.txt`, 106 casos), cujos
  vereditos foram calculados no papel, sem rodar o programa, e que roda no AFN
  (`04_demo`), no AFD e no mínimo (`05_demo`) e pelo programa integrado
  (`06_demo`).
- **A comparação de cada execução vale só para as cadeias dessa execução.** O
  programa `pinglu` responde com as três máquinas e acusa discordância (código
  de saída 3), mas só nas cadeias que recebeu.

## O crescimento de estados

Padrão construído de propósito: a linguagem das cadeias sobre {a, b} cujo
**n-ésimo símbolo a partir do fim é `a`**, escrita como
`(a|b)*a(a|b)...(a|b)`, com n − 1 cópias de `(a|b)`. Contagens impressas por
`determinizar` (seção H):

|   n | AFN | AFD | mínimo |  2ⁿ |
| --: | --: | --: | -----: | --: |
|   1 |  10 |   3 |      2 |   2 |
|   2 |  16 |   5 |      4 |   4 |
|   3 |  22 |   9 |      8 |   8 |
|   4 |  28 |  17 |     16 |  16 |
|   5 |  34 |  33 |     32 |  32 |
|   6 |  40 |  65 |     64 |  64 |
|   7 |  46 | 129 |    128 | 128 |
|   8 |  52 | 257 |    256 | 256 |

O AFN cresce de 6 em 6 (6n + 4); o AFD dobra a cada n (2ⁿ + 1); o mínimo tem
exatamente 2ⁿ. Como o mínimo dobra junto com o AFD, a explosão é **exigência
da linguagem** (um AFD precisa lembrar os últimos n símbolos) e não
desperdício da construção de subconjuntos. O estado a mais do AFD é o inicial,
equivalente ao estado "só `b` nos últimos n símbolos"; a minimização o funde.
Não há estado de erro: toda cadeia pode ser prefixo de uma cadeia aceita.

**A execução foi feita antes da previsão de quantos estados seriam esperados no AFD.**
A atividade pede que o número de estados esperado no AFD seja escrito antes de rodar o padrão,
e comparado depois com o número impresso. O grupo não escreveu essa previsão
antes de gerar a tabela acima, e escrevê-la agora, com os números já à vista,
não seria uma previsão. A explicação dos números (2ⁿ + 1 no AFD, 2ⁿ no mínimo)
foi feita depois da execução.

## O que ainda não funciona

Medido em 28/11/2026, no Windows 11 com `g++` 16.2 (MSYS2), sem otimização.

**O sistema:**

- **Vários `+` seguidos fazem o padrão crescer exponencialmente.** A redução
  `x+` → `x x*` copia a subárvore de `x` (decisão do módulo 02: compartilhar a
  subárvore faria do resultado um grafo, e a construção de Thompson passaria
  duas vezes pelos mesmos estados). Cada `+` aplicado a um `+` dobra a cópia:
  `a` seguido de k sinais `+` vira uma árvore de 3·2ᵏ − 2 nós. Medido: com 10
  sinais são 3.070 nós; com 20, 3.145.726. Com uns 30 sinais seriam cerca de 3
  bilhões de nós, e a memória acaba. Não medimos esse caso, para não esgotar a
  memória da máquina de teste. A falta de memória lança `std::bad_alloc`, que o
  programa captura e relata como defeito do sistema (código 3), mas um sistema
  que mata processos sem memória pode encerrá-lo antes disso. `a++` é
  redundante (é o mesmo que `a+`), e nenhum padrão das classes léxicas o usa.
  Uma saída possível seria ler `++` como um só `+`, que muda a redução decidida
  no módulo 02; não foi feita.
- **Padrão longo demora: a minimização leva tempo quadrático em alguns
  padrões.** O refinamento de partições separa, em cada rodada, os estados que
  a rodada anterior já distingue, e percorre todos os estados a cada rodada.
  Num padrão como `aa…a` (n símbolos em sequência), os estados só se separam um
  por rodada: são n + 1 rodadas. Medido pelo programa integrado: 2.500 símbolos
  levam 5 s, 5.000 levam 21 s, 10.000 levam 88 s e 20.000 levam 385 s. Quase
  todo o tempo é da minimização (com 5.000 símbolos, 20,2 s dos 21 s; a
  determinização leva 0,02 s). O programa responde certo, mas tarde. Um
  algoritmo de refinamento que só reprocessa os blocos que mudaram (o de
  Hopcroft) evitaria isso; não foi feito.
- **Caracteres de mais de um byte são lidos byte a byte.** O padrão e a cadeia
  são sequências de bytes. Em UTF-8, `ã` são dois símbolos, e `ã*` repete só o
  segundo byte. O resultado também depende do sistema: no Windows, os
  argumentos chegam convertidos para a página de código do sistema (o `ã` chega
  como o byte único `\xe3`), e no Linux chegam em UTF-8. Para resultados iguais
  em qualquer sistema, use só ASCII no padrão e na cadeia.
- **A cadeia vazia no Windows PowerShell 5.1.** Essa versão do PowerShell
  descarta o argumento `""` ao chamar um programa externo, e o programa recebe
  uma cadeia a menos (com só o padrão, responde "uso incorreto"). No `cmd`, no
  PowerShell 7 e nos shells do Linux, `""` funciona. No PowerShell 5.1, use `'""'`.
- **O símbolo invisível no padrão sai cru na linha `padrao:`.** Uma tabulação
  no padrão aparece como tabulação, e não como `\t`. A linha do alfabeto, as
  cadeias e os avisos mostram os símbolos invisíveis escritos.

**A compilação e os testes:**

- **O `Makefile` continua exigindo um shell POSIX** (`mkdir -p`, `rm -rf`,
  `./build/...`, `!`) e o comando `python3`. No Windows fora do WSL ou do
  MSYS2, use `scripts/compilar.py`, que faz o mesmo sem shell.
- **Há duas descrições da compilação**, o `Makefile` e `scripts/compilar.py`.
  Nada confere que as duas continuam iguais: um arquivo novo acrescentado só a
  uma delas passa despercebido na outra.
- **`scripts/compilar.py` foi testado com `g++`**, no Windows 11 (PowerShell
  5.1, `g++` 16.2 do MSYS2 UCRT64). Não foi testado com `clang++` nem com o
  MSVC (`cl`, que não aceita as opções do `g++`) e ainda não foi rodado no
  Linux nem no macOS.
- **O `g++` do MSYS2 chamado de dentro do Git Bash pode falhar sem mensagem.**
  Na máquina de teste, com o `g++` do MSYS2 UCRT64 no `PATH` do Windows, a
  compilação pelo Git Bash saiu com código 1 sem imprimir nada, e a mesma
  compilação pelo PowerShell funcionou. A causa provável é o Git Bash pôr as
  DLLs do seu próprio MinGW antes das do MSYS2 no `PATH`; não investigamos.
  Use o PowerShell, o `cmd` ou o terminal do próprio MSYS2.

**Fora do escopo por decisão** (não são defeitos; as razões estão em
`docs/02_nucleo_minimo.md`):

- **Operadores fora do núcleo:** a notação de padrões não tem coringa (`.`),
  quantificador contado (`x{3,5}`), âncoras, grupo de captura nem retrovisor.
- **O compilador do Pinglu não existe ainda.** Não há analisador léxico,
  analisador sintático nem máquina virtual. `scripts/verificar.py` só confere a
  consistência do vocabulário dos exemplos e não executa programa Pinglu nenhum.

**Pendências da entrega:**

- A previsão do número de estados do AFD, escrita antes de executar o padrão
  do crescimento de estados, não foi registrada (ver "O crescimento de
  estados").
- O teste com padrões e cadeias escritos por pessoas de fora do grupo ainda não
  foi feito nem registrado.
- O código adaptado de terceiros ainda não está documentado em `docs/`, com a
  fonte e o que o grupo alterou. Hoje só há o comentário no topo de
  `include/02_regex_pinglu.h`, que cita o Peneira.
