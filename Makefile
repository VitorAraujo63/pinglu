.PHONY: verificar regex afd afn determinizar minimizar pinglu sistema limpar

# O comando único que docs/01_recorte.md § "O comando único" e a Tarefa 3
# do módulo 1 pedem: um jeito só de reconstruir e rodar os casos
# existentes. O comando continua sendo o mesmo; o que ele faz por baixo
# cresce a cada módulo.
#
#   make verificar   roda tudo: a consistência léxica dos exemplos
#                    (scripts/verificar.py), as demonstrações dos módulos
#                    02, 03, 04, 05 e 06, que saem com código 1 se qualquer
#                    caso divergir do esperado, e o próprio programa pinglu
#                    numa execução que aceita e noutra que recusa o pattern.
#   make regex       só a demonstração do analisador de expressões (02).
#   make afd         só a demonstração dos autômatos determinísticos (03).
#   make afn         só a demonstração do AFN e da bateria à mão (04).
#   make determinizar só a demonstração do módulo 05: construção de
#                    subconjuntos, minimização, comparação das três máquinas
#                    e explosão de estados.
#   make minimizar   o mesmo que make determinizar.
#   make pinglu      compila o sistema integrado, build/pinglu:
#                    ./build/pinglu "(a|b)*c" ababac abab
#   make sistema     só a demonstração do sistema integrado (06): o
#                    pipeline inteiro, do texto do pattern à resposta.
#   make limpar      apaga build/.
#
# Os avisos do compilador são tratados como erro (-Werror): um aviso que
# ninguém lê hoje vira defeito silencioso depois.

CXX      ?= g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -Iinclude

build/02_demo: src/02_regex_pinglu.cpp include/02_regex_pinglu.h demos/02_demo.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/02_regex_pinglu.cpp demos/02_demo.cpp -o $@

build/03_demo: src/03_afd.cpp include/03_afd.h demos/03_demo.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/03_afd.cpp demos/03_demo.cpp -o $@

# A demonstração do 04 usa as máquinas feitas à mão do 03 como referência,
# por isso liga os três módulos. A bateria (exemplos/07_casos_afn.txt) também é
# dependência: mudar um caso refaz o alvo.
build/04_demo: src/02_regex_pinglu.cpp include/02_regex_pinglu.h src/03_afd.cpp include/03_afd.h src/04_afn.cpp include/04_afn.h demos/04_demo.cpp exemplos/07_casos_afn.txt
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/02_regex_pinglu.cpp src/03_afd.cpp src/04_afn.cpp demos/04_demo.cpp -o $@

# O 05 determiniza o AFN do 04, minimiza o resultado e se compara com as
# máquinas feitas à mão do 03.
build/05_demo: src/02_regex_pinglu.cpp include/02_regex_pinglu.h src/03_afd.cpp include/03_afd.h src/04_afn.cpp include/04_afn.h src/05_determinizacao.cpp include/05_determinizacao.h src/05_minimizacao.cpp include/05_minimizacao.h demos/05_demo.cpp exemplos/07_casos_afn.txt
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/02_regex_pinglu.cpp src/03_afd.cpp src/04_afn.cpp src/05_determinizacao.cpp src/05_minimizacao.cpp demos/05_demo.cpp -o $@

# O sistema integrado liga todos os módulos: cada etapa consome a saída da
# anterior. O programa (src/pinglu.cpp) e a demonstração (demos/06_demo.cpp)
# usam o mesmo pipeline, src/06_sistema.cpp.
SISTEMA_SRC := src/02_regex_pinglu.cpp src/03_afd.cpp src/04_afn.cpp src/05_determinizacao.cpp src/05_minimizacao.cpp src/06_sistema.cpp
SISTEMA_H   := include/02_regex_pinglu.h include/03_afd.h include/04_afn.h include/05_determinizacao.h include/05_minimizacao.h include/06_sistema.h

build/pinglu: $(SISTEMA_SRC) $(SISTEMA_H) src/pinglu.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SISTEMA_SRC) src/pinglu.cpp -o $@

build/06_demo: $(SISTEMA_SRC) $(SISTEMA_H) demos/06_demo.cpp exemplos/07_casos_afn.txt
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SISTEMA_SRC) demos/06_demo.cpp -o $@

regex: build/02_demo
	./build/02_demo

afd: build/03_demo
	./build/03_demo

afn: build/04_demo
	./build/04_demo

determinizar: build/05_demo
	./build/05_demo

minimizar: determinizar

pinglu: build/pinglu

sistema: build/06_demo
	./build/06_demo

# As duas últimas linhas rodam o programa como quem o usa: o pattern da
# atividade tem de sair com código 0, e um pattern malformado, com código 1
# (o `!` inverte: a linha falha se o programa ACEITAR o pattern malformado).
verificar: build/02_demo build/03_demo build/04_demo build/05_demo build/06_demo build/pinglu
	python3 scripts/verificar.py
	./build/02_demo
	./build/03_demo
	./build/04_demo
	./build/05_demo
	./build/06_demo
	./build/pinglu "(a|b)*c" ababac abab
	! ./build/pinglu "(a|b*c" ababac

limpar:
	rm -rf build
