
def tsp(graph, n):
    VISITED_ALL = (1 << n) - 1

    dp = {}

    def solve(city, mask):
        if mask == VISITED_ALL:
            return graph[city][0]

        if (city, mask) in dp:
            return dp[(city, mask)]

        ans = float('inf')

        for next_city in range(n):
            if (mask & (1 << next_city)) == 0:
                cost = graph[city][next_city] + solve(
                    next_city,
                    mask | (1 << next_city)
                )

                ans = min(ans, cost)

        dp[(city, mask)] = ans
        return ans

    return solve(0, 1)


# Main program
n = int(input("Enter number of cities: "))

print("Enter cost matrix:")
graph = []

for i in range(n):
    row = list(map(int, input().split()))
    graph.append(row)

if any(len(row) != n for row in graph):
    print("Invalid cost matrix")
else:
    result = tsp(graph, n)
    print("Minimum travelling cost:", result)
