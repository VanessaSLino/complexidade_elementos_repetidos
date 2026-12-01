/* Tema 4 - Elementos repetidos: v0 a v6 (sem instrumentacao).
 * Todas devolvem 1 se o vetor tem algum valor repetido e 0 caso contrario.
 * Entrada valida: valores inteiros entre 0 e K. */
#ifndef VERSOES_H
#define VERSOES_H

#define K 100000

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

#endif
