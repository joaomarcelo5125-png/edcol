/**
 * @file colecao.c
 * @brief Implementação da fachada Colecao, que integra as estruturas.
 *
 * Invariantes mantidos a cada operação:
 *  - todo aluno armazenado está na tabela hash (dona da memória) e na BST;
 *  - todo aluno possui um vértice no grafo;
 *  - o vetor ordenado em cache só é usado se 'cache_valido' for 1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "colecao.h"
#include "hash_table.h"
#include "bst.h"
#include "grafo.h"
#include "ordenacao.h"
#include "busca.h"

enum { V_ALUNO = 0, V_DISCIPLINA = 1 };

typedef struct {
    int  codigo;
    char nome[64];
    int  vertice;
} Disciplina;

struct Colecao {
    HashTable *por_matricula;   /* matricula -> Aluno*       */
    Bst       *por_nome;        /* Aluno* ordenados por nome */
    Grafo     *relacoes;        /* alunos <-> disciplinas    */
    HashTable *vertice_aluno;   /* matricula -> vértice + 1  */
    HashTable *disciplinas;     /* codigo -> Disciplina*     */

    Aluno    **cache;           /* vetor ordenado por média (desc.) */
    size_t     cache_n;
    int        cache_valido;
};

/* Guarda índices de vértice como ponteiros (somando 1 para não virar NULL). */
#define IDX2PTR(i) ((void *)(intptr_t)((i) + 1))
#define PTR2IDX(p) ((int)(intptr_t)(p) - 1)

/* Comparador da BST: itens são Aluno* (não Aluno**). */
static int bst_cmp_aluno(const void *a, const void *b) {
    return aluno_cmp_nome(&a, &b);
}
/* Busca na BST só pelo nome: chave é const char*. */
static int bst_cmp_nome_chave(const void *chave, const void *item) {
    return strcmp((const char *)chave, ((const Aluno *)item)->nome);
}

Colecao *colecao_criar(void) {
    Colecao *c = calloc(1, sizeof *c);
    if (!c) return NULL;
    c->por_matricula = ht_criar(64);
    c->por_nome      = bst_criar(bst_cmp_aluno);
    c->relacoes      = grafo_criar();
    c->vertice_aluno = ht_criar(64);
    c->disciplinas   = ht_criar(16);
    if (!c->por_matricula || !c->por_nome || !c->relacoes ||
        !c->vertice_aluno || !c->disciplinas) {
        colecao_destruir(c);
        return NULL;
    }
    return c;
}

void colecao_destruir(Colecao *c) {
    if (!c) return;
    bst_destruir(c->por_nome);
    grafo_destruir(c->relacoes);
    ht_destruir(c->vertice_aluno, NULL);
    ht_destruir(c->disciplinas, free);
    ht_destruir(c->por_matricula, free);   /* libera os Aluno* */
    free(c->cache);
    free(c);
}

/* ======================= CRUD ======================= */

ColStatus colecao_inserir(Colecao *c, const Aluno *a) {
    if (!a || a->nome[0] == '\0') return COL_ERRO_INVALIDO;
    if (ht_buscar(c->por_matricula, a->matricula)) return COL_ERRO_DUPLICADO;

    Aluno *novo = malloc(sizeof *novo);
    if (!novo) return COL_ERRO_MEMORIA;
    *novo = *a;

    int v = grafo_add_vertice(c->relacoes, V_ALUNO, a->matricula);
    if (v < 0 || !ht_inserir(c->por_matricula, novo->matricula, novo)) {
        free(novo);
        return COL_ERRO_MEMORIA;
    }
    bst_inserir(c->por_nome, novo);
    ht_inserir(c->vertice_aluno, novo->matricula, IDX2PTR(v));
    c->cache_valido = 0;
    return COL_OK;
}

Aluno *colecao_buscar_matricula(const Colecao *c, int matricula) {
    return ht_buscar(c->por_matricula, matricula);           /* O(1) */
}

Aluno *colecao_buscar_nome(const Colecao *c, const char *nome) {
    return bst_buscar(c->por_nome, nome, bst_cmp_nome_chave); /* O(h) */
}

ColStatus colecao_atualizar(Colecao *c, int matricula, const Aluno *novos) {
    Aluno *a = ht_buscar(c->por_matricula, matricula);
    if (!a) return COL_ERRO_NAO_ENCONTRADO;
    /* a matrícula é a chave primária e não pode ser alterada */
    if (novos->matricula != matricula || novos->nome[0] == '\0')
        return COL_ERRO_INVALIDO;

    int mudou_nome = strcmp(a->nome, novos->nome) != 0;
    if (mudou_nome) bst_remover(c->por_nome, a);   /* sai da posição antiga */
    *a = *novos;
    if (mudou_nome) bst_inserir(c->por_nome, a);   /* entra na posição nova */
    c->cache_valido = 0;
    return COL_OK;
}

ColStatus colecao_remover(Colecao *c, int matricula) {
    Aluno *a = ht_buscar(c->por_matricula, matricula);
    if (!a) return COL_ERRO_NAO_ENCONTRADO;

    bst_remover(c->por_nome, a);
    void *pv = ht_remover(c->vertice_aluno, matricula);
    if (pv) grafo_remover_vertice(c->relacoes, PTR2IDX(pv));
    ht_remover(c->por_matricula, matricula);
    free(a);
    c->cache_valido = 0;
    return COL_OK;
}

size_t colecao_tamanho(const Colecao *c) { return ht_tamanho(c->por_matricula); }

/* ======================= Listagens ======================= */

/* Copia os alunos da tabela hash para um vetor novo. */
static Aluno **copiar_alunos(const Colecao *c, size_t *n) {
    *n = ht_tamanho(c->por_matricula);
    Aluno **v = malloc((*n ? *n : 1) * sizeof *v);
    if (v) ht_valores(c->por_matricula, (void **)v);
    return v;
}

Aluno **colecao_listar_ordenado(Colecao *c, CampoOrdem campo, size_t *n) {
    Aluno **v = copiar_alunos(c, n);
    if (!v) return NULL;
    CmpFn cmp = aluno_cmp_matricula;
    switch (campo) {
        case ORDEM_MATRICULA:  cmp = aluno_cmp_matricula;  break;
        case ORDEM_NOME:       cmp = aluno_cmp_nome;       break;
        case ORDEM_MEDIA_DESC: cmp = aluno_cmp_media_desc; break;
        case ORDEM_PERIODO:    cmp = aluno_cmp_periodo;    break;
    }
    /* Merge sort: O(n log n) garantido e estável — ordenar por período
     * preserva a ordem anterior entre alunos do mesmo período. */
    ord_merge_sort((void **)v, *n, cmp);
    return v;
}

typedef struct { void (*f)(Aluno *, void *); void *ctx; } Ponte;
static void ponte_visitar(void *item, void *ctx) {
    Ponte *p = ctx;
    p->f((Aluno *)item, p->ctx);
}

void colecao_para_cada_por_nome(const Colecao *c, void (*visitar)(Aluno *, void *), void *ctx) {
    Ponte p = { visitar, ctx };
    bst_em_ordem(c->por_nome, ponte_visitar, &p);
}

/* Na ordem decrescente de média, os alunos com média >= x formam um
 * prefixo do vetor. O limite inferior encontra o fim desse prefixo. */
static int cmp_media_minima(const void *chave, const void *elem) {
    float x = *(const float *)chave;
    return ((const Aluno *)elem)->media >= x ? 1 : -1;
}

Aluno **colecao_media_minima(Colecao *c, float media_min, size_t *n) {
    if (!c->cache_valido) {                 /* reordena só se algo mudou */
        free(c->cache);
        c->cache = colecao_listar_ordenado(c, ORDEM_MEDIA_DESC, &c->cache_n);
        if (!c->cache) { *n = 0; return NULL; }
        c->cache_valido = 1;
    }
    size_t k = busca_limite_inferior((void *const *)c->cache, c->cache_n,
                                     &media_min, cmp_media_minima);
    Aluno **res = malloc((k ? k : 1) * sizeof *res);
    if (!res) { *n = 0; return NULL; }
    memcpy(res, c->cache, k * sizeof *res);
    *n = k;
    return res;
}

/* ======================= Grafo ======================= */

ColStatus colecao_add_disciplina(Colecao *c, int codigo, const char *nome) {
    if (ht_buscar(c->disciplinas, codigo)) return COL_ERRO_DUPLICADO;
    Disciplina *d = malloc(sizeof *d);
    if (!d) return COL_ERRO_MEMORIA;
    d->codigo = codigo;
    snprintf(d->nome, sizeof d->nome, "%s", nome);
    d->vertice = grafo_add_vertice(c->relacoes, V_DISCIPLINA, codigo);
    if (d->vertice < 0 || !ht_inserir(c->disciplinas, codigo, d)) {
        free(d);
        return COL_ERRO_MEMORIA;
    }
    return COL_OK;
}

static int vertice_do_aluno(const Colecao *c, int matricula) {
    void *p = ht_buscar(c->vertice_aluno, matricula);
    return p ? PTR2IDX(p) : -1;
}

ColStatus colecao_matricular(Colecao *c, int matricula, int cod) {
    int va = vertice_do_aluno(c, matricula);
    Disciplina *d = ht_buscar(c->disciplinas, cod);
    if (va < 0 || !d) return COL_ERRO_NAO_ENCONTRADO;
    return grafo_add_aresta(c->relacoes, va, d->vertice) ? COL_OK : COL_ERRO_DUPLICADO;
}

ColStatus colecao_desmatricular(Colecao *c, int matricula, int cod) {
    int va = vertice_do_aluno(c, matricula);
    Disciplina *d = ht_buscar(c->disciplinas, cod);
    if (va < 0 || !d) return COL_ERRO_NAO_ENCONTRADO;
    return grafo_remover_aresta(c->relacoes, va, d->vertice) ? COL_OK : COL_ERRO_NAO_ENCONTRADO;
}

size_t colecao_disciplinas_do_aluno(const Colecao *c, int matricula, int *saida, size_t max) {
    int va = vertice_do_aluno(c, matricula);
    if (va < 0) return 0;
    size_t g = grafo_grau(c->relacoes, va), k = 0;
    const int *viz = grafo_vizinhos(c->relacoes, va);
    for (size_t i = 0; i < g && k < max; i++)
        saida[k++] = grafo_chave(c->relacoes, viz[i]);
    return k;
}

/* Colegas = vizinhos a distância 2 (aluno -> disciplina -> aluno).
 * Uma tabela hash temporária evita repetir quem divide várias disciplinas. */
size_t colecao_colegas(const Colecao *c, int matricula, int *saida, size_t max) {
    int va = vertice_do_aluno(c, matricula);
    if (va < 0) return 0;
    HashTable *vistos = ht_criar(32);
    if (!vistos) return 0;
    size_t k = 0;
    const int *discs = grafo_vizinhos(c->relacoes, va);
    size_t nd = grafo_grau(c->relacoes, va);
    for (size_t i = 0; i < nd; i++) {
        const int *alunos = grafo_vizinhos(c->relacoes, discs[i]);
        size_t na = grafo_grau(c->relacoes, discs[i]);
        for (size_t j = 0; j < na && k < max; j++) {
            int outro = grafo_chave(c->relacoes, alunos[j]);
            if (outro != matricula && ht_inserir(vistos, outro, IDX2PTR(0)))
                saida[k++] = outro;
        }
    }
    ht_destruir(vistos, NULL);
    return k;
}

/* No grafo bipartido, cada "salto" entre alunos passa por uma disciplina,
 * logo o grau de conexão é a distância BFS dividida por 2. */
int colecao_grau_conexao(const Colecao *c, int mat_a, int mat_b) {
    int va = vertice_do_aluno(c, mat_a), vb = vertice_do_aluno(c, mat_b);
    if (va < 0 || vb < 0) return -1;
    int d = grafo_bfs_distancia(c->relacoes, va, vb, NULL, 0, NULL);
    return d < 0 ? -1 : d / 2;
}

const char *colecao_nome_disciplina(const Colecao *c, int codigo) {
    Disciplina *d = ht_buscar(c->disciplinas, codigo);
    return d ? d->nome : "?";
}

void colecao_estatisticas(const Colecao *c) {
    printf("  Alunos: %zu | Fator de carga da hash: %.2f | Altura da BST: %d\n",
           colecao_tamanho(c), ht_fator_carga(c->por_matricula), bst_altura(c->por_nome));
    printf("  Grafo: %zu vertices, %zu arestas\n",
           grafo_num_vertices(c->relacoes), grafo_num_arestas(c->relacoes));
}
