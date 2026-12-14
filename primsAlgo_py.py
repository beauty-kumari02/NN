
def prim(graph, n):
    selected = [False] * n
    selected[0] = True

    edges = 0
    total_cost = 0

    print("\nMinimum Spanning Tree:")

    while edges < n - 1:
        minimum = float('inf')
        x = -1
        y = -1

        # Find minimum weight edge
        # between selected and unselected vertices
        for i in range(n):
            if selected[i]:
                for j in range(n):
                    if not selected[j] and graph[i][j] != 0:
                        if graph[i][j] < minimum:
                            minimum = graph[i][j]
                            x = i
                            y = j

        if x == -1:
            print("Graph is disconnected!")
            return

        print(x, "-", y, ":", minimum)

        selected[y] = True
        total_cost += minimum
        edges += 1

    print("Minimum Cost:", total_cost)


# User input
n = int(input("Enter number of vertices: "))
e = int(input("Enter number of edges: "))

graph = [[0] * n for _ in range(n)]

print("Enter edges (u v weight):")

for i in range(e):
    u, v, w = map(int, input().split())

    graph[u][v] = w
    graph[v][u] = w

prim(graph, n)
