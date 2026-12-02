/* Tema 4 - Elementos repetidos: v0 a v6 (sem instrumentacao).
 * Todas devolvem 1 se o vetor tem algum valor repetido e 0 caso contrario.
 * Entrada valida: valores inteiros entre 0 e K. */
#ifndef VERSOES_H
#define VERSOES_H

#include <stdlib.h>
#include <limits.h>

#define K 100000
#define SENTINELA INT_MAX

typedef int (*versao_t)(int v[], int n);

/* v0 - codigo classico de partida */
static int temRepetido_v0(int v[], int n) {
    int achou = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && v[i] == v[j]) {
                achou = 1;
            }
        }
    }
    return achou;
}

/* v1 - parada antecipada: devolve 1 assim que acha o primeiro par */
static int temRepetido_v1(int v[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && v[i] == v[j]) {
                return 1;
            }
        }
    }
    return 0;
}

/* v2 - laco triangular: o par (j, i) e a mesma comparacao que (i, j) */
static int temRepetido_v2(int v[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (i != j && v[i] == v[j]) {
                return 1;
            }
        }
    }
    return 0;
}

/* v3 - remove o teste i != j: desde a v2 o j comeca em i + 1,
 * entao j e sempre maior que i e o teste dava sempre verdadeiro.
 * O laco interno cai de 6 para 4 primitivas. f(n) = 2,5n^2 + 2,5n + 3 */
static int temRepetido_v3(int v[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (v[i] == v[j]) {
                return 1;
            }
        }
    }
    return 0;
}

/* v4 - guarda v[i] em x antes do laco interno (v[i] nao muda ali dentro).
 * O laco interno cai de 4 para 3 primitivas. f(n) = 2n^2 + 5n + 3 */
static int temRepetido_v4(int v[], int n) {
    for (int i = 0; i < n; i++) {
        int x = v[i];
        for (int j = i + 1; j < n; j++) {
            if (x == v[j]) {
                return 1;
            }
        }
    }
    return 0;
}

/* v5 - troca de estrategia: ordena uma copia do vetor (merge sort) e
 * compara cada elemento com o vizinho. Usamos sentinela no merge para ele
 * dar sempre m voltas, assim a conta nao depende da ordem dos dados.
 * f(n) = T(n) + 11n + 7, T(m) = T(m/2) + T(m/2) + 15m + 28  ->  Theta(n log n) */
static void intercala_v5(int a[], int aux[], int ini, int meio, int fim) {
    int n1 = meio - ini;
    int n2 = fim - meio;
    int *L = aux;
    int *R = aux + n1 + 1;
    for (int t = 0; t < n1; t++) {
        L[t] = a[ini + t];
    }
    L[n1] = SENTINELA;
    for (int t = 0; t < n2; t++) {
        R[t] = a[meio + t];
    }
    R[n2] = SENTINELA;
    int i = 0, j = 0;
    for (int k = ini; k < fim; k++) {
        if (L[i] <= R[j]) {
            a[k] = L[i]; i++;
        } else {
            a[k] = R[j]; j++;
        }
    }
}

static void ordena_v5(int a[], int aux[], int ini, int fim) {
    if (fim - ini > 1) {
        int meio = (ini + fim) / 2;
        ordena_v5(a, aux, ini, meio);
        ordena_v5(a, aux, meio, fim);
        intercala_v5(a, aux, ini, meio, fim);
    }
}

static int temRepetido_v5(int v[], int n) {
    int *w = malloc((2 * n + 2) * sizeof(int));
    for (int i = 0; i < n; i++) {
        w[i] = v[i];
    }
    ordena_v5(w, w + n, 0, n);
    for (int i = 1; i < n; i++) {
        if (w[i - 1] == w[i]) {
            free(w);
            return 1;
        }
    }
    free(w);
    return 0;
}

/* v6 - troca de estrategia: vetor de marcacao com carimbo.
 * Cada chamada usa um numero novo (chamada) como marca, entao o vetor
 * nao precisa ser zerado a cada chamada: marca[x] == chamada significa
 * que x ja apareceu nesta chamada. O vetor static comeca zerado uma vez,
 * quando o programa carrega. f(n) = 8n + 4  ->  Theta(n) */
static int marca_v6[K + 1];
static int chamada_v6 = 0;

static int temRepetido_v6(int v[], int n) {
    chamada_v6++;
    for (int i = 0; i < n; i++) {
        int x = v[i];
        if (marca_v6[x] == chamada_v6) {
            return 1;
        }
        marca_v6[x] = chamada_v6;
    }
    return 0;
}

static versao_t VERSOES[7] = {
    temRepetido_v0, temRepetido_v1, temRepetido_v2, temRepetido_v3,
    temRepetido_v4, temRepetido_v5, temRepetido_v6
};

#endif
