/**
 * @file busca.c
 * @brief Busca sequencial, busca binária e limite inferior.
 */
#include "busca.h"

long busca_sequencial(void *const *v, size_t n, const void *chave, CmpChaveFn cmp) {
    for (size_t i = 0; i < n; i++)
        if (cmp(chave, v[i]) == 0) return (long)i;
    return -1;
}

/* A cada passo descarta metade do intervalo [ini, fim). */
long busca_binaria(void *const *v, size_t n, const void *chave, CmpChaveFn cmp) {
    size_t ini = 0, fim = n;
    while (ini < fim) {
        size_t meio = ini + (fim - ini) / 2;   /* evita overflow de (ini+fim) */
        int r = cmp(chave, v[meio]);
        if (r == 0) return (long)meio;
        if (r < 0) fim = meio;
        else       ini = meio + 1;
    }
    return -1;
}

size_t busca_limite_inferior(void *const *v, size_t n, const void *chave, CmpChaveFn cmp) {
    size_t ini = 0, fim = n;
    while (ini < fim) {
        size_t meio = ini + (fim - ini) / 2;
        if (cmp(chave, v[meio]) > 0) ini = meio + 1;
        else                         fim = meio;
    }
    return ini;
}
