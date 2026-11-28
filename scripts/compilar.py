#!/usr/bin/env python3
"""
compilar.py — o mesmo que o Makefile, sem depender do sistema operacional.

O Makefile exige `make` e um shell POSIX (`mkdir -p`, `rm -rf`, `./build/...`,
`!`), e no prompt comum do Windows nada disso existe. Este script faz o mesmo
trabalho só com Python e o compilador C++: cria pastas, apaga arquivos e chama
os programas pela biblioteca padrão do Python, e nunca passa por um shell. Por
isso roda igual no Linux, no macOS, no Windows (cmd, PowerShell 5.1 e 7) e no
MSYS2.

Uso (da raiz do repositório ou de qualquer pasta):

    python scripts/compilar.py verificar      roda todos os testes
    python scripts/compilar.py regex          só o 02 (analisador de expressões)
    python scripts/compilar.py afd            só o 03 (AFDs feitos à mão)
    python scripts/compilar.py afn            só o 04 (Thompson e a bateria à mão)
    python scripts/compilar.py determinizar   só o 05 (subconjuntos, mínimo, explosão)
    python scripts/compilar.py minimizar      o mesmo que determinizar
    python scripts/compilar.py sistema        só o 06 (o pipeline integrado)
    python scripts/compilar.py pinglu         só compila o programa, build/pinglu
    python scripts/compilar.py limpar         apaga build/

Sem argumento, roda `verificar`. O compilador é o da variável de ambiente CXX
ou, sem ela, `g++`. Os alvos e as dependências são os do Makefile: um alvo só é
recompilado quando algum arquivo de que ele depende é mais novo que ele.

Sai com código 0 se tudo conferiu e com código 1 no primeiro passo que falhar.
"""

import os
import shutil
import subprocess
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
BUILD = RAIZ / "build"

# No Windows o g++ grava `nome.exe`; nos outros sistemas, `nome`.
SUFIXO = ".exe" if os.name == "nt" else ""

CXX = os.environ.get("CXX", "g++")
CXXFLAGS = ["-std=c++20", "-Wall", "-Wextra", "-Werror", "-Iinclude"]

# Cada alvo: as fontes que vão para o compilador e os arquivos de que ele
# depende além delas (cabeçalhos e a bateria). Espelha o Makefile.
SISTEMA_SRC = [
    "src/02_regex_pinglu.cpp", "src/03_afd.cpp", "src/04_afn.cpp",
    "src/05_determinizacao.cpp", "src/05_minimizacao.cpp", "src/06_sistema.cpp",
]
SISTEMA_H = [
    "include/02_regex_pinglu.h", "include/03_afd.h", "include/04_afn.h",
    "include/05_determinizacao.h", "include/05_minimizacao.h", "include/06_sistema.h",
]
BATERIA = "exemplos/07_casos_afn.txt"

ALVOS = {
    "02_demo": (
        ["src/02_regex_pinglu.cpp", "demos/02_demo.cpp"],
        ["include/02_regex_pinglu.h"],
    ),
    "03_demo": (
        ["src/03_afd.cpp", "demos/03_demo.cpp"],
        ["include/03_afd.h"],
    ),
    "04_demo": (
        ["src/02_regex_pinglu.cpp", "src/03_afd.cpp", "src/04_afn.cpp", "demos/04_demo.cpp"],
        ["include/02_regex_pinglu.h", "include/03_afd.h", "include/04_afn.h", BATERIA],
    ),
    "05_demo": (
        ["src/02_regex_pinglu.cpp", "src/03_afd.cpp", "src/04_afn.cpp",
         "src/05_determinizacao.cpp", "src/05_minimizacao.cpp", "demos/05_demo.cpp"],
        ["include/02_regex_pinglu.h", "include/03_afd.h", "include/04_afn.h",
         "include/05_determinizacao.h", "include/05_minimizacao.h", BATERIA],
    ),
    "06_demo": (SISTEMA_SRC + ["demos/06_demo.cpp"], SISTEMA_H + [BATERIA]),
    "pinglu": (SISTEMA_SRC + ["src/pinglu.cpp"], SISTEMA_H),
}


class Falha(Exception):
    """Um passo que não conferiu; a mensagem diz qual."""


def executavel(nome):
    return BUILD / (nome + SUFIXO)


def desatualizado(nome):
    saida = executavel(nome)
    if not saida.exists():
        return True
    fontes, extras = ALVOS[nome]
    instante = saida.stat().st_mtime
    return any((RAIZ / f).stat().st_mtime > instante for f in fontes + extras)


def compilar(nome):
    if not desatualizado(nome):
        return
    if shutil.which(CXX) is None:
        raise Falha(f"compilador '{CXX}' não encontrado no PATH (defina CXX ou instale o g++)")
    BUILD.mkdir(exist_ok=True)
    fontes, _ = ALVOS[nome]
    comando = [CXX, *CXXFLAGS, *fontes, "-o", str(executavel(nome))]
    print(" ".join(legivel(a) for a in comando), flush=True)
    if subprocess.run(comando, cwd=RAIZ).returncode != 0:
        raise Falha(f"a compilação de {nome} falhou")


def legivel(argumento):
    """Caminho dentro do repositório vira relativo; padrão com operador ganha aspas."""
    caminho = Path(argumento)
    if caminho.is_absolute() and RAIZ in caminho.parents:
        return caminho.relative_to(RAIZ).as_posix()
    if not argumento or any(c in argumento for c in " |*()"):
        return f'"{argumento}"'
    return argumento


def rodar(comando, esperado=0):
    """Roda sem shell, da raiz, e exige o código de saída esperado."""
    print(" ".join(legivel(a) for a in comando), flush=True)
    codigo = subprocess.run(comando, cwd=RAIZ).returncode
    if codigo != esperado:
        raise Falha(f"{Path(comando[0]).name} saiu com código {codigo}, esperado {esperado}")


def demo(nome):
    compilar(nome)
    rodar([str(executavel(nome))])


def verificar():
    for nome in ALVOS:
        compilar(nome)
    rodar([sys.executable, "scripts/verificar.py"])
    for nome in ["02_demo", "03_demo", "04_demo", "05_demo", "06_demo"]:
        rodar([str(executavel(nome))])
    # O programa chamado como quem o usa: o padrão da atividade sai com
    # código 0, e um padrão malformado, com código 1 (padrão recusado).
    rodar([str(executavel("pinglu")), "(a|b)*c", "ababac", "abab"], esperado=0)
    rodar([str(executavel("pinglu")), "(a|b*c", "ababac"], esperado=1)


def limpar():
    shutil.rmtree(BUILD, ignore_errors=True)


COMANDOS = {
    "verificar": verificar,
    "regex": lambda: demo("02_demo"),
    "afd": lambda: demo("03_demo"),
    "afn": lambda: demo("04_demo"),
    "determinizar": lambda: demo("05_demo"),
    "minimizar": lambda: demo("05_demo"),
    "sistema": lambda: demo("06_demo"),
    "pinglu": lambda: compilar("pinglu"),
    "limpar": limpar,
}


def main(argv):
    pedidos = argv or ["verificar"]
    desconhecidos = [p for p in pedidos if p not in COMANDOS]
    if desconhecidos:
        print(f"alvo desconhecido: {', '.join(desconhecidos)}", file=sys.stderr)
        print(f"alvos: {', '.join(COMANDOS)}", file=sys.stderr)
        return 2
    try:
        for pedido in pedidos:
            COMANDOS[pedido]()
    except Falha as falha:
        print(f"\nFALHOU: {falha}", file=sys.stderr)
        return 1
    if "verificar" in pedidos:
        print("\nverificar: todos os passos conferiram.")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
