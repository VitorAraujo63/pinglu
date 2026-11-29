# Testes com padrões e cadeias que o grupo não escolheu

Pedimos a pessoas de fora do grupo que escrevessem padrões e cadeias para os testes do compilador. Só há duas respostas aceitáveis para a leitura dessas cadeias: o
resultado correto ou uma recusa que diga onde está o erro.

Para os padrões que o README não define, a previsão é marcada como
**suposição**: ela diz o que um usuário esperaria, e não o que a especificação
garante.

**Legenda.** _aceita_ / _recusada_: a resposta para a cadeia. _aviso_: a cadeia
é recusada com um aviso de símbolo fora do alfabeto. _erro na posição N_: o
padrão é recusado, com a posição contada a partir de zero. Nas colunas de
estados, as contagens do AFD e do mínimo incluem o estado de erro.

## Padrões testados

O objetivo era usar a notação como um usuário comum usaria.

| #   | Padrão              | Cadeia   | Previsto | Obtido                                                     | Confere |
| --- | ------------------- | -------- | -------- | ---------------------------------------------------------- | ------- |
| 1   | `(ab\|ba)*`         | `""`     | aceita   | aceita                                                     | ✅      |
|     |                     | `abba`   | aceita   | aceita                                                     | ✅      |
|     |                     | `aba`    | recusada | recusada                                                   | ✅      |
|     |                     | `baab`   | aceita   | aceita                                                     | ✅      |
| 2   | `a+b?c`             | `ac`     | aceita   | aceita                                                     | ✅      |
|     |                     | `aabc`   | aceita   | aceita                                                     | ✅      |
|     |                     | `bc`     | recusada | recusada                                                   | ✅      |
|     |                     | `abbc`   | recusada | recusada                                                   | ✅      |
| 3   | `[0-9]+(\.[0-9]+)?` | `42`     | aceita   | aceita                                                     | ✅      |
|     |                     | `3.14`   | aceita   | aceita                                                     | ✅      |
|     |                     | `3.`     | recusada | recusada                                                   | ✅      |
|     |                     | `.5`     | recusada | recusada                                                   | ✅      |
| 4   | `(a\|b)*abb`        | `abb`    | aceita   | aceita                                                     | ✅      |
|     |                     | `aababb` | aceita   | aceita                                                     | ✅      |
|     |                     | `abba`   | recusada | recusada                                                   | ✅      |
|     |                     | `ab`     | recusada | recusada                                                   | ✅      |
| 5   | `((a*)*)*`          | `""`     | aceita   | aceita                                                     | ✅      |
|     |                     | `aaaa`   | aceita   | aceita                                                     | ✅      |
|     |                     | `aab`    | aviso    | aviso: `'b'` fora do alfabeto (posição 2)                  | ✅      |
| 6   | `x(y\|z)*x`         | `xx`     | aceita   | aceita                                                     | ✅      |
|     |                     | `xyzzyx` | aceita   | aceita                                                     | ✅      |
|     |                     | `xyzy`   | recusada | recusada                                                   | ✅      |
|     |                     | `xywx`   | aviso    | aviso: `'w'` fora do alfabeto (posição 2)                  | ✅      |
| 7   | `a\|`               | `a`      | erro     | erro na posição 2: "esperava uma expressao aqui"           | ✅      |
| 8   | `[z-a]`             | `a`      | erro     | erro na posição 4: "faixa invertida na classe de simbolos" | ✅      |

Estados impressos (AFN / AFD / mínimo): 1: 12 / 6 / 4; 2: 14 / 6 / 5;
3: 162 / 43 / 5; 4: 14 / 5 / 4; 5: 8 / 2 / 1; 6: 12 / 6 / 4.

**Resultado:** 8 de 8 conferem.

**Observações que não são divergências:**

- **O caso 3 mostra o custo das reduções.** `[0-9]+` copia a classe de 10
  alternativas, e o AFN fica com 162 estados para um padrão de 6 operadores. O
  mínimo tem 5. O número está de acordo com o que
  `docs/04_construcao_thompson.md` mede para a classe de números.

## Como repetir

Compile e rode cada linha. No PowerShell 5.1, troque `""` por `'""'`.

```
python3 scripts/compilar.py pinglu
./build/pinglu "(ab|ba)*" "" abba aba baab
./build/pinglu "a+b?c" ac aabc bc abbc
./build/pinglu '[0-9]+(\.[0-9]+)?' 42 3.14 3. .5
./build/pinglu "(a|b)*abb" abb aababb abba ab
./build/pinglu "((a*)*)*" "" aaaa aab
./build/pinglu "x(y|z)*x" xx xyzzyx xyzy xywx
./build/pinglu "a|" a
./build/pinglu "[z-a]" a
```
