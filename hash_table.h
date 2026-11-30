/**
 * @file hash_table.h
 * @brief Tabela hash genérica (chave inteira -> void*) com encadeamento
 *        separado e redimensionamento automático.
 *
 * Complexidade média: inserir, buscar e remover em O(1).
 * Pior caso (todas as chaves no mesmo balde): O(n).
 */
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

typedef struct HashTable HashTable;

/* Cria uma tabela com capacidade inicial (arredondada p/ potência de 2). */
HashTable *ht_criar(size_t capacidade_inicial);

/* Libera a tabela. Se liberar_valor != NULL, é chamada em cada valor. */
void ht_destruir(HashTable *ht, void (*liberar_valor)(void *));

/* Insere o par (chave, valor). Retorna 1 se inseriu, 0 se a chave já existe. */
int ht_inserir(HashTable *ht, int chave, void *valor);

/* Retorna o valor associado à chave ou NULL se não existir. */
void *ht_buscar(const HashTable *ht, int chave);

/* Remove a chave e retorna o valor que estava associado (ou NULL). */
void *ht_remover(HashTable *ht, int chave);

/* Quantidade de elementos armazenados. */
size_t ht_tamanho(const HashTable *ht);

/* Fator de carga atual (n / capacidade). */
double ht_fator_carga(const HashTable *ht);

/* Copia todos os valores para o vetor 'saida' (deve ter ht_tamanho posições). */
size_t ht_valores(const HashTable *ht, void **saida);

#endif
