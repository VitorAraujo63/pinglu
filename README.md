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

Compile o programa (gera `build/pinglu`):

```
make pinglu
```

Execute com o padrão e as cadeias como argumentos. Use aspas no padrão, porque
`|`, `*` e os parênteses têm significado para o shell. A cadeia vazia é o
argumento vazio, `""`.

```
./build/pinglu "<padrao>" <cadeia> [<cadeia> ...]
```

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

| Código | Significado |
| -----: | ----------- |
| 0 | o padrão foi lido e cada cadeia teve resposta (aceita ou recusada, inclusive com aviso) |
| 1 | o padrão foi recusado; a mensagem diz onde |
| 2 | uso incorreto: faltou o padrão ou a cadeia |
| 3 | defeito do sistema: as três máquinas discordaram (nunca deveria acontecer) |

## Como rodar

Pré-requisitos: `make`, `g++` com suporte a C++20 e `python3` 3.9 ou superior
(testado com `g++` 13.3 e `python3` 3.12).

**Um único comando roda todos os testes** (módulos 02 a 06, inclusive as duas
partes da atividade dos módulos 4 e 5 e o sistema integrado):

```
make verificar
```

Ele sai com código diferente de zero se qualquer caso divergir do esperado.
Para rodar só uma parte:

```
make regex         # só o analisador de expressões regulares (02)
make afd           # só os autômatos finitos determinísticos feitos à mão (03)
make afn           # só o AFN, a construção de Thompson e a bateria conferida à mão (04)
make determinizar  # módulo 05: determinização, minimização, as três máquinas e a explosão
make minimizar     # o mesmo que make determinizar
make sistema       # o sistema integrado ponta a ponta (06)
make pinglu        # só compila o programa, build/pinglu
make limpar        # apaga build/
```

A organização das pastas está em `docs/01_organizacao_repositorio.md`.

## Onde está cada parte

| Parte                                   | Interface                   | Implementação                                       |
| --------------------------------------- | --------------------------- | --------------------------------------------------- |
| Árvore sintática (ponto de partida)     | `include/02_regex_pinglu.h` | `src/02_regex_pinglu.cpp`                           |
| Construção de Thompson                  | `include/04_afn.h`          | `src/04_afn.cpp` (`construirThompson`)              |
| Fecho vazio, movimento e simulação      | `include/04_afn.h`          | `src/04_afn.cpp` (`fechoVazio`, `mover`, `simular`) |
| Determinização (subconjuntos)           | `include/05_determinizacao.h` | `src/05_determinizacao.cpp` (`determinizar`)      |
| Minimização (refinamento de partições)  | `include/05_minimizacao.h`  | `src/05_minimizacao.cpp` (`completar`, `estadosAlcancaveis`, `minimizar`) |
| Comparação das três máquinas            | `include/05_minimizacao.h`  | `src/05_minimizacao.cpp` (`todasAsCadeias`, `compararAsTres`) |
| Sistema integrado (pipeline completo)   | `include/06_sistema.h`      | `src/06_sistema.cpp` (`executar`, `formatarExecucao`) |
| Programa (argumentos e código de saída) | —                           | `src/pinglu.cpp` (`main`)                           |

Os testes:

| O que                                          | Onde                         |
| ---------------------------------------------- | ---------------------------- |
| Bateria conferida à mão (padrão, cadeia, veredito) | `exemplos/07_casos_afn.txt` (106 casos) |
| Testes de Thompson e da simulação (Parte 1)    | `demos/04_demo.cpp`          |
| Testes da determinização, da minimização, das três máquinas e da explosão (Parte 2) | `demos/05_demo.cpp` |
| Testes do sistema integrado: números da atividade, recusas com posição e a bateria pelo pipeline completo | `demos/06_demo.cpp` |
| O programa chamado como quem o usa (aceita o padrão da atividade, recusa um malformado) | `make verificar` (duas últimas linhas) |

Decisões e medidas de cada módulo: `docs/04_construcao_thompson.md` e
`docs/05_determinizacao_minimizacao.md`.

## Conferências pedidas pela atividade

Saída de `make verificar` (as contagens do AFD e do mínimo incluem o estado de
erro quando ele é alcançável; a do AFN não):

- `(a|b)*c`: AFN com **10 estados, 12 transições e 9 vazias**; aceita `ababac`
  e recusa `abab`. Os mesmos números saem do programa integrado (ver
  "Exemplo completo" acima) e são conferidos por `demos/06_demo.cpp`.
- `(a|b)*c` sobre {a, b, c}: AFN 10 → AFD **5** → mínimo **3** estados
  (contado o de erro); refinamento `2 -> 3 -> 3`.
- Todas as cadeias até o comprimento 4: **121 cadeias**, e as três máquinas
  aceitam **as mesmas 15**.

## O crescimento de estados

Padrão construído de propósito: a linguagem das cadeias sobre {a, b} cujo
**n-ésimo símbolo a partir do fim é `a`**, escrita como
`(a|b)*a(a|b)...(a|b)`, com n − 1 cópias de `(a|b)`. Contagens impressas por
`make determinizar` (seção H):

|  n | AFN | AFD | mínimo | 2ⁿ |
| -: | --: | --: | -----: | --: |
|  1 |  10 |   3 |      2 |   2 |
|  2 |  16 |   5 |      4 |   4 |
|  3 |  22 |   9 |      8 |   8 |
|  4 |  28 |  17 |     16 |  16 |
|  5 |  34 |  33 |     32 |  32 |
|  6 |  40 |  65 |     64 |  64 |
|  7 |  46 | 129 |    128 | 128 |
|  8 |  52 | 257 |    256 | 256 |

O AFN cresce de 6 em 6 (6n + 4); o AFD dobra a cada n (2ⁿ + 1); o mínimo tem
exatamente 2ⁿ. Como o mínimo dobra junto com o AFD, a explosão é **exigência
da linguagem** (um AFD precisa lembrar os últimos n símbolos) e não
desperdício da construção de subconjuntos. O estado a mais do AFD é o inicial,
equivalente ao estado "só `b` nos últimos n símbolos"; a minimização o funde.
Não há estado de erro: toda cadeia pode ser prefixo de uma cadeia aceita.
