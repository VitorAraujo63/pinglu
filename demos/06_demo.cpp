// 06_demo.cpp — a demonstração do sistema integrado: o pipeline inteiro (texto
// do pattern -> árvore -> AFN -> AFD -> mínimo -> resposta) chamado como o
// programa `pinglu` o chama, sem nenhuma etapa recebendo entrada montada à mão.
//
// Confere os números da atividade, as recusas (pattern malformado com posição,
// símbolo fora do alfabeto com aviso e posição), a bateria conferida à mão
// rodando pelo sistema integrado, e o texto que o programa imprime.
//
// Também é o teste do módulo: sai com código 1 se qualquer verificação
// divergir. Precisa rodar da raiz do repositório: o caminho da bateria é
// relativo.

#include "02_regex_pinglu.h"
#include "04_afn.h"
#include "05_minimizacao.h"
#include "06_sistema.h"

#include <cstddef>
#include <exception>
#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace
{

    int g_falhas = 0;

    void confere(const bool correto, const std::string &descricao)
    {
        std::cout << (correto ? "  [ok]     " : "  [FALHOU] ") << descricao << '\n';
        if (!correto)
        {
            ++g_falhas;
        }
    }

    bool contem(const std::string &texto, const std::string &trecho) { return texto.find(trecho) != std::string::npos; }

    // --- A: os números da atividade, pelo sistema integrado ------------------------

    void secaoNumerosDaAtividade()
    {
        std::cout << "=== A /(a|b)*c/ pelo sistema integrado ===\n";
        const pinglu::ExecucaoDoSistema execucao = pinglu::executar("(a|b)*c", {"ababac", "abab"});
        std::cout << pinglu::formatarExecucao(execucao) << '\n';

        confere(execucao.padraoOk, "o padrao e lido");
        confere(execucao.alfabeto == std::set<int>{'a', 'b', 'c'}, "o alfabeto e {a, b, c}");
        confere(execucao.estadosDoAfn == 10 && execucao.transicoesDoAfn == 12 && execucao.transicoesVaziasDoAfn == 9,
                "AFN de Thompson com 10 estados, 12 transicoes e 9 vazias (numeros da atividade)");
        confere(execucao.estadosDoAfd == 5, "AFD com 5 estados, contado o de erro");
        confere(execucao.estadosDoMinimo == 3, "AFD minimo completo com 3 estados, contado o de erro (numeros da atividade)");
        confere(execucao.respostas.size() == 2 && execucao.respostas[0].aceita() && !execucao.respostas[1].aceita(),
                "ababac e aceita e abab e recusada (numeros da atividade)");
        confere(execucao.maquinasConcordam(), "AFN, AFD e minimo concordam nas duas cadeias");

        // As 121 cadeias até o comprimento 4, agora pelo pipeline completo: a
        // mesma conferência do módulo 05, sem montar nenhuma máquina por fora.
        const std::vector<std::string> cadeias = pinglu::todasAsCadeias("abc", 4);
        const pinglu::ExecucaoDoSistema todas = pinglu::executar("(a|b)*c", cadeias);
        std::size_t aceitas = 0;
        for (const pinglu::RespostaDaCadeia &resposta : todas.respostas)
        {
            aceitas += resposta.aceita() ? 1 : 0;
        }
        std::cout << "  cadeias sobre {a, b, c} ate o comprimento 4: " << todas.respostas.size() << "; aceitas: " << aceitas
                  << '\n';
        confere(todas.respostas.size() == 121 && aceitas == 15 && todas.maquinasConcordam(),
                "121 cadeias, e as tres maquinas aceitam as mesmas 15 (numeros da atividade)");
    }

    // --- B: o pattern malformado é recusado com a posição -------------------------

    void secaoPadraoMalformado()
    {
        std::cout << "\n=== B padrao malformado: recusa com a posicao ===\n";
        struct Caso
        {
            std::string padrao;
            std::size_t posicao;
        };
        // As posições foram determinadas lendo cada pattern, contadas desde zero
        // como no módulo 02.
        const std::vector<Caso> casos = {
            {"", 0},       // expressão vazia
            {"*a", 0},     // repetição sem operando
            {"a)b", 1},    // fecha-parênteses sem abertura
            {"[a", 2},     // classe sem fecha-colchetes
            {"(a|b*c", 6}, // grupo sem fecha-parênteses: o fim do texto
        };
        for (const Caso &caso : casos)
        {
            const pinglu::ExecucaoDoSistema execucao = pinglu::executar(caso.padrao, {"a"});
            std::cout << pinglu::formatarExecucao(execucao);
            confere(!execucao.padraoOk && execucao.erroNoPadrao.posicao == caso.posicao && execucao.respostas.empty(),
                    "/" + caso.padrao + "/ recusado na posicao " + std::to_string(caso.posicao) +
                        ", sem responder cadeia nenhuma");
            confere(!execucao.maquinasConcordam(), "  e a execucao nao se declara bem-sucedida");
        }
    }

    // --- C: símbolo fora do alfabeto: recusa com aviso e posição ------------------

    void secaoForaDoAlfabeto()
    {
        std::cout << "\n=== C simbolo fora do alfabeto: recusa com aviso ===\n";

        const pinglu::ExecucaoDoSistema execucao = pinglu::executar("(a|b)*c", {"abdc", "c", ""});
        const std::string texto = pinglu::formatarExecucao(execucao);
        std::cout << texto;
        const pinglu::RespostaDaCadeia &abdc = execucao.respostas[0];
        confere(abdc.temSimboloForaDoAlfabeto && abdc.posicaoForaDoAlfabeto == 2 && !abdc.aceita(),
                "abdc: 'd' fora do alfabeto na posicao 2, e a cadeia e recusada");
        confere(abdc.maquinasConcordam(), "as tres maquinas recusam abdc (o alfabeto fechado do modulo 05)");
        confere(!execucao.respostas[1].temSimboloForaDoAlfabeto && execucao.respostas[1].aceita(),
                "c: dentro do alfabeto, aceita");
        confere(!execucao.respostas[2].temSimboloForaDoAlfabeto && !execucao.respostas[2].aceita(),
                "a cadeia vazia nao tem simbolo de fora e e recusada");
        // O cursor cai sob o 'd': a linha da cadeia é `    "abdc"` (4 espaços e
        // as aspas), então o 'd' está na coluna 7.
        confere(contem(texto, "aviso: simbolo 'd' fora do alfabeto do padrao { a, b, c } (posicao 2)\n    \"abdc\"\n"
                              "       ^\n"),
                "o aviso diz o simbolo, o alfabeto e a posicao, com o cursor sob o simbolo");

        // Um símbolo invisível ANTES do de fora ocupa duas colunas (\t): o
        // cursor precisa acompanhar o texto impresso, e não a posição crua.
        const pinglu::ExecucaoDoSistema tab = pinglu::executar("\t*", {"\tz"});
        const std::string textoTab = pinglu::formatarExecucao(tab);
        std::cout << textoTab;
        confere(tab.respostas[0].posicaoForaDoAlfabeto == 1 && contem(textoTab, "    \"\\tz\"\n       ^\n"),
                "depois de um \\t o cursor ainda cai sob o simbolo de fora");

        // O byte zero e um byte acima de 0x7F: são símbolos como os outros
        // (docs/04_construcao_thompson.md), e a resposta nunca lança.
        const std::string comZero("a\0b", 3);
        const pinglu::ExecucaoDoSistema zero = pinglu::executar("a*", {comZero, "a\xC3\xA3"});
        std::cout << pinglu::formatarExecucao(zero);
        confere(zero.respostas[0].posicaoForaDoAlfabeto == 1 && zero.respostas[1].posicaoForaDoAlfabeto == 1 &&
                    !zero.respostas[0].aceita() && !zero.respostas[1].aceita() && zero.maquinasConcordam(),
                "o byte zero e um byte UTF-8 de fora do alfabeto sao apontados na posicao 1 e recusados");
    }

    // --- D: a bateria conferida à mão, pelo sistema integrado ---------------------

    void secaoBateria()
    {
        std::cout << "\n=== D a bateria conferida a mao, pelo sistema integrado ===\n";
        const pinglu::LeituraDeCasos leitura = pinglu::lerCasos("exemplos/07_casos_afn.txt");
        for (const std::string &erro : leitura.erros)
        {
            confere(false, erro);
        }

        std::size_t passaram = 0;
        for (const pinglu::CasoDeTeste &caso : leitura.casos)
        {
            const pinglu::ExecucaoDoSistema execucao = pinglu::executar(caso.expressao, {caso.cadeia});
            const bool certo = execucao.padraoOk && execucao.maquinasConcordam() &&
                               execucao.respostas[0].aceita() == caso.esperado;
            if (certo)
            {
                ++passaram;
            }
            else
            {
                confere(false, caso.origem + ": /" + caso.expressao + "/ com \"" + caso.cadeia + "\" deveria ser " +
                                   (caso.esperado ? "aceita" : "recusada"));
            }
        }
        std::cout << "  " << passaram << "/" << leitura.casos.size() << " casos passaram\n";
        confere(leitura.erros.empty() && !leitura.casos.empty() && passaram == leitura.casos.size(),
                "todos os casos da bateria conferem pelo pipeline completo, com as tres maquinas de acordo");
    }

} // namespace

int main()
{
    try
    {
        secaoNumerosDaAtividade();
        secaoPadraoMalformado();
        secaoForaDoAlfabeto();
        secaoBateria();

        std::cout << '\n'
                  << (g_falhas == 0 ? "todos os casos conferem."
                                    : std::to_string(g_falhas) + " verificacao(oes) divergiram do esperado.")
                  << '\n';
        return g_falhas == 0 ? 0 : 1;
    }
    catch (const std::exception &erro)
    {
        std::cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }
}
