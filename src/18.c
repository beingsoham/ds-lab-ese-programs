#include <stdio.h>

#define MAX 20
#define INF 99999

int cost[MAX][MAX];
int n;

void readGraph() {
    int i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter cost adjacency matrix (0 if no edge):\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
}

void prims(int start) {
    int visited[MAX] = {0};
    int dist[MAX], parent[MAX];
    int i, j, u, min, total = 0;

    for (i = 0; i < n; i++) {
        dist[i] = cost[start][i];
        parent[i] = start;
    }
    visited[start] = 1;
    dist[start] = 0;

    printf("\nEdges in MST:\n");
    for (i = 1; i < n; i++) {
        /* pick the nearest unvisited vertex */
        min = INF;
        u = -1;
        for (j = 0; j < n; j++)
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        if (u == -1) {
            printf("Graph is not connected\n");
            return;
        }
        visited[u] = 1;
        total += min;
        printf("%d - %d  (cost %d)\n", parent[u], u, min);

        /* update distances of remaining vertices */
        for (j = 0; j < n; j++)
            if (!visited[j] && cost[u][j] < dist[j]) {
                dist[j] = cost[u][j];
                parent[j] = u;
            }
    }
    printf("Total cost of MST = %d\n", total);
}

int main() {
    int s;
    readGraph();
    printf("Enter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &s);
    prims(s);
    return 0;
}
