
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 28/11/26
Objetivo    : Montar uma arvore binaria de busca e mostrar seus percursos.
Dificuldade : Implementar os tres percursos recursivos sem errar a ordem.
Uso de IA   : Usei pra entender pq aqui eu precisava de uma struct diferentemente do anterior
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int valor;
    struct Node *esq;
    struct Node *dir;
}Node;

Node *inserir(Node *raiz, int valor){
    if (raiz == NULL){
        Node *novo = (Node*) malloc(sizeof(Node));
        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }

    if (valor < raiz->valor){
        raiz->esq = inserir(raiz->esq, valor);
    }
    else{
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

void prefixo(Node *raiz, int *primeiro){
    if (raiz != NULL){
        if (!(*primeiro)) printf(" ");
        printf("%d", raiz->valor);
        *primeiro = 0;

        prefixo(raiz->esq, primeiro);
        prefixo(raiz->dir, primeiro);
    }
}

void infixo(Node *raiz, int *primeiro){
    if (raiz != NULL){
        infixo(raiz->esq, primeiro);

        if (!(*primeiro)) printf(" ");
        printf("%d", raiz->valor);
        *primeiro = 0;

        infixo(raiz->dir, primeiro);
    }
}

void posfixo(Node *raiz, int *primeiro){
    if (raiz != NULL){
        posfixo(raiz->esq, primeiro);
        posfixo(raiz->dir, primeiro);

        if (!(*primeiro)) printf(" ");
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
}

void liberar(Node *raiz){
    if (raiz != NULL){
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

int main(){

    int C, N, valor;

    scanf("%d", &C);

    for (int caso = 1; caso <= C; caso++){

        Node *raiz = NULL;

        scanf("%d", &N);

        for (int i = 0; i < N; i++){
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", caso);

        int primeiro = 1;
        printf("Pre.: ");
        prefixo(raiz, &primeiro);
        printf("\n");

        primeiro = 1;
        printf("In..: ");
        infixo(raiz, &primeiro);
        printf("\n");

        primeiro = 1;
        printf("Post: ");
        posfixo(raiz, &primeiro);
        printf("\n\n");

        liberar(raiz);
    }

    return 0;
}
