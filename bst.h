/**
 * @file bst.h
 * @brief Árvore Binária de Busca (BST) genérica.
 *
 * A ordem dos elementos é definida por uma função de comparação
 * fornecida pelo usuário, o que torna a árvore reutilizável para
 * qualquer tipo de item.
 *
 * Complexidade: O(h) para inserir, buscar e remover, onde h é a altura.
 * Com inserções em ordem aleatória, h ~ O(log n); no pior caso
 * (inserções já ordenadas) h = n.
 */
#ifndef BST_H
#define BST_H

#include <stddef.h>

typedef int (*BstCmp)(const void *item_a, const void *item_b);
typedef void (*BstVisitante)(void *item, void *contexto);

typedef struct Bst Bst;

Bst   *bst_criar(BstCmp cmp);
void   bst_destruir(Bst *arv);                 /* não libera os itens */

/* Insere item. Retorna 0 se já existe item igual (cmp == 0). */
int    bst_inserir(Bst *arv, void *item);

/* Busca usando uma chave e um comparador (chave, item) próprio.
 * Permite buscar, por exemplo, só pelo nome de um aluno. */
void  *bst_buscar(const Bst *arv, const void *chave,
                  int (*cmp_chave)(const void *chave, const void *item));

/* Remove o item igual (cmp == 0) a 'item'. Retorna 1 se removeu. */
int    bst_remover(Bst *arv, const void *item);

/* Percurso em ordem (in-order): visita os itens em ordem crescente. */
void   bst_em_ordem(const Bst *arv, BstVisitante visitar, void *contexto);

size_t bst_tamanho(const Bst *arv);
int    bst_altura(const Bst *arv);

#endif
