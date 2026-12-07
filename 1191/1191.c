/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 7/12/26
Objetivo    : Reconstruir uma arvore binaria a partir dos percursos prefixo e infixo e exibir o posfixo
Dificuldade : Dividir recursivamente o percurso infixo usando a raiz encontrada no prefixo
Uso de IA   : Nenhum
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char info;
    struct node *dir;
    struct node *esq;
} Node;

Node* criarNode(char valor) {
    Node *novo = (Node *) malloc(sizeof(Node));
    novo->info = valor;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}

int buscarIndice(char *infixa, int inicio, int fim, char valor) {
    for (int i = inicio; i <= fim; i++) {
        if (infixa[i] == valor) {
            return i;
        }
    }
    return -1;
}

Node* construirArvore(char *prefixa, char *infixa, int inicio, int fim, int *indicePrefixa) {
    if (inicio > fim) {
        return NULL;
    }

    char atual = prefixa[*indicePrefixa];
    (*indicePrefixa)++;

    Node *raiz = criarNode(atual);

    if (inicio == fim) {
        return raiz;
    }

    int pos = buscarIndice(infixa, inicio, fim, atual);

    raiz->esq = construirArvore(prefixa, infixa, inicio, pos - 1, indicePrefixa);
    raiz->dir = construirArvore(prefixa, infixa, pos + 1, fim, indicePrefixa);

    return raiz;
}

void posfixa(Node *raiz) {
    if (raiz == NULL) {
        return;
    }

    posfixa(raiz->esq);
    posfixa(raiz->dir);
    printf("%c", raiz->info);
}

void liberarArvore(Node *raiz) {
    if (raiz == NULL) {
        return;
    }

    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    free(raiz);
}

int main(int argc, char const *argv[]) {
    char prefixa[30];
    char infixa[30];

    while (scanf("%s %s", prefixa, infixa) != EOF) {
        int indicePrefixa = 0;
        int tamanho = strlen(infixa);

        Node *raiz = construirArvore(prefixa, infixa, 0, tamanho - 1, &indicePrefixa);

        posfixa(raiz);
        printf("\n");

        liberarArvore(raiz);
    }

    return 0;
}
