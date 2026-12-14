
#include <stdio.h>

#define MAX 100
#define INF 999999

int main() {
    int n, e;
    int graph[MAX][MAX];
    int selected[MAX] = {0};

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices.");
        return 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &e);

    // Initialize graph
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = INF;
        }
    }

    printf("Enter edges (u v weight):\n");

    for (int i = 0; i < e; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);

        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            printf("Invalid edge.");
            return 0;
        }

        graph[u][v] = w;
        graph[v][u] = w;
    }

    selected[0] = 1;

    int edges = 0;
    int totalCost = 0;

    printf("\nMinimum Spanning Tree:\n");

    while (edges < n - 1) {
        int min = INF;
        int x = -1, y = -1;

        // Find minimum weight edge
        for (int i = 0; i < n; i++) {
            if (selected[i]) {
                for (int j = 0; j < n; j++) {

                    if (!selected[j] && graph[i][j] < min) {
                        min = graph[i][j];
                        x = i;
                        y = j;
                    }
                }
            }
        }

        if (x == -1) {
            printf("Graph is disconnected!\n");
            return 0;
        }

        printf("%d - %d : %d\n", x, y, min);

        selected[y] = 1;
        totalCost += min;
        edges++;
    }

    printf("Minimum Cost: %d\n", totalCost);

    return 0;
}
