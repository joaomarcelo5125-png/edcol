/**
 * @file demo.c
 * @brief Demonstração de uso do framework EDCol: CRUD de alunos,
 *        listagens ordenadas, buscas e relações em grafo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colecao.h"

static void titulo(const char *t) { printf("\n=== %s ===\n", t); }

static void imprimir_vetor(Aluno **v, size_t n) {
    for (size_t i = 0; i < n; i++) aluno_imprimir(v[i]);
}

static void visitar(Aluno *a, void *ctx) { (void)ctx; aluno_imprimir(a); }

int main(void) {
    Colecao *c = colecao_criar();
    if (!c) { fprintf(stderr, "Falha ao criar colecao\n"); return 1; }

    /* ---------- Inserção (Create) ---------- */
    Aluno alunos[] = {
        {2026010, "Mariana Costa",     "ADS",             2, 8.7f},
        {2026003, "Carlos Eduardo",    "ADS",             2, 6.4f},
        {2026021, "Beatriz Lima",      "Sistemas de Inf.", 4, 9.3f},
        {2026007, "Diego Fernandes",   "ADS",             2, 7.1f},
        {2026015, "Ana Paula Souza",   "Eng. Software",   3, 8.2f},
        {2026001, "Rafael Mendes",     "ADS",             1, 5.9f},
        {2026018, "Juliana Ribeiro",   "Sistemas de Inf.", 4, 7.8f},
        {2026012, "Lucas Almeida",     "Eng. Software",   3, 9.0f},
    };
    size_t n = sizeof alunos / sizeof alunos[0];
    titulo("Insercao de alunos (tabela hash + BST + grafo)");
    for (size_t i = 0; i < n; i++)
        if (colecao_inserir(c, &alunos[i]) == COL_OK)
            printf("  inserido: %d %s\n", alunos[i].matricula, alunos[i].nome);
    if (colecao_inserir(c, &alunos[0]) == COL_ERRO_DUPLICADO)
        printf("  matricula %d recusada: ja cadastrada\n", alunos[0].matricula);

    /* ---------- Busca (Read) ---------- */
    titulo("Busca por matricula (hash, O(1))");
    Aluno *a = colecao_buscar_matricula(c, 2026021);
    if (a) aluno_imprimir(a);

    titulo("Busca por nome (BST, O(log n))");
    a = colecao_buscar_nome(c, "Lucas Almeida");
    if (a) aluno_imprimir(a);

    /* ---------- Listagens ordenadas ---------- */
    titulo("Listagem alfabetica (percurso em ordem na BST)");
    colecao_para_cada_por_nome(c, visitar, NULL);

    size_t k;
    Aluno **v = colecao_listar_ordenado(c, ORDEM_MEDIA_DESC, &k);
    titulo("Ranking por media (merge sort)");
    imprimir_vetor(v, k);
    free(v);

    v = colecao_media_minima(c, 8.0f, &k);
    titulo("Alunos com media >= 8.0 (busca binaria / limite inferior)");
    imprimir_vetor(v, k);
    free(v);

    /* ---------- Relações (grafo) ---------- */
    titulo("Disciplinas e matriculas (grafo bipartido)");
    colecao_add_disciplina(c, 101, "Estrutura de Dados");
    colecao_add_disciplina(c, 102, "Banco de Dados");
    colecao_add_disciplina(c, 103, "Programacao Web");
    colecao_add_disciplina(c, 104, "Redes de Computadores");

    int mat[][2] = {
        {2026010, 101}, {2026010, 102}, {2026003, 101}, {2026007, 101},
        {2026007, 103}, {2026015, 103}, {2026015, 104}, {2026012, 104},
        {2026021, 102}, {2026018, 104},
    };
    for (size_t i = 0; i < sizeof mat / sizeof mat[0]; i++)
        colecao_matricular(c, mat[i][0], mat[i][1]);

    int buf[32];
    size_t nd = colecao_disciplinas_do_aluno(c, 2026010, buf, 32);
    printf("  Disciplinas de Mariana Costa:");
    for (size_t i = 0; i < nd; i++) printf(" [%s]", colecao_nome_disciplina(c, buf[i]));
    printf("\n");

    size_t nc = colecao_colegas(c, 2026010, buf, 32);
    printf("  Colegas de Mariana Costa:");
    for (size_t i = 0; i < nc; i++) printf(" %s;", colecao_buscar_matricula(c, buf[i])->nome);
    printf("\n");

    printf("  Grau de conexao Mariana -> Lucas (BFS): %d\n",
           colecao_grau_conexao(c, 2026010, 2026012));
    printf("  Grau de conexao Mariana -> Rafael (sem disciplinas): %d\n",
           colecao_grau_conexao(c, 2026010, 2026001));

    /* ---------- Atualização (Update) ---------- */
    titulo("Atualizacao: Carlos Eduardo muda o nome e a media");
    Aluno novo = *colecao_buscar_matricula(c, 2026003);
    strcpy(novo.nome, "Carlos Eduardo Silva");
    novo.media = 7.5f;
    colecao_atualizar(c, 2026003, &novo);
    aluno_imprimir(colecao_buscar_nome(c, "Carlos Eduardo Silva"));

    /* ---------- Remoção (Delete) ---------- */
    titulo("Remocao do aluno 2026007 (sai da hash, da BST e do grafo)");
    colecao_remover(c, 2026007);
    printf("  busca apos remover: %s\n",
           colecao_buscar_matricula(c, 2026007) ? "encontrado" : "nao encontrado");
    printf("  Grau de conexao Mariana -> Lucas agora: %d\n",
           colecao_grau_conexao(c, 2026010, 2026012));

    titulo("Estatisticas");
    colecao_estatisticas(c);

    colecao_destruir(c);
    return 0;
}
