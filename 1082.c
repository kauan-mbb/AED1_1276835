/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Kauan Bocoli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 4/12/26
Objetivo    : Exibir os "caminhos" formados entre os vetores conectados em uma lista adjacente
Dificuldade : Implementacao do dfs
Uso de IA   : Usei pois a minha versao nao estava sendo aceita pelo beecrowd
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <string.h>

int adj[26][26];
int visitado[26];
int componente[26];
int V, E;

void dfs(int u) {
    visitado[u] = 1;
    componente[u] = 1;

    for (int v = 0; v < V; v++) {
        if (adj[u][v] == 1 && visitado[v] == 0) {
            dfs(v);
        }
    }
}

int main() {
    int N;
    scanf("%d", &N);

    for (int caso = 1; caso <= N; caso++) {
        scanf("%d %d", &V, &E);

        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < E; i++) {
            char c1, c2;
            scanf(" %c %c", &c1, &c2);
            int u = c1 - 'a';
            int v = c2 - 'a';
            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        printf("Case #%d:\n", caso);
        int totalComponentes = 0;

        for (int i = 0; i < V; i++) {
            if (visitado[i] == 0) {
                totalComponentes++;
                memset(componente, 0, sizeof(componente));
                
                dfs(i);

                for (int j = 0; j < V; j++) {
                    if (componente[j] == 1) {
                        printf("%c,", j + 'a');
                    }
                }
                printf("\n");
            }
        }

        printf("%d connected components\n\n", totalComponentes);
    }

    return 0;
}