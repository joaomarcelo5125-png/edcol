CC      ?= gcc
CFLAGS  ?= -std=c99 -O2 -Wall -Wextra -pedantic
INCLUDE  = -Iinclude
SRC      = src/aluno.c src/hash_table.c src/bst.c src/grafo.c \
           src/ordenacao.c src/busca.c src/colecao.c
OBJ      = $(SRC:src/%.c=build/%.o)

.PHONY: all demo test bench clean

all: build/libedcol.a build/demo build/testes build/benchmark

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

build/libedcol.a: $(OBJ)
	ar rcs $@ $^

build/demo: examples/demo.c build/libedcol.a
	$(CC) $(CFLAGS) $(INCLUDE) $< build/libedcol.a -o $@

build/testes: tests/testes.c build/libedcol.a
	$(CC) $(CFLAGS) $(INCLUDE) $< build/libedcol.a -o $@

build/benchmark: bench/benchmark.c build/libedcol.a
	$(CC) $(CFLAGS) $(INCLUDE) $< build/libedcol.a -o $@

build:
	mkdir -p build

demo: build/demo
	./build/demo

test: build/testes
	./build/testes

bench: build/benchmark
	./build/benchmark

clean:
	rm -rf build
