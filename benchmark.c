/**
 * @file benchmark.c
 * @brief Análise experimental: compara tempos e número de comparações
 *        dos algoritmos e estruturas do framework.
 *        Executar com: make bench
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "colecao.h"
#include "hash_table.h"
#include "bst.h"
#include "ordenacao.h"
#include "busca.h"

static double agora_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

static const char *NOMES[] = {"Ana","Bruno","Carla","Diego","Elisa","Fabio","Gabriela","Hugo",
    "Isabela","Joao","Larissa","Marcos","Natalia","Otavio","Paula","Rafael","Sofia","Tiago",
    "Vitoria","Wesley"};
static const char *SOBRENOMES[] = {"Silva","Santos","Oliveira","Souza","Lima","Pereira",
    "Costa","Ribeiro","Almeida","Carvalho","Gomes","Martins","Rocha","Araujo","Barros","Dias"};

/* Gera n alunos com matrículas únicas em ordem aleatória (embaralhamento
 * de Fisher-Yates) e nomes únicos (sufixo numérico). */
static Aluno *gerar_alunos(size_t n) {
    Aluno *v = malloc(n * sizeof *v);
    for (size_t i = 0; i < n; i++) v[i].matricula = (int)(2026000000 + i);
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = (size_t)rand() % (i + 1);
        int t = v[i].matricula; v[i].matricula = v[j].matricula; v[j].matricula = t;
    }
    for (size_t i = 0; i < n; i++) {
        snprintf(v[i].nome, sizeof v[i].nome, "%s %s %zu",
                 NOMES[rand() % 20], SOBRENOMES[rand() % 16], i);
        strcpy(v[i].curso, "ADS");
        v[i].periodo = 1 + rand() % 8;
        v[i].media = (float)(rand() % 1001) / 100.0f;
    }
    return v;
}

static int cmp_chave_matricula(const void *k, const void *e) {
    int x = *(const int *)k, y = ((const Aluno *)e)->matricula;
    return (x > y) - (x < y);
}

/* ------------------------------------------------------------------ */
static void bench_ordenacao(void) {
    printf("\n[1] ORDENACAO por matricula (tempo em ms | comparacoes)\n");
    printf("%-10s %-10s %22s %22s %22s\n", "n", "entrada", "Insertion", "Merge", "Quick");
    size_t tamanhos[] = {1000, 10000, 100000};
    for (int t = 0; t < 3; t++) {
        size_t n = tamanhos[t];
        Aluno *dados = gerar_alunos(n);
        void **base = malloc(n * sizeof *base), **v = malloc(n * sizeof *v);
        for (size_t i = 0; i < n; i++) base[i] = &dados[i];
        for (int entrada = 0; entrada < 2; entrada++) {
            if (entrada == 1) ord_merge_sort(base, n, aluno_cmp_matricula); /* já ordenada */
            printf("%-10zu %-10s", n, entrada ? "ordenada" : "aleatoria");
            void (*algs[3])(void **, size_t, CmpFn) = {ord_insertion_sort, ord_merge_sort, ord_quick_sort};
            for (int a = 0; a < 3; a++) {
                if (a == 0 && n > 10000 && entrada == 0) { printf(" %22s", "(inviavel)"); continue; }
                memcpy(v, base, n * sizeof *v);
                ord_comparacoes = 0;
                double t0 = agora_ms();
                algs[a](v, n, aluno_cmp_matricula);
                double dt = agora_ms() - t0;
                char buf[40];
                snprintf(buf, sizeof buf, "%.2f | %llu", dt, ord_comparacoes);
                printf(" %22s", buf);
            }
            printf("\n");
        }
        free(base); free(v); free(dados);
    }
}

/* ------------------------------------------------------------------ */
static void bench_busca(void) {
    const size_t n = 100000, consultas = 10000;
    printf("\n[2] BUSCA de %zu matriculas em %zu alunos (tempo medio por busca)\n", consultas, n);
    Aluno *dados = gerar_alunos(n);
    void **v = malloc(n * sizeof *v);
    for (size_t i = 0; i < n; i++) v[i] = &dados[i];
    int *alvos = malloc(consultas * sizeof *alvos);
    for (size_t i = 0; i < consultas; i++) alvos[i] = dados[(size_t)rand() % n].matricula;

    volatile long achou = 0;
    double t0 = agora_ms();
    for (size_t i = 0; i < consultas; i++) achou += busca_sequencial(v, n, &alvos[i], cmp_chave_matricula) >= 0;
    double seq = (agora_ms() - t0) / consultas * 1000.0;

    double ts = agora_ms();
    ord_merge_sort(v, n, aluno_cmp_matricula);
    double custo_ord = agora_ms() - ts;
    t0 = agora_ms();
    for (size_t i = 0; i < consultas; i++) achou += busca_binaria(v, n, &alvos[i], cmp_chave_matricula) >= 0;
    double bin = (agora_ms() - t0) / consultas * 1000.0;

    HashTable *ht = ht_criar(16);
    for (size_t i = 0; i < n; i++) ht_inserir(ht, dados[i].matricula, &dados[i]);
    t0 = agora_ms();
    for (size_t i = 0; i < consultas; i++) achou += ht_buscar(ht, alvos[i]) != NULL;
    double hs = (agora_ms() - t0) / consultas * 1000.0;

    /* BST indexada pela matrícula (inserção em ordem aleatória) */
    Bst *arv = bst_criar(cmp_chave_matricula);
    for (size_t i = 0; i < n; i++) bst_inserir(arv, &dados[i]);
    t0 = agora_ms();
    for (size_t i = 0; i < consultas; i++) achou += bst_buscar(arv, &alvos[i], cmp_chave_matricula) != NULL;
    double bs = (agora_ms() - t0) / consultas * 1000.0;

    printf("  Busca sequencial (vetor desordenado): %10.3f us\n", seq);
    printf("  Busca binaria (vetor ordenado):       %10.3f us  (+ %.2f ms p/ ordenar 1 vez)\n", bin, custo_ord);
    printf("  Arvore binaria de busca:              %10.3f us  (altura %d)\n", bs, bst_altura(arv));
    printf("  Tabela hash:                          %10.3f us  (fator de carga %.2f)\n", hs, ht_fator_carga(ht));
    printf("  (acertos somando os 4 metodos: %ld de %zu)\n", (long)achou, 4 * consultas);
    bst_destruir(arv); ht_destruir(ht, NULL);
    free(alvos); free(v); free(dados);
}

/* ------------------------------------------------------------------ */
static void bench_altura_bst(void) {
    printf("\n[3] ALTURA DA BST conforme a ordem de insercao\n");
    size_t tamanhos[] = {1000, 10000, 100000};
    for (int t = 0; t < 3; t++) {
        size_t n = tamanhos[t];
        Aluno *dados = gerar_alunos(n);
        Bst *aleat = bst_criar(cmp_chave_matricula);
        for (size_t i = 0; i < n; i++) bst_inserir(aleat, &dados[i]);
        int h_aleat = bst_altura(aleat);
        bst_destruir(aleat);

        int h_ord = -1;
        double tempo = 0;
        if (n <= 10000) {                          /* degenerada: O(n^2) p/ montar */
            void **v = malloc(n * sizeof *v);
            for (size_t i = 0; i < n; i++) v[i] = &dados[i];
            ord_merge_sort(v, n, aluno_cmp_matricula);
            Bst *ord = bst_criar(cmp_chave_matricula);
            double t0 = agora_ms();
            for (size_t i = 0; i < n; i++) bst_inserir(ord, v[i]);
            tempo = agora_ms() - t0;
            h_ord = bst_altura(ord);
            bst_destruir(ord); free(v);
        }
        int log2n = 0; for (size_t x = n; x > 1; x >>= 1) log2n++;
        if (h_ord > 0)
            printf("  n=%-7zu log2(n)~%-3d aleatoria: altura %-4d | ordenada: altura %-6d (%.1f ms p/ inserir)\n",
                   n, log2n, h_aleat, h_ord, tempo);
        else
            printf("  n=%-7zu log2(n)~%-3d aleatoria: altura %-4d | ordenada: (inviavel)\n",
                   n, log2n, h_aleat);
        free(dados);
    }
}

/* ------------------------------------------------------------------ */
static void bench_colecao(void) {
    const size_t n = 50000;
    const int ndisc = 200;
    printf("\n[4] FRAMEWORK COMPLETO: %zu alunos, %d disciplinas, 5 disciplinas por aluno\n", n, ndisc);
    Aluno *dados = gerar_alunos(n);
    Colecao *c = colecao_criar();

    double t0 = agora_ms();
    for (size_t i = 0; i < n; i++) colecao_inserir(c, &dados[i]);
    double t_ins = agora_ms() - t0;

    for (int d = 0; d < ndisc; d++) {
        char nome[32]; snprintf(nome, sizeof nome, "Disciplina %d", d);
        colecao_add_disciplina(c, d, nome);
    }
    t0 = agora_ms();
    for (size_t i = 0; i < n; i++)
        for (int k = 0; k < 5; k++) colecao_matricular(c, dados[i].matricula, rand() % ndisc);
    double t_mat = agora_ms() - t0;

    size_t k;
    t0 = agora_ms();
    Aluno **v = colecao_listar_ordenado(c, ORDEM_NOME, &k);
    double t_list = agora_ms() - t0;
    free(v);

    t0 = agora_ms();
    v = colecao_media_minima(c, 9.0f, &k);
    double t_mm1 = agora_ms() - t0;
    free(v);
    t0 = agora_ms();
    v = colecao_media_minima(c, 9.5f, &k);
    double t_mm2 = agora_ms() - t0;
    free(v);

    int *buf = malloc(n * sizeof *buf);
    t0 = agora_ms();
    size_t nc = colecao_colegas(c, dados[0].matricula, buf, n);
    double t_col = agora_ms() - t0;

    t0 = agora_ms();
    long soma = 0;
    for (int i = 0; i < 100; i++)
        soma += colecao_grau_conexao(c, dados[rand() % n].matricula, dados[rand() % n].matricula);
    double t_bfs = (agora_ms() - t0) / 100;

    t0 = agora_ms();
    for (size_t i = 0; i < n; i += 2) colecao_remover(c, dados[i].matricula);
    double t_rem = agora_ms() - t0;

    printf("  Inserir %zu alunos:                 %8.2f ms (%.3f us/aluno)\n", n, t_ins, t_ins * 1000 / n);
    printf("  Matricular %zu vinculos:            %8.2f ms\n", n * 5, t_mat);
    printf("  Listar ordenado por nome:          %8.2f ms\n", t_list);
    printf("  Media >= 9.0 (1a vez, ordena):     %8.2f ms\n", t_mm1);
    printf("  Media >= 9.5 (cache + binaria):    %8.3f ms (%zu alunos)\n", t_mm2, k);
    printf("  Colegas de um aluno:               %8.3f ms (%zu colegas)\n", t_col, nc);
    printf("  Grau de conexao (BFS, media):      %8.3f ms (grau medio %.2f)\n", t_bfs, soma / 100.0);
    printf("  Remover %zu alunos:                 %8.2f ms\n", n / 2, t_rem);
    colecao_estatisticas(c);
    free(buf);
    colecao_destruir(c);
    free(dados);
}

int main(void) {
    srand(2026);
    printf("Benchmark EDCol (resultados variam conforme o computador)\n");
    bench_ordenacao();
    bench_busca();
    bench_altura_bst();
    bench_colecao();
    return 0;
}
