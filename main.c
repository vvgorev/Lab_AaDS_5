#include <stdio.h>
#include <limits.h>

#define INF INT_MAX

void floydWarshall(int dist[100][100], int n) {
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *f = fopen("graph.txt", "r");
    int V, E;
    fscanf(f, "%d %d", &V, &E);

    int inc[100][100];
    for (int i = 0; i < V; i++)
        for (int j = 0; j < E; j++)
            fscanf(f, "%d", &inc[i][j]);
    fclose(f);

    int adj[100][100];
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = (i == j) ? 0 : INF;

    for (int e = 0; e < E; e++) {
        int from = -1, to = -1;
        for (int v = 0; v < V; v++) {
            if (inc[v][e] == 1) from = v;
            if (inc[v][e] == -1) to = v;
        }
        if (from != -1 && to != -1)
            adj[from][to] = 1;
    }

    floydWarshall(adj, V);
    return 0;
}