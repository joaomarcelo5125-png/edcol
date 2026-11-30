/**
 * @file aluno.h
 * @brief Definição do tipo de dado complexo gerenciado pelo framework.
 *
 * O framework EDCol foi pensado para ser reutilizável: as estruturas
 * (tabela hash, árvore e grafo) trabalham com ponteiros genéricos
 * (void*) e funções de comparação. O tipo Aluno é o "item" usado
 * como estudo de caso neste trabalho.
 */
#ifndef ALUNO_H
#define ALUNO_H

#define ALUNO_NOME_MAX  64
#define ALUNO_CURSO_MAX 48

typedef struct {
    int   matricula;               /* chave única (usada na tabela hash) */
    char  nome[ALUNO_NOME_MAX];    /* chave da árvore binária de busca   */
    char  curso[ALUNO_CURSO_MAX];
    int   periodo;
    float media;                   /* campo usado em ordenação/busca binária */
} Aluno;

/* Campos pelos quais a listagem ordenada pode ser feita. */
typedef enum {
    ORDEM_MATRICULA,
    ORDEM_NOME,
    ORDEM_MEDIA_DESC,
    ORDEM_PERIODO
} CampoOrdem;

/* Comparadores no formato esperado pelos algoritmos de ordenação/busca.
 * Recebem ponteiros para elementos do vetor (Aluno**). */
int aluno_cmp_matricula(const void *a, const void *b);
int aluno_cmp_nome(const void *a, const void *b);
int aluno_cmp_media_desc(const void *a, const void *b);
int aluno_cmp_periodo(const void *a, const void *b);

/* Imprime um aluno em uma linha formatada. */
void aluno_imprimir(const Aluno *a);

#endif
