/**
 * @file ordenacao.h
 * @brief Algoritmos de ordenação genéricos para vetores de ponteiros.
 *
 * Todos recebem um vetor de void* e um comparador que recebe ponteiros
 * para os elementos do vetor (mesmo contrato do qsort da biblioteca C).
 *
 *  - Insertion Sort: O(n^2), estável, ótimo para vetores pequenos.
 *  - Merge Sort:     O(n log n) sempre, estável, usa O(n) de memória extra.
 *  - Quick Sort:     O(n log n) médio, O(n^2) pior caso, in-place.
 *                    Usa pivô mediana-de-três para evitar o pior caso
 *                    em vetores já ordenados.
 */
#ifndef ORDENACAO_H
#define ORDENACAO_H

#include <stddef.h>

typedef int (*CmpFn)(const void *a, const void *b);

void ord_insertion_sort(void **v, size_t n, CmpFn cmp);
void ord_merge_sort(void **v, size_t n, CmpFn cmp);
void ord_quick_sort(void **v, size_t n, CmpFn cmp);

/* Contador global de comparações (útil para análise experimental). */
extern unsigned long long ord_comparacoes;

#endif
