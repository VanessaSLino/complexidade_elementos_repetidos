/* Etapa 3 - teste automatico de equivalencia.
 * Compara a saida de v1..v6 com a da v0 em:
 *   - 5.000 entradas aleatorias (n de 0 a 300, valores em [0, R], R sorteado);
 *   - casos de borda.
 * Compilar: gcc -O2 -o teste_equivalencia teste_equivalencia.c
 * Rodar:    ./teste_equivalencia                                          */
#include <stdio.h>
#include <string.h>
#include "versoes.h"

static unsigned long long semente = 777ULL;
static unsigned long long aleat(void) {
    semente ^= semente << 13; semente ^= semente >> 7; semente ^= semente << 17;
    return semente;
}

static int falhas = 0, testes = 0;

static void confere(const char *nome, int v[], int n) {
    static int copia[2000];
    int esperado = temRepetido_v0(v, n);
    for (int ver = 1; ver < 7; ver++) {
        memcpy(copia, v, sizeof(int) * (n > 0 ? n : 1));
        int obtido = VERSOES[ver](copia, n);
        testes++;
        if (obtido != esperado) {
            falhas++;
            printf("FALHA: %s, n=%d, v%d devolveu %d, v0 devolveu %d\n", nome, n, ver, obtido, esperado);
        }
    }
}

int main(void) {
    static int v[2000];
    int com_repetido = 0, sem_repetido = 0;

    /* 1) entradas aleatorias */
    for (int t = 0; t < 5000; t++) {
        int n = (int)(aleat() % 301);
        int faixas[] = {1, 5, 50, 300, 1000, K};
        int R = faixas[aleat() % 6];
        for (int i = 0; i < n; i++) v[i] = (int)(aleat() % (unsigned long long)(R + 1));
        if (temRepetido_v0(v, n)) com_repetido++; else sem_repetido++;
        confere("aleatorio", v, n);
    }

    /* 2) casos de borda */
    int n;
    confere("vetor vazio (n = 0)", v, 0);
    v[0] = 5; confere("1 elemento", v, 1);
    v[0] = 0; v[1] = 0; confere("2 iguais", v, 2);
    v[0] = 0; v[1] = K; confere("2 diferentes, extremos 0 e K", v, 2);
    n = 1000; for (int i = 0; i < n; i++) v[i] = 9; confere("todos iguais", v, n);
    n = 1000; for (int i = 0; i < n; i++) v[i] = i; confere("crescente sem repetidos", v, n);
    n = 1000; for (int i = 0; i < n; i++) v[i] = n - i; confere("decrescente sem repetidos", v, n);
    n = 1000; for (int i = 0; i < n; i++) v[i] = i; v[n - 1] = v[n - 2]; confere("repetido so nas 2 ultimas posicoes", v, n);
    n = 1000; for (int i = 0; i < n; i++) v[i] = i + 1; v[n - 1] = v[0]; confere("repetido na primeira e na ultima", v, n);
    n = 1000; for (int i = 0; i < n; i++) v[i] = i / 2; confere("crescente com pares repetidos", v, n);
    n = 3; v[0] = 0; v[1] = K; v[2] = K; confere("repetido no valor maximo K", v, n);
    n = 3; v[0] = 0; v[1] = K; v[2] = 0; confere("repetido no valor minimo 0", v, n);

    /* a v6 e chamada varias vezes seguidas: o vetor de marcacao precisa ser zerado a cada chamada */
    v[0] = 1; v[1] = 2; confere("chamada depois de outra (v6 reinicia as marcas)", v, 2);

    printf("entradas aleatorias: %d com repetido, %d sem repetido\n", com_repetido, sem_repetido);
    printf("comparacoes feitas: %d (6 versoes x %d entradas)\n", testes, testes / 6);
    printf("%s\n", falhas == 0 ? "RESULTADO: todas as versoes deram a mesma saida da v0"
                               : "RESULTADO: houve falhas");
    return falhas != 0;
}
