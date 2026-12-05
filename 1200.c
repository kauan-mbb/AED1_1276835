
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 27/11/26
Objetivo    : Inserir, pesquisar e mostrar caracteres de uma arvore binaria.
Dificuldade : Interpretar os comandos de entrada e realizar cada operacao
              corretamente na arvore.
Uso de IA   : Fazer o main
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node{

    char valor;

    struct Node *esq;
    struct Node *dir;

}Node;

Node *inserir(Node *raiz, char valor){

    if(raiz == NULL){

        Node *novo = (Node*) malloc(sizeof(Node));

        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;

        return novo;

    }

    if(valor < raiz->valor){

        raiz->esq = inserir(raiz->esq, valor);

    }else if(valor > raiz->valor){

        raiz->dir = inserir(raiz->dir, valor);

    }

    return raiz;

}

int pesquisar(Node *raiz, char valor){

    if(raiz == NULL) return 0;

    if(raiz->valor == valor) return 1;

    if(valor < raiz->valor){

        return pesquisar(raiz->esq, valor);

    }else{

        return pesquisar(raiz->dir, valor);

    }

}

void infixo(Node *raiz, int *primeiro){

    if(raiz == NULL) return;

    infixo(raiz->esq, primeiro);

    if(*primeiro == 0) printf(" ");

    printf("%c", raiz->valor);

    *primeiro = 0;

    infixo(raiz->dir, primeiro);

}

void prefixo(Node *raiz, int *primeiro){

    if(raiz == NULL) return;

    if(*primeiro == 0) printf(" ");

    printf("%c", raiz->valor);

    *primeiro = 0;

    prefixo(raiz->esq, primeiro);
    prefixo(raiz->dir, primeiro);

}

void posfixo(Node *raiz, int *primeiro){

    if(raiz == NULL) return;

    posfixo(raiz->esq, primeiro);
    posfixo(raiz->dir, primeiro);

    if(*primeiro == 0) printf(" ");

    printf("%c", raiz->valor);

    *primeiro = 0;

}

void liberar(Node *raiz){

    if(raiz == NULL) return;

    liberar(raiz->esq);
    liberar(raiz->dir);

    free(raiz);

}

int main(){

    Node *raiz = NULL;

    char comando[20];
    char valor;

    while(scanf("%s", comando) != EOF){

        if(strcmp(comando, "I") == 0){

            scanf(" %c", &valor);

            raiz = inserir(raiz, valor);

        }else if(strcmp(comando, "P") == 0){

            scanf(" %c", &valor);

            if(pesquisar(raiz, valor)){

                printf("%c existe\n", valor);

            }else{

                printf("%c nao existe\n", valor);

            }

        }else if(strcmp(comando, "INFIXA") == 0){

            int primeiro = 1;

            infixo(raiz, &primeiro);

            printf("\n");

        }else if(strcmp(comando, "PREFIXA") == 0){

            int primeiro = 1;

            prefixo(raiz, &primeiro);

            printf("\n");

        }else if(strcmp(comando, "POSFIXA") == 0){

            int primeiro = 1;

            posfixo(raiz, &primeiro);

            printf("\n");

        }

    }

    liberar(raiz);

    return 0;

}
