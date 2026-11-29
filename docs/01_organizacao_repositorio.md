# A organização do repositório de trabalho (Tarefa 3)

O que a tarefa pede é montar o repositório separando o que se lê do que
se compila, com um jeito único de reconstruir e rodar tudo. O comando
único existe desde a documentação (`make verificar`): o feedback recebido
apontou que "instalá-lo agora custa cinco minutos", e adiar isso até existir
código de verdade era exatamente o erro que a seção "Onde é fácil errar"
deste documento já alertava contra. Hoje ele já carrega código: o analisador
de expressões regulares (módulo 02), os autômatos finitos determinísticos (módulo 03)
o autômato não determinístico com a construção de Thompson (módulo 04) e a
determinização com a minimização (módulo 05), e o sistema integrado que liga
essas peças num programa só, `build/pinglu`, do texto do pattern à resposta
sobre a cadeia (06).
Nenhum analisador léxico, parser ou VM do Pinglu existe ainda.

## O que existe, e o papel de cada parte

```
pinglu/
├── README.md                           — apresentação, integrantes e como rodar
├── Makefile                            — o comando único: "make verificar" (precisa de shell POSIX)
├── .gitignore                          — build/: binários gerados não se versionam
├── especificacao/
│   ├── alfabeto.md                      — o alfabeto Σ da linguagem
│   └── classes_lexicas.md               — palavras reservadas, literais, símbolos,
│                                           operadores e comentários
├── exemplos/                            — pares entrada/saída esperada: um .pglu por caso, mais a
│                                           bateria conferida à mão do módulo 04
│   ├── 01_aritmetica_condicional.pglu    — o exemplo original da Tarefa 2 (migrado de docs/)
│   ├── 02_for_e_relacionais.pglu         — for estilo C, operadores relacionais
│   ├── 03_pineach.pglu                   — pineach e literal de lista
│   ├── 04_funcao.pglu                    — func/return
│   ├── 05_escolher_completo.pglu         — forma/escolher exaustivo (aceito)
│   ├── 06_escolher_incompleto.pglu       — forma/escolher incompleto (deve ser recusado)
│   └── 07_casos_afn.txt                      — 106 casos (padrão, cadeia, veredito) determinados à mão,
│                                            antes do código; o leitor reprova linha malformada
├── include/                             — as interfaces do compilador, um .h por assunto
│   ├── 02_regex_pinglu.h
│   ├── 03_afd.h
│   ├── 04_afn.h
│   ├── 05_determinizacao.h
│   ├── 05_minimizacao.h
│   └── 06_sistema.h
├── src/                                 — o código do compilador, um .cpp por assunto
│   ├── 02_regex_pinglu.cpp               — expressão regular -> árvore reduzida ao núcleo,
│   │                                        com recusa e posição do erro
│   ├── 03_afd.cpp                        — o AFD (matriz densa, função total) e as sete
│   │                                        máquinas das classes léxicas
│   ├── 04_afn.cpp                        — o AFN, a construção de Thompson, a simulação por
│   │                                        conjunto de estados e a leitura da bateria
│   ├── 05_determinizacao.cpp             — o AFD gerado e a construção de subconjuntos
│   ├── 05_minimizacao.cpp                — completar, descartar inacessíveis, refinamento de
│   │                                        partições e a comparação das três máquinas
│   ├── 06_sistema.cpp                    — o pipeline integrado: pattern -> árvore -> AFN -> AFD
│   │                                        -> mínimo -> resposta, com o aviso de símbolo fora
│   │                                        do alfabeto
│   └── pinglu.cpp                        — o programa (main): lê pattern e cadeias dos argumentos
├── demos/                               — uma demonstração por módulo, com a saída esperada
│   ├── 02_demo.cpp                       — reduções, notações equivalentes, erros com posição
│   ├── 03_demo.cpp                       — tabelas, casos aceitos e recusados, conta de memória
│   ├── 04_demo.cpp                       — construção com traço, custo previsto, bordas, equivalência
│   │                                        com o módulo 03 e a bateria
│   ├── 05_demo.cpp                       — determinização e minimização contra o guia, as três
│   │                                        máquinas comparadas e a explosão de estados
│   └── 06_demo.cpp                       — o sistema integrado ponta a ponta: números da atividade,
│                                            recusas com posição e a bateria pelo pipeline completo
├── scripts/
│   ├── compilar.py                      — o mesmo que o Makefile, em qualquer sistema:
│   │                                       "python3 scripts/compilar.py verificar"
│   └── verificar.py                     — consistência léxica dos exemplos e sincronia da
│                                            lista de reservadas com classes_lexicas.md
└── docs/
    ├── descricao_linguagem.md           — questionário de escopo original, com notas
    │                                       apontando as respostas substituídas
    ├── example.pglu                     — o primeiro programa válido do Pinglu, escrito à mão
    ├── 01_recorte.md                    — decisões da Tarefa 1, com alternativa descartada
    ├── 01_gramatica.txt                 — gramática (pendências fechadas; não fatorada ainda)
    ├── 01_exemplo_validado.md           — comentário sobre o primeiro exemplo e lacunas encontradas
    ├── 02_nucleo_minimo.md              — núcleo de regex e reduções (Tarefa 2 do módulo 2)
    ├── 02_especificacao_sete_secoes.md  — a especificação formal (Tarefa 1 do módulo 2)
    ├── 02_escolher_e_formas.md          — design do escolher/forma (emenda do feedback)
    ├── 03_representacao_transicao.md    — a representação da função de transição, a conta
    │                                       em bytes e as pendências do alfabeto
    ├── 04_construcao_thompson.md        — a construção, a simulação, a bateria, as medidas e os
    │                                       defeitos injetados
    ├── 05_determinizacao_minimizacao.md — subconjuntos, refinamento de partições, as três
    │                                       máquinas, a explosão e os argumentos de correção
    └── 06_testes_externos.md            — padrões e cadeias que o grupo não escolheu:
                                            previsto × obtido, e o que deu diferente
```

`especificacao/` guarda o vocabulário — o que existe independente de como
o compilador vai ser escrito. `exemplos/` guarda os pares entrada/saída
esperada. `include/` e `src/` guardam o que é compilado (as interfaces e as
implementações), e `demos/` guarda o que o exercita.
`scripts/` guarda o verificador, que confere a documentação contra os exemplos,
e `compilar.py`, que compila e roda os testes sem depender de `make` nem de shell POSIX.
`docs/` guarda as decisões de projeto. Essa separação é a mesma que o material
do professor recomenda: o que se lê fica isolado do que se compila, para que
trocar a implementação nunca signifique reescrever a especificação junto.

## O que `make verificar` (ou `python3 scripts/compilar.py verificar`) roda

Oito coisas, nesta ordem, e para na primeira que falhar:

1. `scripts/verificar.py` — toda palavra reservada usada em `exemplos/` tem
   entrada em `classes_lexicas.md`, e a lista de reservadas do script é
   igual à da especificação (a segunda checagem existe porque as duas já
   divergiram uma vez, sem nenhum sintoma).
2. `build/02_demo` — o analisador de expressões, com a saída esperada de cada
   caso escrita ao lado.
3. `build/03_demo` — os autômatos, com os casos aceitos e recusados de cada
   máquina e a conta de memória.
4. `build/04_demo` — a construção de Thompson e a simulação, contra contas feitas
   no papel, contra as máquinas feitas à mão do módulo 03 e contra a bateria
   conferida à mão (`exemplos/07_casos_afn.txt`).
5. `build/05_demo` — a determinização e a minimização contra as tabelas do guia,
   a comparação das três máquinas (AFN, AFD e mínimo) nos dois saltos, a
   bateria no AFD e no mínimo, as classes léxicas contra o módulo 03 e a
   explosão de estados.
6. `build/06_demo` — o sistema integrado ponta a ponta: os números da atividade
   pelo pipeline completo, o pattern malformado recusado com posição, o símbolo
   fora do alfabeto recusado com aviso e posição, e a bateria conferida à mão
   passando inteira pelo pipeline.
7. `build/pinglu "(a|b)*c" ababac abab` — o programa, como quem o usa o
   chama; tem de sair com código 0.
8. `! build/pinglu "(a|b*c" ababac` — um pattern malformado; o programa tem de
   recusá-lo (no `Makefile`, código diferente de zero; em `compilar.py`,
   exatamente o código 1, o de padrão recusado).

As cinco demonstrações saem com código 1 se um caso divergir do esperado. É isso
que as torna testes, e não só exibição. Para rodar uma só: `make regex`,
`make afd`, `make afn`, `make determinizar` ou `make sistema`. Para compilar só o
programa: `make pinglu`. Para apagar o que foi gerado: `make limpar`. Os mesmos
alvos, com os mesmos nomes, existem em `scripts/compilar.py`.

Pré-requisitos: `make`, `g++` com suporte a C++20 e `python3` 3.9 ou superior
(a sintaxe `set[str]` do script exige isso). Testado com `g++` 13.3 e
`python3` 3.12; outras versões não foram testadas. Em Windows, o caminho mais
simples é WSL ou MSYS2.

## O que falta acrescentar

As próximas peças (o analisador léxico, o analisador sintático) entram em `include/`, `src/` e `demos/` da mesma forma. Três decisões
continuam valendo:

**Um arquivo por assunto**, não um arquivo único com tudo — o mesmo
princípio do material do professor (`01_linguagem.h`/`.cpp` separado de
`01_pipeline.h`/`.cpp`). Cada fase do compilador (análise léxica, análise
sintática, análise semântica, geração de bytecode, máquina virtual) ganha
seu próprio módulo, para que trocar a representação de uma fase não
obrigue a tocar nas outras.

**Um comando único para rodar tudo.** O comando continua o mesmo, só o que
ele faz por baixo cresce. Quando o lexer existir, `verificar.py` passa a
compará-lo com os exemplos de `exemplos/` em vez de só conferir o vocabulário.

**Toda peça nova de `src/` ganha uma demonstração em `demos/` que sai com
código 1 se divergir do esperado.** Um módulo que compila mas que nenhum comando
exercita é o caso que o analisador de expressões era até esta revisão: o defeito
entraria sem sintoma e só apareceria quando a peça seguinte tropeçasse nele.
