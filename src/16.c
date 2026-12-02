#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int n = 0;

void createGraph() {
    int edges, i, j, u, v, type;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("1. Undirected  2. Directed : ");
    scanf("%d", &type);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            adj[i][j] = 0;
    printf("Enter number of edges: ");
    scanf("%d", &edges);
    for (i = 0; i < edges; i++) {
        printf("Enter edge %d (u v), vertices 0 to %d: ", i + 1, n - 1);
        scanf("%d %d", &u, &v);
        if (u < 0 || v < 0 || u >= n || v >= n) {
            printf("Invalid edge\n");
            i--;
            continue;
        }
        adj[u][v] = 1;
        if (type == 1)
            adj[v][u] = 1;
    }
}

void displayGraph() {
    int i, j;
    if (n == 0) {
        printf("Graph not created\n");
        return;
    }
    printf("Adjacency Matrix:\n    ");
    for (i = 0; i < n; i++)
        printf("%3d", i);
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%3d ", i);
        for (j = 0; j < n; j++)
            printf("%3d", adj[i][j]);
        printf("\n");
    }
}

void bfs(int start) {
    int queue[MAX], front = 0, rear = -1;
    int visited[MAX] = {0};
    int i, v;

    if (start < 0 || start >= n) {
        printf("Invalid start vertex\n");
        return;
    }
    printf("BFS Traversal: ");
    visited[start] = 1;
    queue[++rear] = start;

    while (front <= rear) {
        v = queue[front++];
        printf("%d ", v);
        for (i = 0; i < n; i++) {
            if (adj[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
    printf("\n");
}

int main() {
    int choice, s;

    while (1) {
        printf("\n--- GRAPH (BFS) ---\n");
        printf("1. Create Graph\n2. Display Graph\n3. BFS Traversal\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            createGraph();
            break;
        case 2:
            displayGraph();
            break;
        case 3:
            printf("Enter starting vertex: ");
            scanf("%d", &s);
            bfs(s);
            break;
        case 4:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
