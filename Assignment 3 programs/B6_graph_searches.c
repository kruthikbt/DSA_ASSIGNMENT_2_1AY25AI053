#include <stdio.h>
#include <string.h>

#define MAX 100
int n, adj[MAX][MAX], visited[MAX], treeEdges;

void dfs(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++)
        if (adj[v][i] && !visited[i]) {
            printf("\nDFS tree edge: %d-%d\n", v, i);
            treeEdges++;
            dfs(i);
        }
}

void bfs(int start) {
    int q[MAX], f = 0, r = 0, i;
    memset(visited, 0, sizeof(visited));
    visited[start] = 1;
    q[r++] = start;
    printf("BFS order: ");
    while (f < r) {
        int v = q[f++];
        printf("%d ", v);
        for (i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) {
                visited[i] = 1;
                q[r++] = i;
                printf("\nBFS tree edge: %d-%d\n", v, i);
                treeEdges++;
            }
    }
    printf("\n");
}

void components(void) {
    int i, c = 0;
    memset(visited, 0, sizeof(visited));
    for (i = 0; i < n; i++)
        if (!visited[i]) {
            printf("Component %d: ", ++c);
            dfs(i);
            printf("\n");
        }
    printf("Total connected components=%d\n", c);
}

/* Tarjan articulation-point algorithm for an undirected graph. */
int timer, dfn[MAX], low[MAX], parent[MAX], ap[MAX];

void articulationDFS(int u) {
    int v, children = 0;
    dfn[u] = low[u] = ++timer;
    for (v = 0; v < n; v++)
        if (adj[u][v]) {
            if (!dfn[v]) {
                children++;
                parent[v] = u;
                articulationDFS(v);
                if (parent[u] == -1 && children > 1)
                    ap[u] = 1;
                if (parent[u] != -1 && low[v] >= dfn[u])
                    ap[u] = 1;
                if (low[v] < low[u])
                    low[u] = low[v];
            } else if (v != parent[u] && dfn[v] < low[u])
                low[u] = dfn[v];
        }
}

int main(void) {
    int e, i, u, v, start;
    printf("Enter number of vertices and edges: ");
    scanf("%d%d", &n, &e);
    if (n < 1 || n > MAX || e < 0)
        return 0;
    for (i = 0; i < e; i++) {
        printf("Edge %d (u v): ", i + 1);
        scanf("%d%d", &u, &v);
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            printf("Invalid edge ignored.\n");
            continue;
        }
        adj[u][v] = adj[v][u] = 1;
    }
    printf("Enter start vertex: ");
    scanf("%d", &start);
    if (start < 0 || start >= n) {
        printf("Invalid start vertex.\n");
        return 0;
    }
    memset(visited, 0, sizeof(visited));
    treeEdges = 0;
    printf("DFS order: ");
    dfs(start);
    printf("\nDFS spanning-tree edges=%d\n", treeEdges);
    treeEdges = 0;
    bfs(start);
    printf("BFS spanning-tree edges=%d\n", treeEdges);
    printf("\nConnected components:\n");
    components();
    memset(dfn, 0, sizeof(dfn));
    for (i = 0; i < n; i++)
        parent[i] = -1;
    timer = 0;
    for (i = 0; i < n; i++)
        if (!dfn[i])
            articulationDFS(i);
    printf("Articulation points: ");
    for (i = 0; i < n; i++)
        if (ap[i])
            printf("%d ", i);
    printf("\n");
    printf("dfn and low values:\n");
    for (i = 0; i < n; i++)
        printf("%d: dfn=%d low=%d\n", i, dfn[i], low[i]);
    return 0;
}
