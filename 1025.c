/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 7/12/26
Objetivo    : Ordenar os marmores e encontrar a primeira ocorrencia de cada numero consultado
Dificuldade : Garantir que a busca binaria retorne o menor indice quando ha numeros repetidos
Uso de IA   : Entender a logica do programa
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int buscarPrimeiro(int *vetor, int n, int alvo) {
    int inicio = 0;
    int fim = n - 1;
    int resposta = -1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (vetor[meio] == alvo) {
            resposta = meio;
            fim = meio - 1;
        } else if (vetor[meio] < alvo) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return resposta;
}

int main(int argc, char const *argv[]) {
    int N, Q;
    int caso = 1;

    while (scanf("%d %d", &N, &Q) == 2 && (N != 0 || Q != 0)) {
        int *marmores = (int *) malloc(N * sizeof(int));

        for (int i = 0; i < N; i++) {
            scanf("%d", &marmores[i]);
        }

        qsort(marmores, N, sizeof(int), comparar);

        printf("CASE# %d:\n", caso++);

        for (int i = 0; i < Q; i++) {
            int consulta;
            scanf("%d", &consulta);

            int pos = buscarPrimeiro(marmores, N, consulta);

            if (pos != -1) {
                printf("%d found at %d\n", consulta, pos + 1);
            } else {
                printf("%d not found\n", consulta);
            }
        }

        free(marmores);
    }

    return 0;
}
