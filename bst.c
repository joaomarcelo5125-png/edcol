/**
 * @file bst.c
 * @brief Implementação iterativa da árvore binária de busca.
 *
 * Inserção, busca e remoção são iterativas (sem recursão) para não
 * estourar a pilha caso a árvore fique degenerada. O percurso em ordem
 * usa uma pilha explícita pelo mesmo motivo.
 */
#include <stdlib.h>
#include "bst.h"

typedef struct NoBst {
    void         *item;
    struct NoBst *esq, *dir;
} NoBst;

struct Bst {
    NoBst *raiz;
    BstCmp cmp;
    size_t tamanho;
};

Bst *bst_criar(BstCmp cmp) {
    Bst *a = malloc(sizeof *a);
    if (!a) return NULL;
    a->raiz = NULL;
    a->cmp = cmp;
    a->tamanho = 0;
    return a;
}

/* Libera os nós em pós-ordem usando a técnica de "rotação para a direita"
 * (transforma a árvore numa lista ligada), sem recursão nem pilha. */
void bst_destruir(Bst *a) {
    if (!a) return;
    NoBst *n = a->raiz;
    while (n) {
        if (n->esq) {                 /* gira para trazer a esquerda para cima */
            NoBst *e = n->esq;
            n->esq = e->dir;
            e->dir = n;
            n = e;
        } else {
            NoBst *d = n->dir;
            free(n);
            n = d;
        }
    }
    free(a);
}

int bst_inserir(Bst *a, void *item) {
    NoBst **pp = &a->raiz;
    while (*pp) {
        int r = a->cmp(item, (*pp)->item);
        if (r == 0) return 0;                       /* já existe */
        pp = (r < 0) ? &(*pp)->esq : &(*pp)->dir;
    }
    NoBst *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->item = item;
    novo->esq = novo->dir = NULL;
    *pp = novo;
    a->tamanho++;
    return 1;
}

void *bst_buscar(const Bst *a, const void *chave,
                 int (*cmp_chave)(const void *, const void *)) {
    NoBst *n = a->raiz;
    while (n) {
        int r = cmp_chave(chave, n->item);
        if (r == 0) return n->item;
        n = (r < 0) ? n->esq : n->dir;
    }
    return NULL;
}

/*
 * Remoção — três casos clássicos:
 *  1) nó folha: basta removê-lo;
 *  2) nó com um filho: o filho ocupa o lugar do nó;
 *  3) nó com dois filhos: copia-se o sucessor em ordem (menor da
 *     subárvore direita) para o nó e remove-se o sucessor.
 */
int bst_remover(Bst *a, const void *item) {
    NoBst **pp = &a->raiz;
    while (*pp) {
        int r = a->cmp(item, (*pp)->item);
        if (r == 0) break;
        pp = (r < 0) ? &(*pp)->esq : &(*pp)->dir;
    }
    if (!*pp) return 0;

    NoBst *alvo = *pp;
    if (alvo->esq && alvo->dir) {
        NoBst **ps = &alvo->dir;              /* busca o sucessor */
        while ((*ps)->esq) ps = &(*ps)->esq;
        NoBst *suc = *ps;
        alvo->item = suc->item;
        *ps = suc->dir;
        free(suc);
    } else {
        *pp = alvo->esq ? alvo->esq : alvo->dir;
        free(alvo);
    }
    a->tamanho--;
    return 1;
}

void bst_em_ordem(const Bst *a, BstVisitante visitar, void *ctx) {
    if (!a->raiz) return;
    /* pilha explícita: a profundidade máxima é o tamanho da árvore */
    NoBst **pilha = malloc(sizeof(NoBst *) * (a->tamanho + 1));
    if (!pilha) return;
    size_t topo = 0;
    NoBst *n = a->raiz;
    while (n || topo) {
        while (n) { pilha[topo++] = n; n = n->esq; }
        n = pilha[--topo];
        visitar(n->item, ctx);
        n = n->dir;
    }
    free(pilha);
}

size_t bst_tamanho(const Bst *a) { return a->tamanho; }

/* Altura calculada por percurso em largura (nível a nível). */
int bst_altura(const Bst *a) {
    if (!a->raiz) return 0;
    NoBst **fila = malloc(sizeof(NoBst *) * a->tamanho);
    if (!fila) return -1;
    size_t ini = 0, fim = 0;
    int altura = 0;
    fila[fim++] = a->raiz;
    while (ini < fim) {
        size_t nivel = fim - ini;
        altura++;
        while (nivel--) {
            NoBst *n = fila[ini++];
            if (n->esq) fila[fim++] = n->esq;
            if (n->dir) fila[fim++] = n->dir;
        }
    }
    free(fila);
    return altura;
}
