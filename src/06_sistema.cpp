#include "06_sistema.h"

#include "04_afn.h"
#include "05_determinizacao.h"
#include "05_minimizacao.h"

namespace pinglu
{

    bool ExecucaoDoSistema::maquinasConcordam() const
    {
        if (!padraoOk)
        {
            return false;
        }
        for (const RespostaDaCadeia &resposta : respostas)
        {
            if (!resposta.maquinasConcordam())
            {
                return false;
            }
        }
        return true;
    }

    std::size_t primeiroForaDoAlfabeto(const std::string &cadeia, const std::set<int> &alfabeto)
    {
        for (std::size_t i = 0; i < cadeia.size(); ++i)
        {
            // O rótulo é o byte sem sinal, como no AFN (docs/04_construcao_thompson.md):
            // sem a conversão, um byte acima de 0x7F viraria um rótulo negativo.
            if (!alfabeto.contains(static_cast<unsigned char>(cadeia[i])))
            {
                return i;
            }
        }
        return std::string::npos;
    }

    std::string alfabetoComoConjunto(const std::set<int> &alfabeto)
    {
        std::string texto = "{";
        bool primeiro = true;
        for (const int rotulo : alfabeto)
        {
            texto += primeiro ? " " : ", ";
            texto += simboloVisivel(static_cast<char>(rotulo));
            primeiro = false;
        }
        texto += primeiro ? "}" : " }";
        return texto;
    }

    ExecucaoDoSistema executar(const std::string &padrao, const std::vector<std::string> &cadeias)
    {
        ExecucaoDoSistema execucao;
        execucao.padrao = padrao;

        // Etapa 1: a leitura. Um pattern malformado para aqui, com a posição.
        const Resultado leitura = analisarExpressao(padrao);
        if (!leitura.ok)
        {
            execucao.padraoOk = false;
            execucao.erroNoPadrao = leitura.erro;
            return execucao;
        }
        execucao.padraoOk = true;

        // Etapas 2 a 4: cada uma recebe o que a anterior produziu.
        const Afn afn = construirThompson(leitura.arvore);
        const AfdGerado afd = determinizar(afn);
        const ResultadoDaMinimizacao minimo = minimizar(afd);

        execucao.alfabeto = afn.alfabeto();
        execucao.estadosDoAfn = afn.quantidadeDeEstados();
        execucao.transicoesDoAfn = afn.quantidadeDeTransicoes();
        execucao.transicoesVaziasDoAfn = afn.quantidadeDeTransicoesVazias();
        execucao.estadosDoAfd = afd.quantidadeDeEstados();
        execucao.estadosDoMinimo = minimo.estadosDepois;
        execucao.blocosPorRodada = minimo.blocosPorRodada;

        // Etapa 5: a resposta. As três máquinas respondem SEMPRE, inclusive
        // quando há símbolo fora do alfabeto: o alfabeto fechado já as faz
        // recusar, e conferir que concordam também nesse caso é parte do que
        // o módulo 05 garante.
        for (const std::string &cadeia : cadeias)
        {
            RespostaDaCadeia resposta;
            resposta.cadeia = cadeia;
            const std::size_t fora = primeiroForaDoAlfabeto(cadeia, execucao.alfabeto);
            resposta.temSimboloForaDoAlfabeto = fora != std::string::npos;
            resposta.posicaoForaDoAlfabeto = resposta.temSimboloForaDoAlfabeto ? fora : 0;
            resposta.aceitaPeloAfn = afn.aceita(cadeia);
            resposta.aceitaPeloAfd = afd.aceita(cadeia);
            resposta.aceitaPeloMinimo = minimo.afd.aceita(cadeia);
            execucao.respostas.push_back(resposta);
        }
        return execucao;
    }

    namespace
    {

        // A cadeia como o leitor consegue ver: cada símbolo invisível vira o
        // mesmo texto do traço do AFN. Devolve também, para cada símbolo, a
        // coluna em que ele começa, para o cursor do aviso cair embaixo dele
        // mesmo quando algum símbolo anterior ocupa mais de uma coluna.
        std::string cadeiaVisivel(const std::string &cadeia, std::vector<std::size_t> &colunas)
        {
            std::string texto;
            colunas.clear();
            for (const char simbolo : cadeia)
            {
                colunas.push_back(texto.size());
                texto += simbolo == ' ' ? std::string(" ") : simboloVisivel(simbolo);
            }
            return texto;
        }

        std::string respostaComoTexto(const bool aceita) { return aceita ? "aceita" : "recusada"; }

        std::string formatarResposta(const ExecucaoDoSistema &execucao, const RespostaDaCadeia &resposta)
        {
            std::vector<std::size_t> colunas;
            const std::string visivel = cadeiaVisivel(resposta.cadeia, colunas);

            std::string texto = "cadeia \"" + visivel + "\": " + respostaComoTexto(resposta.aceita());
            if (resposta.maquinasConcordam())
            {
                texto += " (AFN, AFD e minimo concordam)\n";
            }
            else
            {
                texto += "\n  DEFEITO: as maquinas discordam: AFN " + respostaComoTexto(resposta.aceitaPeloAfn) +
                         ", AFD " + respostaComoTexto(resposta.aceitaPeloAfd) + ", minimo " +
                         respostaComoTexto(resposta.aceitaPeloMinimo) + "\n";
            }

            if (resposta.temSimboloForaDoAlfabeto)
            {
                const std::size_t posicao = resposta.posicaoForaDoAlfabeto;
                // O cursor segue o formato de formatarErro (módulo 02): a cadeia
                // numa linha e o `^` sob o símbolo na linha de baixo. As duas
                // linhas começam com o mesmo recuo, contando as aspas.
                texto += "  aviso: simbolo '" + simboloVisivel(resposta.cadeia[posicao]) +
                         "' fora do alfabeto do padrao " + alfabetoComoConjunto(execucao.alfabeto) + " (posicao " +
                         std::to_string(posicao) + ")\n";
                texto += "    \"" + visivel + "\"\n";
                texto += "     " + std::string(colunas[posicao], ' ') + "^\n";
            }
            return texto;
        }

    } // namespace

    std::string formatarExecucao(const ExecucaoDoSistema &execucao)
    {
        if (!execucao.padraoOk)
        {
            return "erro no padrao:\n" + formatarErro(execucao.padrao, execucao.erroNoPadrao) + "\n";
        }

        std::string texto;
        texto += "padrao:   " + execucao.padrao + "\n";
        texto += "alfabeto: " + alfabetoComoConjunto(execucao.alfabeto) + "\n";
        texto += "AFN (Thompson):     " + std::to_string(execucao.estadosDoAfn) + " estados, " +
                 std::to_string(execucao.transicoesDoAfn) + " transicoes (" +
                 std::to_string(execucao.transicoesVaziasDoAfn) + " vazias)\n";
        texto += "AFD (subconjuntos): " + std::to_string(execucao.estadosDoAfd) + " estados\n";
        texto += "AFD minimo:         " + std::to_string(execucao.estadosDoMinimo) + " estados (rodadas " +
                 formatarRodadas(execucao.blocosPorRodada) + ")\n";
        texto += "(as contagens do AFD e do minimo incluem o estado de erro quando ele e alcancavel; "
                 "a do AFN nao)\n";

        if (!execucao.respostas.empty())
        {
            texto += "\n";
        }
        for (const RespostaDaCadeia &resposta : execucao.respostas)
        {
            texto += formatarResposta(execucao, resposta);
        }
        return texto;
    }

} // namespace pinglu
