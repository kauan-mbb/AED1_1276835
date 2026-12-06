
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 01/12/26
Objetivo    : Calcular quantos movimentos sao necessarios para desenhar o labirinto.
Dificuldade : Percorrer os vertices alcancaveis sem contar arestas repetidas.
Uso de IA   : Me ajudou a interpretar a logica do programa
-------------------------------------------------------------------------- */

#include <stdio.h>

int adj[100][100];
int visitado[100];
int vertices;
int movimentos;

void dfs(int inicio){

    visitado[inicio] = 1;

    for (int i = 0; i < vertices; i++){

        if (adj[inicio][i] == 1 && visitado[i] == 0){

            movimentos++;

            dfs(i);
        }
    }
}

int main(){

    int T, inicio, A;
    int u, v;

    scanf("%d", &T);

    while (T--){

        scanf("%d", &inicio);
        scanf("%d %d", &vertices, &A);

        for (int i = 0; i < vertices; i++){
            visitado[i] = 0;

            for (int j = 0; j < vertices; j++){
                adj[i][j] = 0;
            }
        }

        movimentos = 0;

        for (int i = 0; i < A; i++){

            scanf("%d %d", &u, &v);

            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        dfs(inicio);

        printf("%d\n", movimentos * 2);
    }

    return 0;
}
