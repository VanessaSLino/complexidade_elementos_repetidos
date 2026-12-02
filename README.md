# Elementos Repetidos - Complexidade de Algoritmos

Projeto da disciplina de Computabilidade e Complexidade de Algoritmos, com o Prof. Dr. Leonardo Angelo (Turma F, Noite. P6). 
  
Tema 4:  Elementos Repetidos.

Integrantes:

- Amanda Voss de Lima
- Daysila da Silva Santos
- Ingrid Beatriz de Lima Silva
- José Érick Domingos Lino Guedes de Araújo
- Vanessa da Silva Lino

## O problema

A função `temRepetido(v, n)` recebe um vetor e diz se existe algum valor repetido nele (devolve 1) ou não (devolve 0). Os valores ficam entre 0 e K, e nos testes usamos K = 100.000.

Partimos do código disponibilizado no material de instruções (a v0), que compara todos os pares (i, j) e por isso é Θ(n²). A partir dele fizemos 6 refatorações, uma em cima da outra, sempre diminuindo a f(n). Depois testamos se todas continuam dando a mesma resposta da v0 e medimos o tempo de cada uma.

## As versões

| Versão | O que mudou | f(n) no pior caso | Classe | f(1.000) |
|---|---|---|---|---|
| v0 | código original do professor | 8n² + 4 | Θ(n²) | 8.000.004 |
| v1 | para no primeiro repetido (`return 1`) | 7n² + n + 3 | Θ(n²) | 7.001.003 |
| v2 | j começa em i + 1 (laço triangular) | 3,5n² + 1,5n + 3 | Θ(n²) | 3.501.503 |
| v3 | tira o teste `i != j` | 2,5n² + 2,5n + 3 | Θ(n²) | 2.502.503 |
| v4 | laço de fora vai só até n - 1 | 2,5n² + 2,5n | Θ(n²) | 2.502.500 |
| v5 | guarda `v[i]` numa variável local | 2n² + 5n - 2 | Θ(n²) | 2.004.998 |
| v6 | vetor de marcação (troca de estratégia) | 8n + 4K + 9 | Θ(n + K) | 408.009 |

Da v1 até a v5 mexemos só no próprio algoritmo. A v6 foi a nossa única troca de estratégia e é a única que muda a classe. A contagem linha por linha de cada versão e as provas de Θ estão no relatório em PDF.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `versoes.h` | as 7 versões (v0 a v6) |
| `contador.h` | as mesmas versões com um contador de primitivas, para comparar com a f(n) |
| `teste_equivalencia.c` | teste que compara a saída de cada versão com a da v0 |
| `experimento.c` | mede o contador e o tempo de execução de cada versão |
| `Makefile` | atalhos para compilar e rodar |
| `contador.csv`, `tempos.csv`, `extra_todos_iguais.csv` | resultados que obtivemos |

## Como rodar

Precisa ter o gcc instalado. Usamos Linux (no Windows, pelo WSL com Ubuntu).

```
make teste
make rodar
```

O `make teste` roda o teste de equivalência e o `make rodar` roda o experimento, que gera os arquivos .csv. O experimento demora uns 3 minutos.

Sem o make, dá para compilar direto:

```
gcc -O2 -falign-loops=32 -o teste_equivalencia teste_equivalencia.c
./teste_equivalencia

gcc -O2 -falign-loops=32 -o experimento experimento.c
./experimento
```

Se quiser só os tempos, sem o contador, rode `./experimento x`.

Observação: no Windows sem WSL (MinGW) o código não compila, porque usamos `clock_gettime` para medir o tempo.

## Resultados

Rodamos tudo num AMD Ryzen 5 5600G, no WSL 2 (Ubuntu), compilando com `gcc -O2 -falign-loops=32`. A entrada foi o pior caso do tema: vetor sem nenhum repetido.

No teste de equivalência usamos 5.000 vetores aleatórios e mais 13 casos de borda (vetor vazio, um elemento, todos iguais, ordenado, ordem inversa etc.). Todas as versões deram a mesma resposta da v0 em todos eles.

O contador de primitivas bateu exatamente com a f(n) calculada em todos os tamanhos testados.

Tempo de cada versão em milissegundos (mediana de 5 execuções):

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0,353 | 0,350 | 0,217 | 0,118 | 0,118 | 0,118 | 0,001 |
| 2.000 | 1,396 | 1,401 | 0,703 | 0,518 | 0,544 | 0,467 | 0,003 |
| 5.000 | 8,695 | 8,850 | 4,325 | 2,967 | 2,868 | 2,866 | 0,005 |
| 10.000 | 34,499 | 34,193 | 17,197 | 11,570 | 11,384 | 11,624 | 0,009 |
| 20.000 | 136,841 | 136,449 | 68,284 | 45,778 | 45,726 | 45,455 | 0,015 |
| 30.000 | 306,634 | 321,733 | 153,393 | 102,564 | 102,761 | 102,405 | 0,027 |
| 40.000 | 547,513 | 562,082 | 272,840 | 182,795 | 182,102 | 182,261 | 0,028 |
| 50.000 | 855,663 | 854,500 | 426,582 | 284,298 | 284,137 | 285,770 | 0,031 |

Em n = 50.000, a v0 levou 855 ms e a v6 levou 0,031 ms, ou seja, a v6 ficou cerca de 27 mil vezes mais rápida. Só com as melhorias do próprio algoritmo (da v0 até a v5) o tempo caiu para mais ou menos um terço.

### Por que usamos -falign-loops=32

Na primeira medição a v4 ficou mais lenta que a v3, mesmo fazendo menos operações. Descobrimos que o compilador tinha colocado o laço da v4 numa posição ruim da memória. Com a opção `-falign-loops=32`, todos os laços ficam alinhados do mesmo jeito e a v4 passou a ter o mesmo tempo da v3. A opção vale para todas as versões.
