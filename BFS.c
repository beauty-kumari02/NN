
#include <stdio.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX];

// BFS Function
void BFS(int start, int n) {
    int queue[MAX];
    int front = 0, rear = 0;

    // Insert starting vertex
    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Traversal: ");

    while (front < rear) {

        // Remove element from queue
        int vertex = queue[front++];

        printf("%d ", vertex);

        // Visit adjacent vertices
        for (int i = 0; i < n; i++) {
            if (graph[vertex][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    int n, e, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v):\n");

    for (int i = 0; i < e; i++) {
        scanf("%d %d", &u, &v);

        graph[u][v] = 1;
        graph[v][u] = 1;  // Undirected graph
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    BFS(start, n);

    return 0;
}
