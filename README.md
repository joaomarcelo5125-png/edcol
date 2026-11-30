# EDCol: framework em C para gerenciar coleções de dados

Trabalho Discente Efetivo (TDE 02) da disciplina **Estrutura de Dados**, curso de Análise e Desenvolvimento de Sistemas, UNIFACEMA (Prof. Nayron Morais Almeida).

**Equipe:** João Marcelo Rocha Nogueira, Pedro Henrique Santos Arruda, Gleidson Sousa Dias, João Gabriel Oliveira Varão Rocha, Davi Paulino Moraes de Souza Santos.

O EDCol é uma biblioteca reutilizável que faz o CRUD de uma coleção de dados complexos. Para cada operação, ela usa a estrutura de dados mais eficiente. O estudo de caso é um cadastro de **alunos e disciplinas**.

| Operação | Estrutura | Custo |
|---|---|---|
| Inserir, buscar e remover por matrícula | Tabela hash (encadeamento separado + rehash) | O(1) em média |
| Buscar por nome e listar em ordem alfabética | Árvore binária de busca | O(h) |
| Listar ordenado por média, período etc. | Merge sort | O(n log n) |
| Consultar alunos com média ≥ x | Busca binária (limite inferior) | O(log n) |
| Disciplinas, colegas e grau de conexão | Grafo bipartido + BFS | O(V + E) |

## Contribuições dos membros

Todos participaram da definição da arquitetura, da revisão do código e da redação final do relatório.

| Membro | Contribuição |
|---|---|
| João Marcelo Rocha Nogueira | Implementação da tabela hash (dispersão, tratamento de colisões e redimensionamento) e da fachada Colecao, que integra os módulos; redação da seção de Metodologia. |
| Pedro Henrique Santos Arruda | Implementação da árvore binária de busca (inserção, busca, remoção e percursos) e dos métodos de busca sequencial, binária e limite inferior; redação da Introdução. |
| Gleidson Sousa Dias | Implementação dos algoritmos de ordenação (insertion sort, merge sort e quick sort) e do programa de benchmark; coleta e organização dos dados experimentais; redação de Resultados e Discussões. |
| João Gabriel Oliveira Varão Rocha | Implementação do grafo e da busca em largura, do programa de demonstração e dos testes automatizados; organização do repositório; redação da Conclusão e normalização do relatório segundo a ABNT. |
| Davi Paulino Moraes de Souza Santos | Revisão do código-fonte e dos comentários, apoio na execução dos testes e do benchmark, conferência dos resultados apresentados nas tabelas e revisão final do texto do relatório. |

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `aluno.h` / `aluno.c` | tipo de dado gerenciado (Aluno) e comparadores |
| `hash_table.h` / `hash_table.c` | tabela hash com encadeamento separado e rehash |
| `bst.h` / `bst.c` | árvore binária de busca |
| `grafo.h` / `grafo.c` | grafo com listas de adjacência e BFS |
| `ordenacao.h` / `ordenacao.c` | insertion sort, merge sort e quick sort |
| `busca.h` / `busca.c` | busca sequencial, busca binária e limite inferior |
| `colecao.h` / `colecao.c` | fachada que integra todas as estruturas |
| `demo.c` | demonstração do CRUD completo |
| `testes.c` | testes automatizados |
| `benchmark.c` | análise experimental de desempenho |

## Compilar e executar

Requer `gcc` (ou `clang`) e `make`. No Windows, use MinGW ou WSL.

Sem `make`, compile direto: `gcc -std=c99 -O2 -I. demo.c aluno.c hash_table.c bst.c grafo.c ordenacao.c busca.c colecao.c -o demo`

```bash
make          # compila os programas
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
