
#include <stdio.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX];

// DFS Function
void DFS(int vertex, int n) {

    visited[vertex] = 1;

    printf("%d ", vertex);

    // Visit adjacent vertices
    for (int i = 0; i < n; i++) {

        if (graph[vertex][i] == 1 && visited[i] == 0) {
            DFS(i, n);
        }
    }
}

int main() {
    int n, e, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices.");
        return 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v):\n");

    for (int i = 0; i < e; i++) {
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge.");
            return 0;
        }

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    if (start < 0 || start >= n) {
        printf("Invalid starting vertex.");
        return 0;
    }

    printf("DFS Traversal: ");

    DFS(start, n);

    return 0;
}
