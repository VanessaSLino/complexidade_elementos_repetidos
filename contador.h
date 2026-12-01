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

#endif
