/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 7/12/26
Objetivo    : Implementar operacoes de insercao, busca, remocao e percursos em uma Arvore Binaria de Busca
Dificuldade : Implementacao da remocao substituindo pelo antecessor (maior da subarvore esquerda) e formatacao da saida sem espaco extra
Uso de IA   : Uso para correcao de bugs
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int info;
    struct node *dir;
    struct node *esq;
} Node;

Node* criarNode(int valor) {
    Node *novo = (Node *) malloc(sizeof(Node));
    novo->info = valor;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}

Node* inserir(Node *raiz, int valor) {
    if (raiz == NULL) {
        return criarNode(valor);
    }

    if (raiz->info > valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (raiz->info < valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

int buscar(Node *raiz, int valor) {
    if (raiz == NULL) {
        return 0;
    }

    if (raiz->info == valor) {
        return 1;
    }

    if (raiz->info > valor) {
        return buscar(raiz->esq, valor);
    } else {
        return buscar(raiz->dir, valor);
    }
}

Node* encontrarMaior(Node *raiz) {
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz;
}

Node* remover(Node *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->info > valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (raiz->info < valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }
        else if (raiz->esq == NULL) {
            Node *temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            Node *temp = raiz->esq;
            free(raiz);
            return temp;
        }
        else {
            Node *antecessor = encontrarMaior(raiz->esq);
            raiz->info = antecessor->info;
            raiz->esq = remover(raiz->esq, antecessor->info);
        }
    }

    return raiz;
}

void infixa(Node *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    infixa(raiz->esq, primeiro);

    if (*primeiro) {
        printf("%d", raiz->info);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->info);
    }

    infixa(raiz->dir, primeiro);
}

void prefixa(Node *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    if (*primeiro) {
        printf("%d", raiz->info);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->info);
    }

    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(Node *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);

    if (*primeiro) {
        printf("%d", raiz->info);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->info);
    }
}

int main(int argc, char const *argv[]) {
    Node *raiz = NULL;
    char comando[15];

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            int valor;
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        } else if (strcmp(comando, "P") == 0) {
            int valor;
            scanf("%d", &valor);
            if (buscar(raiz, valor)) {
                printf("%d existe\n", valor);
            } else {
                printf("%d nao existe\n", valor);
            }
        } else if (strcmp(comando, "R") == 0) {
            int valor;
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
        } else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
