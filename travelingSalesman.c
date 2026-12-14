
#include <stdio.h>

#define INF 999999
#define MAX 15

int n;
int graph[MAX][MAX];
int dp[1 << MAX][MAX];

int min(int a, int b) {
    return (a < b) ? a : b;
}

int tsp(int mask, int pos) {

    int ALL_VISITED = (1 << n) - 1;

    if (mask == ALL_VISITED) {
        return graph[pos][0];
    }

    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;

    for (int city = 0; city < n; city++) {

        if ((mask & (1 << city)) == 0) {

            int newCost = graph[pos][city] +
                          tsp(mask | (1 << city), city);

            ans = min(ans, newCost);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    printf("Enter number of cities: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of cities");
        return 0;
    }

    printf("Enter cost matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    for (int i = 0; i < (1 << n); i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = -1;
        }
    }

    int result = tsp(1, 0);

    printf("Minimum travelling cost: %d\n", result);

    return 0;
}
