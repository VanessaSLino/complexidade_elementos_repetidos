/* Versoes instrumentadas: P soma 1 a cada primitiva executada,
 * seguindo exatamente as tabelas de contagem do relatorio.
 * Padrao dos lacos: for (init com P++; (P++, teste); P++, incremento).  */
#ifndef CONTADOR_H
#define CONTADOR_H

#include "versoes.h"

static long long P;

static int c_v0(int v[], int n) {
    int achou = 0; P++;                                   /* atribuicao */
    for (int i = (P++, 0); (P++, i < n); P++, i++) {      /* i=0, teste, i++ */
        for (int j = (P++, 0); (P++, j < n); P++, j++) {  /* j=0, teste, j++ */
            P += 2;                                       /* i != j, && */
            if (i != j) {
                P += 3;                                   /* v[i], v[j], == */
                if (v[i] == v[j]) {
                    P++; achou = 1;                       /* atribuicao */
                }
            }
        }
    }
    P++; return achou;                                    /* return */
}

static int c_v1(int v[], int n) {
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        for (int j = (P++, 0); (P++, j < n); P++, j++) {
            P += 2;                                       /* i != j, && */
            if (i != j) {
                P += 3;                                   /* v[i], v[j], == */
                if (v[i] == v[j]) { P++; return 1; }
            }
        }
    }
    P++; return 0;
}

static int c_v2(int v[], int n) {
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        for (int j = (P += 2, i + 1); (P++, j < n); P++, j++) {  /* i+1, j= */
            P += 2;                                       /* i != j, && */
            if (i != j) {
                P += 3;
                if (v[i] == v[j]) { P++; return 1; }
            }
        }
    }
    P++; return 0;
}

/* v3: contagem no pior caso (vetor sem repetidos)
 *   laco externo (i = 0, i < n, i++) ......... 1 + (n + 1) + n
 *   i + 1 e j = ... (uma vez por volta de i) .. 2n
 *   j < n (teste do laco interno) ............ n(n + 1)/2
 *   j++ ...................................... n(n - 1)/2
 *   v[i], v[j] e == (corpo do laco) .......... 3 * n(n - 1)/2
 *   return 0 ................................. 1
 *   total: f(n) = 2,5n^2 + 2,5n + 3
 * Em relacao a v2, sairam o i != j e o && do corpo do laco. */
static int c_v3(int v[], int n) {
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        for (int j = (P += 2, i + 1); (P++, j < n); P++, j++) {
            P += 3;                                       /* v[i], v[j], == */
            if (v[i] == v[j]) { P++; return 1; }
        }
    }
    P++; return 0;
}

/* v4: contagem no pior caso (vetor sem repetidos)
 *   laco externo (i = 0, i < n, i++) ......... 1 + (n + 1) + n
 *   x = v[i] ................................. 2n
 *   i + 1 e j = ... .......................... 2n
 *   j < n .................................... n(n + 1)/2
 *   j++ ...................................... n(n - 1)/2
 *   v[j] e == (corpo do laco) ................ 2 * n(n - 1)/2
 *   return 0 ................................. 1
 *   total: f(n) = 2n^2 + 5n + 3
 * Em relacao a v3, saiu o v[i] do corpo do laco e entrou o x = v[i] (2n). */
static int c_v4(int v[], int n) {
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        int x = (P += 2, v[i]);                           /* v[i], x = */
        for (int j = (P += 2, i + 1); (P++, j < n); P++, j++) {
            P += 2;                                       /* v[j], == */
            if (x == v[j]) { P++; return 1; }
        }
    }
    P++; return 0;
}

/* v5: malloc conta 1 + as contas do argumento, free conta 1.
 *
 *   intercala (m = fim - ini):
 *     n1 =, n2 =, L =, R = ..................... 8
 *     laco de L + laco de R .................... 6m + 4
 *     L[n1] = e R[n2] = (sentinelas) ........... 4
 *     i = 0, j = 0 ............................. 2
 *     laco k: 1 + (m + 1) + m + 7m ............. 9m + 2
 *     total .................................... 15m + 20
 *
 *   ordena: teste fim - ini > 1 (2), meio = (3), 3 chamadas (3)
 *     T(m) = 2 se m <= 1
 *     T(m) = T(m/2) + T(m/2) + 15m + 28
 *
 *   temRepetido (pior caso, sem repetidos):
 *     malloc ................................... 5
 *     copia .................................... 5n + 2
 *     chamada do ordena ........................ 2 + T(n)
 *     varredura ................................ 6n - 4
 *     free + return ............................ 2
 *     total: f(n) = T(n) + 11n + 7
 *   Para n potencia de 2: f(n) = 15 n log2 n + 41n - 21 */
static void c_intercala_v5(int a[], int aux[], int ini, int meio, int fim) {
    int n1 = (P += 2, meio - ini);
    int n2 = (P += 2, fim - meio);
    int *L = (P += 1, aux);
    int *R = (P += 3, aux + n1 + 1);
    for (int t = (P++, 0); (P++, t < n1); P++, t++) {
        P += 4; L[t] = a[ini + t];
    }
    P += 2; L[n1] = SENTINELA;
    for (int t = (P++, 0); (P++, t < n2); P++, t++) {
        P += 4; R[t] = a[meio + t];
    }
    P += 2; R[n2] = SENTINELA;
    P += 2; int i = 0, j = 0;
    for (int k = (P++, ini); (P++, k < fim); P++, k++) {
        P += 3;
        if (L[i] <= R[j]) {
            P += 4; a[k] = L[i]; i++;
        } else {
            P += 4; a[k] = R[j]; j++;
        }
    }
}

static void c_ordena_v5(int a[], int aux[], int ini, int fim) {
    P += 2;
    if (fim - ini > 1) {
        int meio = (P += 3, (ini + fim) / 2);
        P++; c_ordena_v5(a, aux, ini, meio);
        P++; c_ordena_v5(a, aux, meio, fim);
        P++; c_intercala_v5(a, aux, ini, meio, fim);
    }
}

static int c_v5(int v[], int n) {
    int *w = (P += 5, malloc((2 * n + 2) * sizeof(int)));
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        P += 3; w[i] = v[i];
    }
    P += 2; c_ordena_v5(w, w + n, 0, n);
    for (int i = (P++, 1); (P++, i < n); P++, i++) {
        P += 4;
        if (w[i - 1] == w[i]) {
            P += 2; free(w); return 1;
        }
    }
    P += 2; free(w);
    return 0;
}

/* v6: contagem no pior caso (vetor sem repetidos)
 *   chamada_v6++ ............................. 1
 *   laco (i = 0, i < n, i++) ................. 1 + (n + 1) + n
 *   v[i] e x = ............................... 2n
 *   marca_v6[x] e == ......................... 2n
 *   marca_v6[x] = ............................ 2n
 *   return 0 ................................. 1
 *   total: f(n) = 8n + 4 */
static int c_marca_v6[K + 1];
static int c_chamada_v6 = 0;

static int c_v6(int v[], int n) {
    P++; c_chamada_v6++;
    for (int i = (P++, 0); (P++, i < n); P++, i++) {
        int x = (P += 2, v[i]);
        P += 2;
        if (c_marca_v6[x] == c_chamada_v6) { P++; return 1; }
        P += 2; c_marca_v6[x] = c_chamada_v6;
    }
    P++; return 0;
}

static versao_t CONTADAS[7] = { c_v0, c_v1, c_v2, c_v3, c_v4, c_v5, c_v6 };

/* T(m) do merge sort da v5 (contagem do c_ordena_v5) */
static long long T_v5(long long m) {
    if (m <= 1) return 2;
    return T_v5(m / 2) + T_v5(m - m / 2) + 15 * m + 28;
}

/* f(n) de cada versao na entrada sem repetidos (para a v0 isso e o melhor caso) */
static long long f_formula(int ver, long long n) {
    switch (ver) {
        case 0: return 7*n*n + n + 4;
        case 1: return 7*n*n + n + 3;
        case 2: return (7*n*n + 3*n + 6) / 2;
        case 3: return (5*n*n + 5*n + 6) / 2;
        case 4: return 2*n*n + 5*n + 3;
        case 5: return T_v5(n) + 11*n + 7;
        case 6: return 8*n + 4;
    }
    return -1;
}

/* f(n) do pior caso da v0: todos iguais */
static long long f_v0_pior(long long n) { return 8*n*n + 4; }

#endif
