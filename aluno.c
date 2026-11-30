/**
 * @file aluno.c
 * @brief Comparadores e impressão do tipo Aluno.
 *
 * Os comparadores recebem ponteiros para posições de um vetor de Aluno*,
 * ou seja, cada argumento é na verdade um (Aluno * const *).
 */
#include <stdio.h>
#include <string.h>
#include "aluno.h"

#define A(p) (*(Aluno * const *)(p))

int aluno_cmp_matricula(const void *a, const void *b) {
    int x = A(a)->matricula, y = A(b)->matricula;
    return (x > y) - (x < y);
}

/* Ordena por nome; em caso de empate, pela matrícula (critério total). */
int aluno_cmp_nome(const void *a, const void *b) {
    int r = strcmp(A(a)->nome, A(b)->nome);
    return r != 0 ? r : aluno_cmp_matricula(a, b);
}

/* Maior média primeiro. */
int aluno_cmp_media_desc(const void *a, const void *b) {
    float x = A(a)->media, y = A(b)->media;
    if (x > y) return -1;
    if (x < y) return 1;
    return aluno_cmp_matricula(a, b);
}

int aluno_cmp_periodo(const void *a, const void *b) {
    int x = A(a)->periodo, y = A(b)->periodo;
    return (x > y) - (x < y);
}

void aluno_imprimir(const Aluno *a) {
    printf("  %-8d %-28s %-22s %2do  %5.2f\n",
           a->matricula, a->nome, a->curso, a->periodo, a->media);
}
