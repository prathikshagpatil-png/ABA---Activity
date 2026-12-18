#include <stdio.h>
#define MAX 20

int graph[MAX][MAX], visited[MAX], n;

void DFS(int vertex) {
    int i;
    visited[vertex] = 1;
    printf("%d ", vertex + 1);
    for (i = 0; i < n; i++) {
        if (graph[vertex][i] && !visited[i]) DFS(i);
    }
}

int main(void) {
    int edges, i, u, v, start;
    printf("Number of people (max %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) return 1;
    printf("Number of friendship links: ");
    scanf("%d", &edges);
    printf("Enter pairs of connected people (1 to %d):\n", n);
    for (i = 0; i < edges; i++) {
        scanf("%d%d", &u, &v);
        if (u >= 1 && u <= n && v >= 1 && v <= n)
            graph[u-1][v-1] = graph[v-1][u-1] = 1;
    }
    printf("Start person number: ");
    scanf("%d", &start);
    if (start < 1 || start > n) return 1;
    printf("People reachable from person %d (DFS): ", start);
    DFS(start - 1);
    printf("\n");
    return 0;
}
