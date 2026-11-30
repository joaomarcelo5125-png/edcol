/**
 * @file hash_table.c
 * @brief Implementação da tabela hash com encadeamento separado.
 *
 * Decisões de projeto:
 *  - Capacidade sempre potência de 2, permitindo usar o "hashing de
 *    Fibonacci" (multiplicação pela constante de ouro de Knuth) e um
 *    deslocamento de bits no lugar da operação de módulo.
 *  - Quando o fator de carga passa de 0,75 a tabela dobra de tamanho
 *    (rehash), mantendo as listas curtas e o custo médio O(1).
 */
#include <stdlib.h>
#include <stdint.h>
#include "hash_table.h"

#define FATOR_CARGA_MAX 0.75

typedef struct No {
    int        chave;
    void      *valor;
    struct No *prox;
} No;

struct HashTable {
    No    **baldes;
    size_t  capacidade;   /* potência de 2 */
    unsigned bits;        /* log2(capacidade) */
    size_t  tamanho;
};

/* Hashing multiplicativo de Knuth: espalha bem chaves sequenciais
 * (matrículas costumam ser números consecutivos). */
static size_t indice(const HashTable *ht, int chave) {
    uint32_t h = (uint32_t)chave * 2654435769u;
    return ht->bits == 0 ? 0 : (size_t)(h >> (32 - ht->bits));
}

HashTable *ht_criar(size_t capacidade_inicial) {
    HashTable *ht = malloc(sizeof *ht);
    if (!ht) return NULL;
    ht->capacidade = 1;
    ht->bits = 0;
    while (ht->capacidade < capacidade_inicial || ht->capacidade < 8) {
        ht->capacidade <<= 1;
        ht->bits++;
    }
    ht->baldes = calloc(ht->capacidade, sizeof(No *));
    if (!ht->baldes) { free(ht); return NULL; }
    ht->tamanho = 0;
    return ht;
}

void ht_destruir(HashTable *ht, void (*liberar_valor)(void *)) {
    if (!ht) return;
    for (size_t i = 0; i < ht->capacidade; i++) {
        No *n = ht->baldes[i];
        while (n) {
            No *prox = n->prox;
            if (liberar_valor) liberar_valor(n->valor);
            free(n);
            n = prox;
        }
    }
    free(ht->baldes);
    free(ht);
}

/* Dobra a capacidade e redistribui os nós existentes (sem realocar nós). */
static int redimensionar(HashTable *ht) {
    size_t nova_cap = ht->capacidade << 1;
    No **novos = calloc(nova_cap, sizeof(No *));
    if (!novos) return 0;
    No **antigos = ht->baldes;
    size_t cap_antiga = ht->capacidade;

    ht->baldes = novos;
    ht->capacidade = nova_cap;
    ht->bits++;

    for (size_t i = 0; i < cap_antiga; i++) {
        No *n = antigos[i];
        while (n) {
            No *prox = n->prox;
            size_t j = indice(ht, n->chave);
            n->prox = novos[j];
            novos[j] = n;
            n = prox;
        }
    }
    free(antigos);
    return 1;
}

int ht_inserir(HashTable *ht, int chave, void *valor) {
    size_t i = indice(ht, chave);
    for (No *n = ht->baldes[i]; n; n = n->prox)
        if (n->chave == chave) return 0;          /* chave duplicada */

    No *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->chave = chave;
    novo->valor = valor;
    novo->prox = ht->baldes[i];                   /* insere no início: O(1) */
    ht->baldes[i] = novo;
    ht->tamanho++;

    if ((double)ht->tamanho / ht->capacidade > FATOR_CARGA_MAX)
        redimensionar(ht);
    return 1;
}

void *ht_buscar(const HashTable *ht, int chave) {
    for (No *n = ht->baldes[indice(ht, chave)]; n; n = n->prox)
        if (n->chave == chave) return n->valor;
    return NULL;
}

void *ht_remover(HashTable *ht, int chave) {
    No **pp = &ht->baldes[indice(ht, chave)];
    while (*pp) {
        if ((*pp)->chave == chave) {
            No *alvo = *pp;
            void *valor = alvo->valor;
            *pp = alvo->prox;
            free(alvo);
            ht->tamanho--;
            return valor;
        }
        pp = &(*pp)->prox;
    }
    return NULL;
}

size_t ht_tamanho(const HashTable *ht) { return ht->tamanho; }

double ht_fator_carga(const HashTable *ht) {
    return (double)ht->tamanho / (double)ht->capacidade;
}

size_t ht_valores(const HashTable *ht, void **saida) {
    size_t k = 0;
    for (size_t i = 0; i < ht->capacidade; i++)
        for (No *n = ht->baldes[i]; n; n = n->prox)
            saida[k++] = n->valor;
    return k;
}
