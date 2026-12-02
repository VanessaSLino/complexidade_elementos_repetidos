# Elementos Repetidos - Complexidade de Algoritmos

Projeto da disciplina de Computabilidade e Complexidade de Algoritmos, com o Prof. Dr. Leonardo Angelo (Turma F, Noite. P6). 
  
Tema 4:  Elementos Repetidos.

Integrantes:

- Amanda Voss de Lima
- Daysila da Silva Santos
- Ingrid Beatriz de Lima Silva
- José Érick Domingos Lino Guedes de Araújo
- Vanessa da Silva Lino

Relatório completo: [Relatório_Elementos_Repetidos.pdf](https://github.com/VanessaSLino/complexidade_elementos_repetidos/blob/main/Relatorio_Elementos_Repetidos.pdf)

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
| v4 | guarda `v[i]` numa variável local | 2n² + 5n + 3 | Θ(n²) | 2.005.003 |
| v5 | ordena uma cópia (merge sort) e compara vizinhos | T(n) + 11n + 7 | Θ(n log n) | 190.619 |
| v6 | vetor de marcação com carimbo | 8n + 4 | Θ(n) | 8.004 |

Da v1 até a v4 mexemos só no próprio algoritmo. A v5 e a v6 são as nossas duas trocas de estratégia e são as que mudam a classe. A contagem de cada versão e as provas de Θ estão no relatório em PDF.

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
gcc -O2 -o teste_equivalencia teste_equivalencia.c
./teste_equivalencia

gcc -O2 -o experimento experimento.c
./experimento
```

Se quiser só os tempos, sem o contador, rode `./experimento x`.

Observação: no Windows sem WSL (MinGW) o código não compila, porque usamos `clock_gettime` para medir o tempo.

## Resultados

Rodamos tudo num AMD Ryzen 5 5600G, no WSL 2 (Ubuntu), compilando com `gcc -O2`. A entrada foi o pior caso do tema: vetor sem nenhum repetido.

No teste de equivalência usamos 5.000 vetores aleatórios e mais 13 casos de borda (vetor vazio, um elemento, todos iguais, ordenado, ordem inversa etc.). Todas as versões deram a mesma resposta da v0 em todos eles.

O contador de primitivas bateu exatamente com a f(n) calculada em todos os tamanhos testados.

Tempo de cada versão em milissegundos (mediana de 5 execuções):

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0,470 | 0,350 | 0,218 | 0,119 | 0,127 | 0,021 | 0,001 |
| 2.000 | 1,528 | 1,738 | 0,697 | 0,466 | 0,460 | 0,078 | 0,002 |
| 5.000 | 8,753 | 11,512 | 4,311 | 2,920 | 3,138 | 0,216 | 0,006 |
| 10.000 | 34,723 | 34,386 | 17,276 | 11,446 | 11,476 | 0,479 | 0,008 |
| 20.000 | 136,921 | 148,611 | 68,291 | 45,417 | 45,689 | 1,017 | 0,016 |
| 30.000 | 308,244 | 406,730 | 153,741 | 103,081 | 101,478 | 1,586 | 0,024 |
| 40.000 | 544,902 | 550,920 | 272,463 | 181,029 | 181,865 | 2,210 | 0,032 |
| 50.000 | 862,080 | 878,394 | 431,249 | 287,240 | 284,186 | 2,812 | 0,039 |

Em n = 50.000, a v0 levou 862 ms e a v6 levou 0,039 ms, ou seja, a v6 ficou cerca de 22 mil vezes mais rápida. Só com as melhorias do próprio algoritmo (da v0 até a v4) o tempo caiu para mais ou menos um terço; as maiores quedas vieram das trocas de estratégia (v5 e v6).
