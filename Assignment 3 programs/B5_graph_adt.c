#include <stdio.h>
#include <stdlib.h>

#define MAX 100
int matrix[MAX][MAX], adj[MAX][MAX], degree[MAX], n, e, directed;

int isEmpty(void) {
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (matrix[i][j])
                return 0;
    return 1;
}

int Adjacent(int u, int v) {
    return u >= 0 && u < n && v >= 0 && v < n ? matrix[u][v] : 0;
}

void InsertEdge(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n || u == v || matrix[u][v]) {
        printf("Invalid/duplicate edge ignored.\n");
        return;
    }
    matrix[u][v] = 1;
    adj[u][v] = 1;
    if (!directed) {
        matrix[v][u] = 1;
        adj[v][u] = 1;
    }
}

void DeleteEdge(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n || !matrix[u][v]) {
        printf("Edge not found.\n");
        return;
    }
    matrix[u][v] = 0;
    adj[u][v] = 0;
    if (!directed) {
        matrix[v][u] = 0;
        adj[v][u] = 0;
    }
}

void printGraph(void) {
    int i, j;
    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", matrix[i][j]);
        printf("\n");
    }
    printf("Adjacency Lists:\n");
    for (i = 0; i < n; i++) {
        printf("%d:", i);
        for (j = 0; j < n; j++)
            if (adj[i][j])
                printf(" %d", j);
        printf("\n");
    }
}

int main(void) {
    int i, j, u, v, choice, indeg[MAX] = {0}, outdeg[MAX] = {0}, edges = 0;
    printf("Enter number of vertices and edges: ");
    scanf("%d%d", &n, &e);
    if (n < 1 || n > MAX || e < 0) {
        printf("Invalid size.\n");
        return 0;
    }
    printf("Enter 0 for undirected, 1 for directed: ");
    scanf("%d", &directed);
    for (i = 0; i < e; i++) {
        printf("Edge %d (u v): ", i + 1);
        scanf("%d%d", &u, &v);
        InsertEdge(u, v);
    }
    printGraph();
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (matrix[i][j]) {
                outdeg[i]++;
                indeg[j]++;
                if (!directed && i < j)
                    edges++;
            }
    if (directed) {
        for (i = 0; i < n; i++)
            printf("Vertex %d: indegree=%d outdegree=%d\n", i, indeg[i],
                   outdeg[i]);
    } else {
        int sum = 0;
        for (i = 0; i < n; i++) {
            degree[i] = outdeg[i];
            sum += degree[i];
            printf("Degree(%d)=%d\n", i, degree[i]);
        }
        printf("Edges=%d, sum(degrees)/2=%d\n", edges, sum / 2);
    }
    printf("Matrix cells=%d; adjacency-list nodes=%d\n", n * n,
           directed ? e : 2 * e);
    printf("Sparse graphs generally suit adjacency lists.\n");
    printf("Graph empty: %s\n", isEmpty() ? "YES" : "NO");
    do {
        printf(
            "\n1.InsertEdge 2.DeleteEdge 3.Adjacent 4.Print 0.Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1 || choice == 2) {
            printf("Enter u v: ");
            scanf("%d%d", &u, &v);
            if (choice == 1)
                InsertEdge(u, v);
            else
                DeleteEdge(u, v);
        } else if (choice == 3) {
            printf("Enter u v: ");
            scanf("%d%d", &u, &v);
            printf("%s\n", Adjacent(u, v) ? "Adjacent" : "Not adjacent");
        } else if (choice == 4)
            printGraph();
    } while (choice != 0);
    return 0;
}
