# EDCol: framework em C para gerenciar coleções de dados

Trabalho Discente Efetivo (TDE 02) da disciplina **Estrutura de Dados**, curso de Análise e Desenvolvimento de Sistemas, UNIFACEMA (Prof. Nayron Morais Almeida).

**Equipe:** João Marcelo Rocha Nogueira, Pedro Henrique Santos Arruda, Gleidson Sousa Dias, João Gabriel Oliveira Varão Rocha.

O EDCol é uma biblioteca reutilizável que faz o CRUD de uma coleção de dados complexos. Para cada operação, ela usa a estrutura de dados mais eficiente. O estudo de caso é um cadastro de **alunos e disciplinas**.

| Operação | Estrutura | Custo |
|---|---|---|
| Inserir, buscar e remover por matrícula | Tabela hash (encadeamento separado + rehash) | O(1) em média |
| Buscar por nome e listar em ordem alfabética | Árvore binária de busca | O(h) |
| Listar ordenado por média, período etc. | Merge sort | O(n log n) |
| Consultar alunos com média ≥ x | Busca binária (limite inferior) | O(log n) |
| Disciplinas, colegas e grau de conexão | Grafo bipartido + BFS | O(V + E) |

## Estrutura

```
include/   cabeçalhos (API pública de cada módulo)
src/       implementações: hash_table, bst, grafo, ordenacao, busca, colecao
examples/  demo.c: demonstração do CRUD completo
tests/     testes automatizados
bench/     benchmark: análise experimental
```

## Compilar e executar

Requer `gcc` (ou `clang`) e `make`. No Windows, use MinGW ou WSL.

```bash
make          # compila a biblioteca (build/libedcol.a) e os programas
make demo     # roda a demonstração
make test     # roda os testes
make bench    # roda o benchmark
```

## Exemplo de uso

```c
#include "colecao.h"

Colecao *c = colecao_criar();
Aluno a = {2026010, "Mariana Costa", "ADS", 2, 8.7f};
colecao_inserir(c, &a);

Aluno *x = colecao_buscar_matricula(c, 2026010);   /* tabela hash */
Aluno *y = colecao_buscar_nome(c, "Mariana Costa"); /* BST */

colecao_add_disciplina(c, 101, "Estrutura de Dados");
colecao_matricular(c, 2026010, 101);                /* grafo */

size_t n;
Aluno **ranking = colecao_listar_ordenado(c, ORDEM_MEDIA_DESC, &n);
free(ranking);
colecao_destruir(c);
```

Os resultados de uma execução do benchmark estão em `resultados_benchmark.txt`.
