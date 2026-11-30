/**
 * @file colecao.h
 * @brief Fachada (Facade) do framework EDCol.
 *
 * A Colecao combina as estruturas de dados, usando cada uma na operação
 * em que ela é mais eficiente:
 *
 *  | Operação                         | Estrutura usada          | Custo     |
 *  |----------------------------------|--------------------------|-----------|
 *  | Inserir / buscar / remover por   | Tabela hash              | O(1) méd. |
 *  | matrícula (chave única)          |                          |           |
 *  | Buscar por nome / listar em      | Árvore binária de busca  | O(h)      |
 *  | ordem alfabética                 |                          |           |
 *  | Listar ordenado por outro campo  | Merge sort               | O(n log n)|
 *  | Consultas por faixa de média     | Busca binária (vetor     | O(log n)  |
 *  |                                  | ordenado em cache)       |           |
 *  | Relações aluno-disciplina,       | Grafo (BFS)              | O(V + E)  |
 *  | colegas e grau de conexão        |                          |           |
 */
#ifndef COLECAO_H
#define COLECAO_H

#include <stddef.h>
#include "aluno.h"

typedef struct Colecao Colecao;

/* Códigos de retorno das operações. */
typedef enum {
    COL_OK = 0,
    COL_ERRO_DUPLICADO,
    COL_ERRO_NAO_ENCONTRADO,
    COL_ERRO_MEMORIA,
    COL_ERRO_INVALIDO
} ColStatus;

Colecao  *colecao_criar(void);
void      colecao_destruir(Colecao *c);

/* ---------- CRUD ---------- */
ColStatus colecao_inserir(Colecao *c, const Aluno *a);
Aluno    *colecao_buscar_matricula(const Colecao *c, int matricula);
Aluno    *colecao_buscar_nome(const Colecao *c, const char *nome);
ColStatus colecao_atualizar(Colecao *c, int matricula, const Aluno *novos_dados);
ColStatus colecao_remover(Colecao *c, int matricula);
size_t    colecao_tamanho(const Colecao *c);

/* ---------- Listagens ---------- */
/* Devolve um vetor (alocado; o chamador libera com free) com os alunos
 * ordenados pelo campo pedido. *n recebe o tamanho. */
Aluno   **colecao_listar_ordenado(Colecao *c, CampoOrdem campo, size_t *n);

/* Percorre os alunos em ordem alfabética (percurso em ordem na BST). */
void      colecao_para_cada_por_nome(const Colecao *c,
                                     void (*visitar)(Aluno *, void *), void *ctx);

/* Alunos com média >= media_min, usando busca binária no vetor ordenado.
 * Devolve vetor alocado (chamador libera) e o tamanho em *n. */
Aluno   **colecao_media_minima(Colecao *c, float media_min, size_t *n);

/* ---------- Relações (grafo) ---------- */
ColStatus colecao_add_disciplina(Colecao *c, int codigo, const char *nome);
ColStatus colecao_matricular(Colecao *c, int matricula, int cod_disciplina);
ColStatus colecao_desmatricular(Colecao *c, int matricula, int cod_disciplina);

/* Códigos das disciplinas do aluno. Devolve quantas foram escritas. */
size_t    colecao_disciplinas_do_aluno(const Colecao *c, int matricula,
                                       int *saida, size_t max);

/* Colegas: alunos que cursam ao menos uma disciplina em comum. */
size_t    colecao_colegas(const Colecao *c, int matricula, int *saida, size_t max);

/* Grau de conexão entre dois alunos (1 = colegas diretos, 2 = colega de
 * colega...). Retorna -1 se não houver ligação. Usa BFS no grafo. */
int       colecao_grau_conexao(const Colecao *c, int mat_a, int mat_b);

const char *colecao_nome_disciplina(const Colecao *c, int codigo);

/* Estatísticas para análise (altura da BST, fator de carga da hash...). */
void      colecao_estatisticas(const Colecao *c);

#endif
