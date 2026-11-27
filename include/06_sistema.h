// 06_sistema.h — o sistema integrado: do texto do pattern à resposta sobre a
// cadeia, numa execução só.
//
// Cada etapa consome a saída REAL da anterior, e nenhuma recebe entrada
// montada à mão:
//
//   texto do pattern --analisarExpressao--> árvore (módulo 02)
//                    --construirThompson--> AFN    (módulo 04)
//                    --determinizar-------> AFD    (módulo 05)
//                    --minimizar----------> mínimo (módulo 05)
//
// e a cadeia é respondida pelas TRÊS máquinas. A resposta do sistema é a do
// mínimo (é a máquina que o lexer vai executar); as outras duas servem para o
// sistema se conferir a cada execução: se alguma discordar, é defeito certo, e
// a execução diz qual salto divergiu.
//
// Este módulo não toma decisão nova sobre as máquinas: segue as dos módulos
// anteriores.
//   - O alfabeto é o do AFN, FECHADO (docs/05_determinizacao_minimizacao.md):
//     só os símbolos que aparecem no pattern. Um símbolo de fora continua
//     sendo RECUSADO pelas três máquinas; o que este módulo acrescenta é o
//     AVISO, com a posição do primeiro símbolo de fora, porque "recusada" sem
//     motivo obrigaria quem usa a descobrir sozinho que o problema não é a
//     linguagem, e sim o símbolo.
//   - As contagens do AFD e do mínimo incluem o estado de erro quando ele é
//     alcançável; a do AFN não tem estado de erro.
//   - Posições contadas em símbolos a partir de zero, como no módulo 02.
//   - Reconhecer nunca lança: qualquer cadeia tem resposta. Um pattern
//     malformado também não lança: volta como erro com posição.

#ifndef PINGLU_06_SISTEMA_H
#define PINGLU_06_SISTEMA_H

#include <cstddef>
#include <set>
#include <string>
#include <vector>

#include "02_regex_pinglu.h"

namespace pinglu
{

    // A resposta sobre uma cadeia.
    struct RespostaDaCadeia
    {
        std::string cadeia;

        // O primeiro símbolo da cadeia que não está no alfabeto do pattern, se
        // houver. Com ele a cadeia é recusada pelas três máquinas, e o aviso
        // aponta a posição.
        bool temSimboloForaDoAlfabeto = false;
        std::size_t posicaoForaDoAlfabeto = 0;

        bool aceitaPeloAfn = false;
        bool aceitaPeloAfd = false;
        bool aceitaPeloMinimo = false;

        // A resposta do sistema: a do mínimo.
        bool aceita() const { return aceitaPeloMinimo; }
        bool maquinasConcordam() const
        {
            return aceitaPeloAfn == aceitaPeloAfd && aceitaPeloAfd == aceitaPeloMinimo;
        }
    };

    struct ExecucaoDoSistema
    {
        std::string padrao;

        // Pattern malformado: `padraoOk` falso e `erroNoPadrao` com a posição.
        // Nesse caso nenhuma máquina é construída e nenhuma cadeia é respondida.
        bool padraoOk = false;
        ErroDeSintaxe erroNoPadrao;

        std::set<int> alfabeto; // rótulos 0..255, o alfabeto fechado do AFN

        std::size_t estadosDoAfn = 0;
        std::size_t transicoesDoAfn = 0;
        std::size_t transicoesVaziasDoAfn = 0;
        std::size_t estadosDoAfd = 0;
        std::size_t estadosDoMinimo = 0;
        std::vector<std::size_t> blocosPorRodada; // do refinamento, "2 -> 3 -> 3"

        std::vector<RespostaDaCadeia> respostas;

        // Verdadeiro quando o pattern foi lido e as três máquinas concordaram
        // em todas as cadeias.
        bool maquinasConcordam() const;
    };

    // O pipeline inteiro: lê o pattern, constrói as três máquinas e responde
    // cada cadeia. Não lança por causa do pattern nem da cadeia.
    ExecucaoDoSistema executar(const std::string &padrao, const std::vector<std::string> &cadeias);

    // A posição do primeiro símbolo da cadeia fora do alfabeto, ou
    // std::string::npos se todos pertencem a ele.
    std::size_t primeiroForaDoAlfabeto(const std::string &cadeia, const std::set<int> &alfabeto);

    // "{a, b, c}", com os símbolos invisíveis escritos como no traço do AFN.
    std::string alfabetoComoConjunto(const std::set<int> &alfabeto);

    // O relatório que o programa imprime: as contagens das três máquinas e a
    // resposta de cada cadeia, com o aviso e o cursor sob o símbolo de fora do
    // alfabeto; ou, para pattern malformado, a mensagem do módulo 02 com o
    // cursor sob a posição do erro.
    std::string formatarExecucao(const ExecucaoDoSistema &execucao);

} // namespace pinglu

#endif // PINGLU_06_SISTEMA_H
