/**
 * @file ordenacao.c
 * @brief Insertion sort, merge sort e quick sort genéricos.
 */
#include <stdlib.h>
#include <string.h>
#include "ordenacao.h"

unsigned long long ord_comparacoes = 0;

/* Envolve o comparador para contar comparações (análise experimental). */
static inline int cmp_conta(CmpFn cmp, void *const *a, void *const *b) {
    ord_comparacoes++;
    return cmp(a, b);
}

/* ---------------- Insertion Sort ---------------- */
/* Insere cada elemento na posição correta da parte já ordenada à esquerda. */
void ord_insertion_sort(void **v, size_t n, CmpFn cmp) {
    for (size_t i = 1; i < n; i++) {
        void *x = v[i];
        size_t j = i;
        while (j > 0 && cmp_conta(cmp, &v[j - 1], &x) > 0) {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = x;
    }
}

/* ---------------- Merge Sort ---------------- */
/* Intercala v[ini..meio) e v[meio..fim) usando o vetor auxiliar. */
static void intercalar(void **v, void **aux, size_t ini, size_t meio, size_t fim, CmpFn cmp) {
    size_t i = ini, j = meio, k = ini;
    while (i < meio && j < fim)
        /* "<= 0" mantém a ordem relativa dos iguais: algoritmo estável */
        aux[k++] = (cmp_conta(cmp, &v[i], &v[j]) <= 0) ? v[i++] : v[j++];
    while (i < meio) aux[k++] = v[i++];
    while (j < fim)  aux[k++] = v[j++];
    memcpy(v + ini, aux + ini, (fim - ini) * sizeof *v);
}

static void merge_rec(void **v, void **aux, size_t ini, size_t fim, CmpFn cmp) {
    if (fim - ini <= 16) {                 /* subvetores pequenos: insertion */
        ord_insertion_sort(v + ini, fim - ini, cmp);
        return;
    }
    size_t meio = ini + (fim - ini) / 2;
    merge_rec(v, aux, ini, meio, cmp);
    merge_rec(v, aux, meio, fim, cmp);
    /* otimização: se as metades já estão em ordem, não intercala */
    if (cmp_conta(cmp, &v[meio - 1], &v[meio]) <= 0) return;
    intercalar(v, aux, ini, meio, fim, cmp);
}

void ord_merge_sort(void **v, size_t n, CmpFn cmp) {
    if (n < 2) return;
    void **aux = malloc(n * sizeof *aux);
    if (!aux) { ord_insertion_sort(v, n, cmp); return; }
    merge_rec(v, aux, 0, n, cmp);
    free(aux);
}

/* ---------------- Quick Sort ---------------- */
static inline void troca(void **a, void **b) { void *t = *a; *a = *b; *b = t; }

/* Mediana de três: coloca a mediana de v[lo], v[mid], v[hi] em v[hi]
 * para servir de pivô. Evita O(n^2) em vetores já ordenados. */
static void mediana_de_tres(void **v, size_t lo, size_t hi, CmpFn cmp) {
    size_t mid = lo + (hi - lo) / 2;
    if (cmp_conta(cmp, &v[mid], &v[lo]) < 0) troca(&v[mid], &v[lo]);
    if (cmp_conta(cmp, &v[hi],  &v[lo]) < 0) troca(&v[hi],  &v[lo]);
    if (cmp_conta(cmp, &v[mid], &v[hi]) < 0) troca(&v[mid], &v[hi]);
}

/* Partição de Lomuto: elementos menores que o pivô ficam à esquerda. */
static size_t particionar(void **v, size_t lo, size_t hi, CmpFn cmp) {
    mediana_de_tres(v, lo, hi, cmp);
    void *pivo = v[hi];
    size_t i = lo;
    for (size_t j = lo; j < hi; j++)
        if (cmp_conta(cmp, &v[j], &pivo) < 0) troca(&v[i++], &v[j]);
    troca(&v[i], &v[hi]);
    return i;
}

/* Recursão só no lado menor e laço no maior: pilha O(log n). */
static void quick_rec(void **v, size_t lo, size_t hi, CmpFn cmp) {
    while (lo < hi) {
        if (hi - lo < 16) { ord_insertion_sort(v + lo, hi - lo + 1, cmp); return; }
        size_t p = particionar(v, lo, hi, cmp);
        if (p - lo < hi - p) {
            if (p > lo) quick_rec(v, lo, p - 1, cmp);
            lo = p + 1;
        } else {
            quick_rec(v, p + 1, hi, cmp);
            if (p == 0) return;
            hi = p - 1;
        }
    }
}

void ord_quick_sort(void **v, size_t n, CmpFn cmp) {
    if (n < 2) return;
    quick_rec(v, 0, n - 1, cmp);
}
