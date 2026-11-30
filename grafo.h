/**
 * @file grafo.h
 * @brief Grafo não direcionado com listas de adjacência.
 *
 * Os vértices são identificados por índices inteiros devolvidos por
 * grafo_add_vertice(). Cada vértice guarda um "tipo" e uma "chave",
 * permitindo modelar grafos com mais de um tipo de entidade
 * (no estudo de caso: alunos e disciplinas, um grafo bipartido).
 *
 * Espaço: O(V + E). Busca em largura (BFS): O(V + E).
 */
#ifndef GRAFO_H
#define GRAFO_H

#include <stddef.h>

typedef struct Grafo Grafo;

Grafo *grafo_criar(void);
void   grafo_destruir(Grafo *g);

/* Cria um vértice e devolve seu índice. */
int    grafo_add_vertice(Grafo *g, int tipo, int chave);

/* Remove o vértice e todas as arestas ligadas a ele. */
void   grafo_remover_vertice(Grafo *g, int v);

/* Cria aresta u--v. Retorna 0 se já existia ou se os índices são inválidos. */
int    grafo_add_aresta(Grafo *g, int u, int v);
int    grafo_remover_aresta(Grafo *g, int u, int v);
int    grafo_existe_aresta(const Grafo *g, int u, int v);

/* Acesso aos vizinhos de v (somente leitura). */
size_t     grafo_grau(const Grafo *g, int v);
const int *grafo_vizinhos(const Grafo *g, int v);

int    grafo_tipo(const Grafo *g, int v);
int    grafo_chave(const Grafo *g, int v);

/* BFS: menor número de arestas entre origem e destino (-1 se inalcançável).
 * Se 'caminho' != NULL, recebe os vértices do caminho (até max_caminho). */
int    grafo_bfs_distancia(const Grafo *g, int origem, int destino,
                           int *caminho, size_t max_caminho, size_t *tam_caminho);

size_t grafo_num_vertices(const Grafo *g);   /* vértices ativos */
size_t grafo_num_arestas(const Grafo *g);

#endif
