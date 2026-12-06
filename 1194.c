
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 27/11/26
Objetivo    : Encontrar o percurso posfixo usando os percursos prefixo e infixo.
Dificuldade : Reconstruir a arvore identificando a raiz e suas sub-arvores.
Uso de IA   : Nenhum
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

void posfixo(char prefixo[], char infixo[], int inicio, int fim, int *indice){

    if (inicio > fim) return;

    char raiz = prefixo[*indice];
    (*indice)++;

    int posicao;

    for (posicao = inicio; posicao <= fim; posicao++){
        if (infixo[posicao] == raiz) break;
    }

    posfixo(prefixo, infixo, inicio, posicao - 1, indice);
    posfixo(prefixo, infixo, posicao + 1, fim, indice);

    printf("%c", raiz);
}

int main(){

    int C, N;
    char prefixo[53], infixo[53];

    scanf("%d", &C);

    for (int i = 0; i < C; i++){

        scanf("%d %s %s", &N, prefixo, infixo);

        int indice = 0;

        posfixo(prefixo, infixo, 0, N - 1, &indice);

        printf("\n");
    }

    return 0;
}
