#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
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

/* Recursive DFS */
void dfs(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++)
        if (adj[v][i] == 1 && !visited[i])
            dfs(i);
}

/* Non-recursive DFS using an explicit stack */
void dfsStack(int start) {
    int stack[MAX * MAX], top = -1;
    int vis[MAX] = {0};
    int i, v;

    stack[++top] = start;
    while (top != -1) {
        v = stack[top--];
        if (vis[v])
            continue;
        vis[v] = 1;
        printf("%d ", v);
        for (i = n - 1; i >= 0; i--) /* reverse so smaller vertex is visited first */
            if (adj[v][i] == 1 && !vis[i])
                stack[++top] = i;
    }
}

int main() {
    int choice, s, i;

    while (1) {
        printf("\n--- GRAPH (DFS) ---\n");
        printf("1. Create Graph\n2. Display Graph\n3. DFS Traversal (recursive)\n");
        printf("4. DFS Traversal (using stack)\n5. Exit\n");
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
        case 4:
            printf("Enter starting vertex: ");
            scanf("%d", &s);
            if (s < 0 || s >= n) {
                printf("Invalid start vertex\n");
                break;
            }
            printf("DFS Traversal: ");
            if (choice == 3) {
                for (i = 0; i < n; i++)
                    visited[i] = 0;
                dfs(s);
            } else {
                dfsStack(s);
            }
            printf("\n");
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
