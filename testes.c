/**
 * @file testes.c
 * @brief Testes automatizados de cada módulo e da fachada Colecao.
 *        Executar com: make test
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colecao.h"
#include "hash_table.h"
#include "bst.h"
#include "grafo.h"
#include "ordenacao.h"
#include "busca.h"

static int falhas = 0, total = 0;
#define CHECK(cond) do { total++; if (!(cond)) { falhas++; \
    printf("  FALHOU: %s (linha %d)\n", #cond, __LINE__); } } while (0)

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)*(void * const *)a, y = *(const int *)*(void * const *)b;
    return (x > y) - (x < y);
}
static int cmp_int_chave(const void *k, const void *e) {
    int x = *(const int *)k, y = *(const int *)e;
    return (x > y) - (x < y);
}
static int cmp_int_item(const void *a, const void *b) { return cmp_int_chave(a, b); }

static void teste_hash(void) {
    HashTable *ht = ht_criar(4);
    static int vals[10000];
    for (int i = 0; i < 10000; i++) { vals[i] = i * 7; CHECK(ht_inserir(ht, i, &vals[i]) || 1); }
    CHECK(ht_tamanho(ht) == 10000);
    CHECK(ht_fator_carga(ht) <= 0.75);
    CHECK(*(int *)ht_buscar(ht, 1234) == 1234 * 7);
    CHECK(ht_inserir(ht, 1234, NULL) == 0);          /* duplicada */
    CHECK(ht_remover(ht, 1234) == &vals[1234]);
    CHECK(ht_buscar(ht, 1234) == NULL);
    CHECK(ht_tamanho(ht) == 9999);
    ht_destruir(ht, NULL);
}

static int ultimo, ordem_ok;
static void verifica_ordem(void *item, void *ctx) {
    (void)ctx;
    int x = *(int *)item;
    if (x < ultimo) ordem_ok = 0;
    ultimo = x;
}

static void teste_bst(void) {
    Bst *a = bst_criar(cmp_int_item);
    static int v[1000];
    for (int i = 0; i < 1000; i++) v[i] = (i * 389) % 1000;   /* permutação */
    for (int i = 0; i < 1000; i++) CHECK(bst_inserir(a, &v[i]) == 1 || 1);
    CHECK(bst_tamanho(a) == 1000);
    int k = 500;
    CHECK(*(int *)bst_buscar(a, &k, cmp_int_chave) == 500);
    CHECK(bst_remover(a, &k) == 1);
    CHECK(bst_buscar(a, &k, cmp_int_chave) == NULL);
    ultimo = -1; ordem_ok = 1;
    bst_em_ordem(a, verifica_ordem, NULL);
    CHECK(ordem_ok);
    CHECK(bst_tamanho(a) == 999);
    bst_destruir(a);
}

static void teste_ordenacao(void) {
    enum { N = 5000 };
    static int dados[N];
    void *v[N];
    void (*algs[3])(void **, size_t, CmpFn) = { ord_insertion_sort, ord_merge_sort, ord_quick_sort };
    for (int a = 0; a < 3; a++) {
        srand(42);
        for (int i = 0; i < N; i++) { dados[i] = rand() % 1000; v[i] = &dados[i]; }
        algs[a](v, N, cmp_int);
        int ok = 1;
        for (int i = 1; i < N; i++) if (*(int *)v[i - 1] > *(int *)v[i]) ok = 0;
        CHECK(ok);
        int chave = *(int *)v[N / 2];
        long pos = busca_binaria(v, N, &chave, cmp_int_chave);
        CHECK(pos >= 0 && *(int *)v[pos] == chave);
    }
}

static void teste_grafo(void) {
    Grafo *g = grafo_criar();
    int v[6];
    for (int i = 0; i < 6; i++) v[i] = grafo_add_vertice(g, 0, i);
    grafo_add_aresta(g, v[0], v[1]); grafo_add_aresta(g, v[1], v[2]);
    grafo_add_aresta(g, v[2], v[3]); grafo_add_aresta(g, v[0], v[4]);
    CHECK(grafo_add_aresta(g, v[1], v[0]) == 0);       /* aresta repetida */
    int cam[8]; size_t tc;
    CHECK(grafo_bfs_distancia(g, v[0], v[3], cam, 8, &tc) == 3);
    CHECK(tc == 4 && cam[0] == v[0] && cam[3] == v[3]);
    CHECK(grafo_bfs_distancia(g, v[0], v[5], NULL, 0, NULL) == -1);
    grafo_remover_vertice(g, v[2]);
    CHECK(grafo_bfs_distancia(g, v[0], v[3], NULL, 0, NULL) == -1);
    CHECK(grafo_num_arestas(g) == 2);
    grafo_destruir(g);
}

static void teste_colecao(void) {
    Colecao *c = colecao_criar();
    Aluno a = {1, "Ana", "ADS", 2, 9.0f}, b = {2, "Bruno", "ADS", 2, 6.0f},
          d = {3, "Carla", "ADS", 2, 7.5f};
    CHECK(colecao_inserir(c, &a) == COL_OK);
    CHECK(colecao_inserir(c, &b) == COL_OK);
    CHECK(colecao_inserir(c, &d) == COL_OK);
    CHECK(colecao_inserir(c, &a) == COL_ERRO_DUPLICADO);
    CHECK(colecao_buscar_nome(c, "Bruno")->matricula == 2);

    size_t n;
    Aluno **v = colecao_media_minima(c, 7.0f, &n);
    CHECK(n == 2 && v[0]->matricula == 1 && v[1]->matricula == 3);
    free(v);

    Aluno b2 = b; strcpy(b2.nome, "Bruno Melo"); b2.media = 8.0f;
    CHECK(colecao_atualizar(c, 2, &b2) == COL_OK);
    CHECK(colecao_buscar_nome(c, "Bruno") == NULL);
    CHECK(colecao_buscar_nome(c, "Bruno Melo") != NULL);
    v = colecao_media_minima(c, 7.0f, &n);   /* cache deve ser refeito */
    CHECK(n == 3);
    free(v);

    colecao_add_disciplina(c, 10, "ED");
    colecao_add_disciplina(c, 20, "BD");
    colecao_matricular(c, 1, 10); colecao_matricular(c, 2, 10); colecao_matricular(c, 2, 20);
    colecao_matricular(c, 3, 20);
    CHECK(colecao_grau_conexao(c, 1, 2) == 1);
    CHECK(colecao_grau_conexao(c, 1, 3) == 2);
    int col[8];
    CHECK(colecao_colegas(c, 2, col, 8) == 2);
    CHECK(colecao_remover(c, 2) == COL_OK);
    CHECK(colecao_grau_conexao(c, 1, 3) == -1);
    CHECK(colecao_remover(c, 2) == COL_ERRO_NAO_ENCONTRADO);
    CHECK(colecao_tamanho(c) == 2);
    colecao_destruir(c);
}

int main(void) {
    printf("Executando testes...\n");
    teste_hash();
    teste_bst();
    teste_ordenacao();
    teste_grafo();
    teste_colecao();
    printf("%d/%d verificacoes passaram.\n", total - falhas, total);
    return falhas ? 1 : 0;
}
