/**
 * @file busca.h
 * @brief Métodos de busca em vetores de ponteiros.
 *
 *  - Busca sequencial: O(n), funciona em vetor não ordenado.
 *  - Busca binária:    O(log n), exige vetor ordenado pelo mesmo critério.
 *  - Limite inferior (lower bound): primeira posição cujo elemento não é
 *    menor que a chave; base para consultas por intervalo.
 */
#ifndef BUSCA_H
#define BUSCA_H

#include <stddef.h>

/* cmp_chave(chave, elemento): <0, 0 ou >0, como strcmp. */
typedef int (*CmpChaveFn)(const void *chave, const void *elemento);

/* Retornam o índice encontrado ou -1. */
long busca_sequencial(void *const *v, size_t n, const void *chave, CmpChaveFn cmp);
long busca_binaria(void *const *v, size_t n, const void *chave, CmpChaveFn cmp);

/* Retorna o primeiro índice i tal que cmp(chave, v[i]) <= 0 (ou n). */
size_t busca_limite_inferior(void *const *v, size_t n, const void *chave, CmpChaveFn cmp);

#endif
