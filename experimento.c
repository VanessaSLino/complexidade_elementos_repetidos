/* Etapa 4 - experimento.
 * 1) contador de primitivas de cada versao comparado com a f(n) do relatorio;
 * 2) tempo de execucao: 8 tamanhos, 5 repeticoes, mediana.
 * Entrada (pior caso do tema): vetor SEM repetidos, valores distintos em [0, K].
 * Compilar: gcc -O2 -o experimento experimento.c
 * Rodar:    ./experimento            (gera contador.csv e tempos.csv)        */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "versoes.h"
#include "contador.h"

#define REPS 5
static const int TAM[] = {1000, 2000, 5000, 10000, 20000, 30000, 40000, 50000};
#define NTAM 8

static unsigned long long semente = 20262ULL;
static unsigned long long aleat(void) {            /* xorshift64 */
    semente ^= semente << 13; semente ^= semente >> 7; semente ^= semente << 17;
    return semente;
}

/* vetor sem repetidos: embaralha 0..K e pega os n primeiros (fora do cronometro) */
static void gera_sem_repetidos(int v[], int n) {
    static int todos[K + 1];
    for (int x = 0; x <= K; x++) todos[x] = x;
    for (int x = K; x > 0; x--) {
        int y = (int)(aleat() % (unsigned long long)(x + 1));
        int t = todos[x]; todos[x] = todos[y]; todos[y] = t;
    }
    for (int i = 0; i < n; i++) v[i] = todos[i];
}

static double agora_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e9 + t.tv_nsec;
}

static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    int pular_contador = (argc > 1);               /* ./experimento x  -> so tempos */
    static int v[50000];
    long long soma_resultados = 0;                 /* usa o resultado: -O2 nao apaga o calculo */

    if (!pular_contador) {
        FILE *fc = fopen("contador.csv", "w");
        fprintf(fc, "versao,entrada,n,contador,formula,bate\n");
        int todas_batem = 1;
        for (int t = 0; t < NTAM; t++) {
            int n = TAM[t];
            gera_sem_repetidos(v, n);
            for (int ver = 0; ver < 7; ver++) {
                P = 0;
                soma_resultados += CONTADAS[ver](v, n);
                long long f = f_formula(ver, n);
                fprintf(fc, "v%d,sem_repetidos,%d,%lld,%lld,%s\n", ver, n, P, f, P == f ? "sim" : "NAO");
                if (P != f) todas_batem = 0;
                fprintf(stderr, "contador v%d n=%d: %lld (f=%lld)\n", ver, n, P, f);
            }
            /* pior caso da v0: todos iguais */
            for (int i = 0; i < n; i++) v[i] = 7;
            P = 0;
            soma_resultados += c_v0(v, n);
            fprintf(fc, "v0,todos_iguais,%d,%lld,%lld,%s\n", n, P, f_v0_pior(n), P == f_v0_pior(n) ? "sim" : "NAO");
            if (P != f_v0_pior(n)) todas_batem = 0;
        }
        fclose(fc);
        printf("contador: %s\n", todas_batem ? "todas as contagens batem com a f(n)" : "HA DIVERGENCIA");
    }

    FILE *ft = fopen("tempos.csv", "w");
    fprintf(ft, "versao,n,mediana_ns,r1,r2,r3,r4,r5\n");
    for (int t = 0; t < NTAM; t++) {
        int n = TAM[t];
        gera_sem_repetidos(v, n);
        for (int ver = 0; ver < 7; ver++) {
            double r[REPS];
            soma_resultados += VERSOES[ver](v, n);     /* aquecimento */
            for (int k = 0; k < REPS; k++) {
                double t0 = agora_ns();
                soma_resultados += VERSOES[ver](v, n); /* so o algoritmo dentro do cronometro */
                r[k] = agora_ns() - t0;
            }
            double ord[REPS];
            for (int k = 0; k < REPS; k++) ord[k] = r[k];
            qsort(ord, REPS, sizeof(double), cmp_double);
            fprintf(ft, "v%d,%d,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f\n", ver, n, ord[REPS / 2],
                    r[0], r[1], r[2], r[3], r[4]);
            fflush(ft);
            fprintf(stderr, "tempo v%d n=%d: %.3f ms\n", ver, n, ord[REPS / 2] / 1e6);
        }
    }
    fclose(ft);

    /* extra: v0 x v1 com todos iguais (onde a parada antecipada aparece) */
    FILE *fe = fopen("extra_todos_iguais.csv", "w");
    fprintf(fe, "versao,n,mediana_ns\n");
    int n = 20000;
    for (int i = 0; i < n; i++) v[i] = 7;
    for (int ver = 0; ver <= 1; ver++) {
        double r[REPS];
        for (int k = 0; k < REPS; k++) {
            double t0 = agora_ns();
            soma_resultados += VERSOES[ver](v, n);
            r[k] = agora_ns() - t0;
        }
        qsort(r, REPS, sizeof(double), cmp_double);
        fprintf(fe, "v%d,%d,%.0f\n", ver, n, r[REPS / 2]);
    }
    fclose(fe);

    printf("soma dos resultados (para o compilador nao apagar o calculo): %lld\n", soma_resultados);
    return 0;
}
