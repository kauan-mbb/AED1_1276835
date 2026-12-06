
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 05/12/26
Objetivo    : Encontrar o menor custo para chegar ao destino respeitando a rota.
Dificuldade : Adaptar o Dijkstra para obrigar a seguir a rota quando entrar nela.
Uso de IA   : Quase tudo. Nao tinha ideia de como fazer djikstra
-------------------------------------------------------------------------- */

#include <stdio.h>

#define INF 1000000000
#define MAX 250

int adj[MAX][MAX];
int dist[MAX];
int visitado[MAX];

int dijkstra(int N, int C, int K){

    for (int i = 0; i < N; i++){
        dist[i] = INF;
        visitado[i] = 0;
    }

    dist[K] = 0;

    for (int i = 0; i < N; i++){

        int u = -1;
        int menor = INF;

        for (int j = 0; j < N; j++){

            if (visitado[j] == 0 && dist[j] < menor){
                menor = dist[j];
                u = j;
            }
        }

        if (u == -1) break;

        visitado[u] = 1;

        if (u == C - 1) break;

        if (u < C){

            int v = u + 1;

            if (adj[u][v] != INF){

                if (dist[u] + adj[u][v] < dist[v]){
                    dist[v] = dist[u] + adj[u][v];
                }
            }
        }

        else{

            for (int v = 0; v < N; v++){

                if (adj[u][v] != INF && visitado[v] == 0){

                    if (dist[u] + adj[u][v] < dist[v]){
                        dist[v] = dist[u] + adj[u][v];
                    }
                }
            }
        }
    }

    return dist[C - 1];
}

int main(){

    int N, M, C, K;
    int u, v, P;

    while (1){

        scanf("%d %d %d %d", &N, &M, &C, &K);

        if (N == 0 && M == 0 && C == 0 && K == 0){
            break;
        }

        for (int i = 0; i < N; i++){

            for (int j = 0; j < N; j++){
                adj[i][j] = INF;
            }
        }

        for (int i = 0; i < M; i++){

            scanf("%d %d %d", &u, &v, &P);

            adj[u][v] = P;
            adj[v][u] = P;
        }

        printf("%d\n", dijkstra(N, C, K));
    }

    return 0;
}
