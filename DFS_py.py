
def DFS(graph, vertex, visited):
    visited[vertex] = True
    print(vertex, end=" ")

    # Visit all adjacent vertices
    for neighbour in graph[vertex]:
        if not visited[neighbour]:
            DFS(graph, neighbour, visited)


# Take input from user
n = int(input("Enter number of vertices: "))
e = int(input("Enter number of edges: "))

graph = [[] for _ in range(n)]

print("Enter edges (u v):")

for i in range(e):
    u, v = map(int, input().split())

    graph[u].append(v)
    graph[v].append(u)

start = int(input("Enter starting vertex: "))

visited = [False] * n

print("DFS Traversal:", end=" ")
DFS(graph, start, visited)
