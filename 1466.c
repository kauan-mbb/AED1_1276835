/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 30/11/26
Objetivo    : Implrimri uma arvore organizada na ordem de cima pra baixo da esquerda apra a direita.
Dificuldade : O uso de uma especie de bfs para organizar os valores em FIFO
Uso de IA   : Usado apra entender como construir a ultima funcao.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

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

void percursoNivel(Node *raiz) {
    if (raiz == NULL) {
        return;
    }

    Node *fila[505];
    int inicio = 0;
    int fim = 0;
    int primeiro = 1;

    fila[fim++] = raiz;

    while (inicio < fim) {
        Node *atual = fila[inicio++];

        if (primeiro) {
            printf("%d", atual->info);
            primeiro = 0;
        } else {
            printf(" %d", atual->info);
        }

        if (atual->esq != NULL) {
            fila[fim++] = atual->esq;
        }
        if (atual->dir != NULL) {
            fila[fim++] = atual->dir;
        }
    }

    printf("\n");
}

int main(int argc, char const *argv[]) {
    int c;
    if (scanf("%d", &c) != 1) {
        return 0;
    }

    for (int i = 1; i <= c; i++) {
        int N;
        scanf("%d", &N);
        Node *raiz = NULL;

        for (int j = 0; j < N; j++) {
            int x;
            scanf("%d", &x);
            raiz = inserir(raiz, x);
        }

        printf("Case %d:\n", i);
        percursoNivel(raiz);
        printf("\n");
    }

    return 0;
}
