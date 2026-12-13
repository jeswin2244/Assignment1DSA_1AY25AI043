#include <stdio.h>
#include <stdlib.h>

#define MAX_V 20

typedef struct EdgeNode *edge_ptr;
typedef struct EdgeNode {
    int vertex;
    edge_ptr link;
} EdgeNode;

typedef struct {
    int n;
    int e;
    int directed;
    int adjMatrix[MAX_V][MAX_V];
    edge_ptr adjList[MAX_V];
} Graph;

void initGraph(Graph *g, int n, int directed) {
    int i, j;
    g->n = n;
    g->e = 0;
    g->directed = directed;
    for (i = 0; i < n; i++) {
        g->adjList[i] = NULL;
        for (j = 0; j < n; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

void addListNode(Graph *g, int u, int v) {
    edge_ptr temp = (edge_ptr)malloc(sizeof(EdgeNode));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->vertex = v;
    temp->link = NULL;
    if (g->adjList[u] == NULL || g->adjList[u]->vertex > v) {
        temp->link = g->adjList[u];
        g->adjList[u] = temp;
    } else {
        edge_ptr curr = g->adjList[u];
        while (curr->link != NULL && curr->link->vertex < v) {
            curr = curr->link;
        }
        temp->link = curr->link;
        curr->link = temp;
    }
}

void removeListNode(Graph *g, int u, int v) {
    edge_ptr curr = g->adjList[u];
    edge_ptr prev = NULL;
    while (curr != NULL && curr->vertex != v) {
        prev = curr;
        curr = curr->link;
    }
    if (curr != NULL) {
        if (prev == NULL) {
            g->adjList[u] = curr->link;
        } else {
            prev->link = curr->link;
        }
        free(curr);
    }
}

int InsertEdge(Graph *g, int u, int v) {
    if (u < 0 || u >= g->n || v < 0 || v >= g->n) {
        printf("Rejected edge (%d, %d): vertex out of range.\n", u, v);
        return 0;
    }
    if (u == v) {
        printf("Rejected edge (%d, %d): self-loop not allowed.\n", u, v);
        return 0;
    }
    if (g->adjMatrix[u][v] == 1) {
        printf("Rejected edge (%d, %d): duplicate edge.\n", u, v);
        return 0;
    }
    g->adjMatrix[u][v] = 1;
    addListNode(g, u, v);
    if (!g->directed) {
        g->adjMatrix[v][u] = 1;
        addListNode(g, v, u);
    }
    g->e++;
    return 1;
}

int DeleteEdge(Graph *g, int u, int v) {
    if (u < 0 || u >= g->n || v < 0 || v >= g->n || g->adjMatrix[u][v] == 0) {
        printf("Edge (%d, %d) does not exist.\n", u, v);
        return 0;
    }
    g->adjMatrix[u][v] = 0;
    removeListNode(g, u, v);
    if (!g->directed) {
        g->adjMatrix[v][u] = 0;
        removeListNode(g, v, u);
    }
    g->e--;
    return 1;
}

void Adjacent(Graph *g, int v) {
    edge_ptr curr;
    printf("Adjacent(%d): ", v);
    if (v < 0 || v >= g->n || g->adjList[v] == NULL) {
        printf("(none)\n");
        return;
    }
    for (curr = g->adjList[v]; curr != NULL; curr = curr->link) {
        printf("%d ", curr->vertex);
    }
    printf("\n");
}

int IsEmpty(Graph *g) {
    return g->e == 0;
}

void printGraph(Graph *g) {
    int i, j;
    printf("\nAdjacency Matrix:\n   ");
    for (i = 0; i < g->n; i++) printf("%3d", i);
    printf("\n");
    for (i = 0; i < g->n; i++) {
        printf("%2d ", i);
        for (j = 0; j < g->n; j++) {
            printf("%3d", g->adjMatrix[i][j]);
        }
        printf("\n");
    }

    printf("\nAdjacency Lists:\n");
    for (i = 0; i < g->n; i++) {
        edge_ptr curr = g->adjList[i];
        printf("  %d -> ", i);
        while (curr != NULL) {
            printf("%d -> ", curr->vertex);
            curr = curr->link;
        }
        printf("NULL\n");
    }
}

void printDegreesAndMemory(Graph *g) {
    int i, j;
    int matCells = g->n * g->n;
    int listNodes = g->directed ? (g->n + g->e) : (g->n + 2 * g->e);

    if (!g->directed) {
        int sumDeg = 0;
        printf("\nVertex Degrees (Undirected):\n");
        for (i = 0; i < g->n; i++) {
            int deg = 0;
            for (j = 0; j < g->n; j++) {
                deg += g->adjMatrix[i][j];
            }
            sumDeg += deg;
            printf("  deg(%d) = %d\n", i, deg);
        }
        printf("Verify e = (sum degrees)/2: %d == %d/2 = %d (%s)\n",
               g->e, sumDeg, sumDeg / 2, (g->e == sumDeg / 2) ? "MATCH" : "MISMATCH");
    } else {
        int sumIn = 0, sumOut = 0;
        printf("\nVertex In/Out Degrees (Directed):\n");
        for (i = 0; i < g->n; i++) {
            int inD = 0, outD = 0;
            for (j = 0; j < g->n; j++) {
                outD += g->adjMatrix[i][j];
                inD += g->adjMatrix[j][i];
            }
            sumIn += inD;
            sumOut += outD;
            printf("  vertex %d: in-degree=%d, out-degree=%d\n", i, inD, outD);
        }
        printf("Verify e = sum(in) = sum(out): %d == %d == %d (%s)\n",
               g->e, sumIn, sumOut, (g->e == sumIn && g->e == sumOut) ? "MATCH" : "MISMATCH");
    }

    printf("\nMemory Units:\n");
    printf("  Adjacency Matrix: n^2 = %d cells\n", matCells);
    printf("  Adjacency Lists : %s = %d nodes (heads + edge nodes)\n",
           g->directed ? "n + e" : "n + 2e", listNodes);
    printf("  Suited for sparse graph: %s\n",
           (listNodes <= matCells) ? "Adjacency Lists" : "Adjacency Matrix");
}

void freeGraph(Graph *g) {
    int i;
    for (i = 0; i < g->n; i++) {
        edge_ptr curr = g->adjList[i];
        while (curr != NULL) {
            edge_ptr temp = curr;
            curr = curr->link;
            free(temp);
        }
        g->adjList[i] = NULL;
    }
}

int main(void) {
    int t, k;
    printf("Enter number of graphs to test: ");
    if (scanf("%d", &t) != 1) {
        return 1;
    }

    for (k = 1; k <= t; k++) {
        Graph g;
        int n, e, directed, i, u, v;

        printf("\n=== Graph Test %d ===\n", k);
        printf("Enter n, e, and directed flag (0=undirected, 1=directed): ");
        if (scanf("%d %d %d", &n, &e, &directed) != 3) {
            break;
        }
        initGraph(&g, n, directed);
        printf("IsEmpty initially: %s\n", IsEmpty(&g) ? "TRUE" : "FALSE");

        printf("Enter %d edges (u v):\n", e);
        for (i = 0; i < e; i++) {
            scanf("%d %d", &u, &v);
            InsertEdge(&g, u, v);
        }

        printGraph(&g);
        printDegreesAndMemory(&g);

        printf("\nADT checks on Graph %d:\n", k);
        printf("  IsEmpty now: %s\n", IsEmpty(&g) ? "TRUE" : "FALSE");
        Adjacent(&g, n > 3 ? 3 : 0);
        printf("  Testing self-loop (0, 0): ");
        InsertEdge(&g, 0, 0);
        printf("  Testing duplicate (0, 1): ");
        InsertEdge(&g, 0, 1);
        printf("  Testing DeleteEdge(0, 1) and re-inserting (0, 1):\n");
        DeleteEdge(&g, 0, 1);
        Adjacent(&g, 0);
        InsertEdge(&g, 0, 1);
        Adjacent(&g, 0);

        freeGraph(&g);
    }

    return 0;
}
