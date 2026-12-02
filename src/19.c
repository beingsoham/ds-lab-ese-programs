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

void printPath(int parent[], int v) {
    if (parent[v] == -1) {
        printf("%d", v);
        return;
    }
    printPath(parent, parent[v]);
    printf(" -> %d", v);
}

void dijkstra(int src) {
    int dist[MAX], visited[MAX] = {0}, parent[MAX];
    int i, j, u, min;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (i = 0; i < n - 1; i++) {
        /* pick unvisited vertex with smallest distance */
        min = INF;
        u = -1;
        for (j = 0; j < n; j++)
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        if (u == -1)
            break; /* remaining vertices unreachable */
        visited[u] = 1;

        /* relax edges from u */
        for (j = 0; j < n; j++)
            if (!visited[j] && cost[u][j] != INF &&
                dist[u] + cost[u][j] < dist[j]) {
                dist[j] = dist[u] + cost[u][j];
                parent[j] = u;
            }
    }

    printf("\nVertex\tDistance\tPath\n");
    for (i = 0; i < n; i++) {
        if (dist[i] == INF) {
            printf("%d\tINF\t\tunreachable\n", i);
        } else {
            printf("%d\t%d\t\t", i, dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }
}

int main() {
    int s;
    readGraph();
    printf("Enter source vertex (0 to %d): ", n - 1);
    scanf("%d", &s);
    dijkstra(s);
    return 0;
}
