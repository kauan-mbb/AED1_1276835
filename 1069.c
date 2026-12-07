/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 7/12/26
Objetivo    : Contar quantos pares de diamantes podem ser extraidos de cada sequencia ignorando a areia
Dificuldade : Simular o empilhamento e desempilhamento das aberturas e fechamentos de diamantes
Uso de IA   : Relembrar como fazeer pilhas
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char info;
    struct node *prox;
} Node;

Node* criarNode(char valor) {
    Node *novo = (Node *) malloc(sizeof(Node));
    novo->info = valor;
    novo->prox = NULL;
    return novo;
}

Node* empilhar(Node *topo, char valor) {
    Node *novo = criarNode(valor);
    novo->prox = topo;
    return novo;
}

Node* desempilhar(Node *topo) {
    if (topo == NULL) {
        return NULL;
    }

    Node *temp = topo;
    topo = topo->prox;
    free(temp);
    return topo;
}

void liberarPilha(Node *topo) {
    while (topo != NULL) {
        topo = desempilhar(topo);
    }
}

int contarDiamantes(char *linha) {
    Node *topo = NULL;
    int diamantes = 0;

    for (int i = 0; linha[i] != '\0'; i++) {
        if (linha[i] == '<') {
            topo = empilhar(topo, '<');
        } else if (linha[i] == '>') {
            if (topo != NULL) {
                topo = desempilhar(topo);
                diamantes++;
            }
        }
    }

    liberarPilha(topo);
    return diamantes;
}

int main(int argc, char const *argv[]) {
    int N;
    if (scanf("%d", &N) != 1) {
        return 0;
    }

    char linha[1005];

    for (int i = 0; i < N; i++) {
        scanf("%s", linha);
        printf("%d\n", contarDiamantes(linha));
    }

    return 0;
}
