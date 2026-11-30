# Makefile do framework EDCol (todos os arquivos na mesma pasta)
CC      ?= gcc
CFLAGS  ?= -std=c99 -O2 -Wall -Wextra -pedantic
LIB_SRC  = aluno.c hash_table.c bst.c grafo.c ordenacao.c busca.c colecao.c

.PHONY: all demo test bench clean

all: demo_edcol testes_edcol benchmark_edcol

demo_edcol: demo.c $(LIB_SRC)
	$(CC) $(CFLAGS) -I. demo.c $(LIB_SRC) -o $@

testes_edcol: testes.c $(LIB_SRC)
	$(CC) $(CFLAGS) -I. testes.c $(LIB_SRC) -o $@

benchmark_edcol: benchmark.c $(LIB_SRC)
	$(CC) $(CFLAGS) -I. benchmark.c $(LIB_SRC) -o $@

demo: demo_edcol
	./demo_edcol

test: testes_edcol
	./testes_edcol

bench: benchmark_edcol
	./benchmark_edcol

clean:
	rm -f demo_edcol testes_edcol benchmark_edcol
