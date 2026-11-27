// pinglu.cpp — o programa do sistema integrado.
//
//   pinglu <padrao> <cadeia> [<cadeia> ...]
//
// Lê o pattern, constrói o AFN de Thompson, determiniza, minimiza, imprime o
// número de estados das três máquinas e responde se cada cadeia é aceita. A
// cadeia vazia é o argumento vazio (""). Todo o trabalho está em
// src/06_sistema.cpp; aqui ficam só os argumentos e o código de saída.
//
// Código de saída:
//   0  o pattern foi lido e cada cadeia teve resposta (aceita ou recusada,
//      inclusive a recusada com aviso de símbolo fora do alfabeto);
//   1  o pattern foi recusado (a mensagem diz onde);
//   2  uso incorreto (faltou o pattern ou a cadeia);
//   3  defeito do sistema: as três máquinas discordaram, ou uma exceção
//      escapou. Nunca deveria acontecer, e por isso tem código próprio.

#include "06_sistema.h"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        std::cerr << "uso: pinglu <padrao> <cadeia> [<cadeia> ...]\n"
                     "  a cadeia vazia e o argumento vazio: pinglu \"a*\" \"\"\n"
                     "  exemplo: pinglu \"(a|b)*c\" ababac abab\n";
        return 2;
    }

    try
    {
        const std::string padrao = argv[1];
        const std::vector<std::string> cadeias(argv + 2, argv + argc);

        const pinglu::ExecucaoDoSistema execucao = pinglu::executar(padrao, cadeias);
        if (!execucao.padraoOk)
        {
            std::cerr << pinglu::formatarExecucao(execucao);
            return 1;
        }
        std::cout << pinglu::formatarExecucao(execucao);
        return execucao.maquinasConcordam() ? 0 : 3;
    }
    catch (const std::exception &erro)
    {
        std::cerr << "defeito do sistema: " << erro.what() << '\n';
        return 3;
    }
}
