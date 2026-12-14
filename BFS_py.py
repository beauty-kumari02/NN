
from collections import deque

def BFS(graph, start, n):
    visited = [False] * n
    queue = deque()

    # Start from the given vertex
    visited[start] = True
    queue.append(start)

    print("BFS Traversal:", end=" ")

    while queue:
        vertex = queue.popleft()
        print(vertex, end=" ")

        # Visit all adjacent vertices
        for neighbour in graph[vertex]:
            if not visited[neighbour]:
                visited[neighbour] = True
                queue.append(neighbour)


# Take input from user
n = int(input("Enter number of vertices: "))
e = int(input("Enter number of edges: "))

graph = [[] for _ in range(n)]

print("Enter edges (u v):")

for i in range(e):
    u, v = map(int, input().split())

    graph[u].append(v)
    graph[v].append(u)  # Undirected graph

start = int(input("Enter starting vertex: "))

BFS(graph, start, n)
