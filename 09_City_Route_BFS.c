#include <stdio.h>
#define MAX 20

int main(void) {
    int graph[MAX][MAX] = {0}, visited[MAX] = {0};
    int queue[MAX], distance[MAX], parent[MAX];
    int n, m, i, u, v, start, target, front = 0, rear = 0;

    printf("Number of locations (max %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) return 1;

    printf("Number of roads: ");
    scanf("%d", &m);
    printf("Enter each road as two location numbers (1 to %d):\n", n);
    for (i = 0; i < m; i++) {
        scanf("%d%d", &u, &v);
        if (u >= 1 && u <= n && v >= 1 && v <= n) {
            graph[u-1][v-1] = graph[v-1][u-1] = 1;
        }
    }

    printf("Start and destination: ");
    scanf("%d%d", &start, &target);
    if (start < 1 || start > n || target < 1 || target > n) return 1;

    for (i = 0; i < n; i++) { distance[i] = -1; parent[i] = -1; }
    start--; target--;
    visited[start] = 1; distance[start] = 0; queue[rear++] = start;

    while (front < rear) {
        u = queue[front++];
        for (v = 0; v < n; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                distance[v] = distance[u] + 1;
                parent[v] = u;
                queue[rear++] = v;
            }
        }
    }

    if (distance[target] == -1) printf("No route exists.\n");
    else {
        int path[MAX], count = 0, x = target;
        while (x != -1) { path[count++] = x; x = parent[x]; }
        printf("Minimum number of roads: %d\nRoute: ", distance[target]);
        for (i = count - 1; i >= 0; i--) printf("%d ", path[i] + 1);
        printf("\n");
    }
    return 0;
}
