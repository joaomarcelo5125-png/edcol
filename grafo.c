/**
 * @file grafo.c
 * @brief Grafo não direcionado com listas de adjacência dinâmicas.
 *
 * Cada vértice mantém um vetor redimensionável de vizinhos. A remoção
 * de vértices é "lógica" (o índice fica inativo e não é reutilizado),
 * o que mantém estáveis os índices guardados por outras estruturas.
 */
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

typedef struct {
    int    ativo;
    int    tipo;
    int    chave;
    int   *adj;
    size_t grau, cap;
} Vertice;

struct Grafo {
    Vertice *v;
    size_t   n, cap;       /* n = vértices criados (inclui inativos) */
    size_t   ativos;
    size_t   arestas;
};

static int valido(const Grafo *g, int v) {
    return v >= 0 && (size_t)v < g->n && g->v[v].ativo;
}

Grafo *grafo_criar(void) {
    Grafo *g = calloc(1, sizeof *g);
    return g;
}

void grafo_destruir(Grafo *g) {
    if (!g) return;
    for (size_t i = 0; i < g->n; i++) free(g->v[i].adj);
    free(g->v);
    free(g);
}

int grafo_add_vertice(Grafo *g, int tipo, int chave) {
    if (g->n == g->cap) {
        size_t nc = g->cap ? g->cap * 2 : 16;
        Vertice *nv = realloc(g->v, nc * sizeof *nv);
        if (!nv) return -1;
        g->v = nv;
        g->cap = nc;
    }
    Vertice *x = &g->v[g->n];
    x->ativo = 1; x->tipo = tipo; x->chave = chave;
    x->adj = NULL; x->grau = x->cap = 0;
    g->ativos++;
    return (int)g->n++;
}

static int adj_push(Vertice *x, int w) {
    if (x->grau == x->cap) {
        size_t nc = x->cap ? x->cap * 2 : 4;
        int *na = realloc(x->adj, nc * sizeof *na);
        if (!na) return 0;
        x->adj = na;
        x->cap = nc;
    }
    x->adj[x->grau++] = w;
    return 1;
}

/* Remove w da lista de x trocando pelo último elemento: O(grau). */
static int adj_remove(Vertice *x, int w) {
    for (size_t i = 0; i < x->grau; i++)
        if (x->adj[i] == w) { x->adj[i] = x->adj[--x->grau]; return 1; }
    return 0;
}

int grafo_existe_aresta(const Grafo *g, int u, int w) {
    if (!valido(g, u) || !valido(g, w)) return 0;
    /* percorre a menor das duas listas */
    const Vertice *a = &g->v[u], *b = &g->v[w];
    if (b->grau < a->grau) { const Vertice *t = a; a = b; b = t; int tw = u; u = w; w = tw; }
    for (size_t i = 0; i < a->grau; i++) if (a->adj[i] == w) return 1;
    return 0;
}

int grafo_add_aresta(Grafo *g, int u, int w) {
    if (u == w || !valido(g, u) || !valido(g, w)) return 0;
    if (grafo_existe_aresta(g, u, w)) return 0;
    if (!adj_push(&g->v[u], w)) return 0;
    if (!adj_push(&g->v[w], u)) { adj_remove(&g->v[u], w); return 0; }
    g->arestas++;
    return 1;
}

int grafo_remover_aresta(Grafo *g, int u, int w) {
    if (!valido(g, u) || !valido(g, w)) return 0;
    if (!adj_remove(&g->v[u], w)) return 0;
    adj_remove(&g->v[w], u);
    g->arestas--;
    return 1;
}

void grafo_remover_vertice(Grafo *g, int v) {
    if (!valido(g, v)) return;
    Vertice *x = &g->v[v];
    for (size_t i = 0; i < x->grau; i++) adj_remove(&g->v[x->adj[i]], v);
    g->arestas -= x->grau;
    free(x->adj);
    x->adj = NULL; x->grau = x->cap = 0; x->ativo = 0;
    g->ativos--;
}

size_t grafo_grau(const Grafo *g, int v)            { return valido(g, v) ? g->v[v].grau : 0; }
const int *grafo_vizinhos(const Grafo *g, int v)    { return valido(g, v) ? g->v[v].adj : NULL; }
int grafo_tipo(const Grafo *g, int v)               { return valido(g, v) ? g->v[v].tipo : -1; }
int grafo_chave(const Grafo *g, int v)              { return valido(g, v) ? g->v[v].chave : -1; }
size_t grafo_num_vertices(const Grafo *g)           { return g->ativos; }
size_t grafo_num_arestas(const Grafo *g)            { return g->arestas; }

/*
 * Busca em largura (BFS). Explora o grafo em "camadas": primeiro os
 * vizinhos da origem, depois os vizinhos dos vizinhos etc. Por isso a
 * primeira vez que o destino é alcançado corresponde ao menor caminho
 * (em número de arestas). O vetor 'pai' permite reconstruir o caminho.
 */
int grafo_bfs_distancia(const Grafo *g, int origem, int destino,
                        int *caminho, size_t max_caminho, size_t *tam_caminho) {
    if (tam_caminho) *tam_caminho = 0;
    if (!valido(g, origem) || !valido(g, destino)) return -1;

    int *dist = malloc(g->n * sizeof *dist);
    int *pai  = malloc(g->n * sizeof *pai);
    int *fila = malloc(g->n * sizeof *fila);
    if (!dist || !pai || !fila) { free(dist); free(pai); free(fila); return -1; }
    for (size_t i = 0; i < g->n; i++) { dist[i] = -1; pai[i] = -1; }

    size_t ini = 0, fim = 0;
    dist[origem] = 0;
    fila[fim++] = origem;
    while (ini < fim && dist[destino] < 0) {
        int u = fila[ini++];
        const Vertice *x = &g->v[u];
        for (size_t i = 0; i < x->grau; i++) {
            int w = x->adj[i];
            if (dist[w] < 0) {
                dist[w] = dist[u] + 1;
                pai[w] = u;
                fila[fim++] = w;
            }
        }
    }

    int d = dist[destino];
    if (d >= 0 && caminho && tam_caminho) {
        /* reconstrói o caminho do destino até a origem e inverte */
        size_t k = 0;
        for (int v = destino; v != -1 && k < max_caminho; v = pai[v]) caminho[k++] = v;
        for (size_t i = 0; i < k / 2; i++) {
            int t = caminho[i]; caminho[i] = caminho[k - 1 - i]; caminho[k - 1 - i] = t;
        }
        *tam_caminho = k;
    }
    free(dist); free(pai); free(fila);
    return d;
}
