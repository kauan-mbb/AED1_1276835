/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 7/12/26
Objetivo    : Construir e imprimir matrizes quadradas de potencias de 2 alinhadas a direita
Dificuldade : Calcular a largura T do maior numero e formatar a impressao sem espaco extra no fim da linha
Uso de IA   : Nenhum
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int contarDigitos(int valor) {
    int digitos = 0;

    if (valor == 0) {
        return 1;
    }

    while (valor > 0) {
        valor /= 10;
        digitos++;
    }

    return digitos;
}

int main(int argc, char const *argv[]) {
    int N;

    while (scanf("%d", &N) == 1 && N != 0) {
        int matriz[20][20];
        int inicioLinha = 1;

        for (int i = 0; i < N; i++) {
            int valorAtual = inicioLinha;
            for (int j = 0; j < N; j++) {
                matriz[i][j] = valorAtual;
                valorAtual *= 2;
            }
            inicioLinha *= 2;
        }

        int maior = matriz[N - 1][N - 1];
        int T = contarDigitos(maior);

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (j == 0) {
                    printf("%*d", T, matriz[i][j]);
                } else {
                    printf(" %*d", T, matriz[i][j]);
                }
            }
            printf("\n");
        }

        printf("\n");
    }

    return 0;
}
