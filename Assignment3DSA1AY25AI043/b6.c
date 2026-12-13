#include <stdio.h>
#include <stdlib.h>

#define MAX_V 20

typedef struct Node *node_ptr;
typedef struct Node {
    int vertex;
    node_ptr link;
} Node;

typedef struct {
    int u;
    int v;
} Edge;

typedef struct {
    int n;
    node_ptr adj[MAX_V];
} Graph;

void initGraph(Graph *g, int n) {
    int i;
    g->n = n;
    for (i = 0; i < n; i++) {
        g->adj[i] = NULL;
    }
}

void insertSorted(Graph *g, int u, int v) {
    node_ptr temp = (node_ptr)malloc(sizeof(Node));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->vertex = v;
    if (g->adj[u] == NULL || g->adj[u]->vertex > v) {
        temp->link = g->adj[u];
        g->adj[u] = temp;
    } else {
        node_ptr curr = g->adj[u];
        while (curr->link != NULL && curr->link->vertex < v) {
            curr = curr->link;
        }
        temp->link = curr->link;
        curr->link = temp;
    }
}

void addUndirectedEdge(Graph *g, int u, int v) {
    insertSorted(g, u, v);
    insertSorted(g, v, u);
}

void dfsRec(Graph *g, int v, int visited[], Edge treeEdges[], int *edgeCount, int printFlag) {
    node_ptr w;
    visited[v] = 1;
    if (printFlag) {
        printf("%d ", v);
    }
    for (w = g->adj[v]; w != NULL; w = w->link) {
        if (!visited[w->vertex]) {
            if (treeEdges != NULL) {
                treeEdges[*edgeCount].u = v;
                treeEdges[*edgeCount].v = w->vertex;
                (*edgeCount)++;
            }
            dfsRec(g, w->vertex, visited, treeEdges, edgeCount, printFlag);
        }
    }
}

void dfs(Graph *g, int start) {
    int visited[MAX_V] = {0};
    int cnt = 0;
    printf("DFS from %d: ", start);
    dfsRec(g, start, visited, NULL, &cnt, 1);
    printf("\n");
}

void bfs(Graph *g, int start, Edge treeEdges[], int *edgeCount, int printFlag) {
    int visited[MAX_V] = {0};
    int queue[MAX_V];
    int front = 0, rear = 0;
    node_ptr w;

    visited[start] = 1;
    queue[rear++] = start;
    if (printFlag) {
        printf("BFS from %d: ", start);
    }

    while (front < rear) {
        int v = queue[front++];
        if (printFlag) {
            printf("%d ", v);
        }
        for (w = g->adj[v]; w != NULL; w = w->link) {
            if (!visited[w->vertex]) {
                visited[w->vertex] = 1;
                if (treeEdges != NULL) {
                    treeEdges[*edgeCount].u = v;
                    treeEdges[*edgeCount].v = w->vertex;
                    (*edgeCount)++;
                }
                queue[rear++] = w->vertex;
            }
        }
    }
    if (printFlag) {
        printf("\n");
    }
}

void connected(Graph *g) {
    int visited[MAX_V] = {0};
    int i, comp = 0;
    printf("Connected Components:\n");
    for (i = 0; i < g->n; i++) {
        if (!visited[i]) {
            int dummy = 0;
            comp++;
            printf("  Component %d: { ", comp);
            dfsRec(g, i, visited, NULL, &dummy, 1);
            printf("}\n");
        }
    }
    printf("Total components: %d\n", comp);
}

void printSpanningTrees(Graph *g, int start) {
    int visited[MAX_V] = {0};
    int bfsVisited[MAX_V] = {0};
    Edge dfsEdges[MAX_V], bfsEdges[MAX_V];
    int dfsCnt = 0, bfsCnt = 0, i, comps = 0;

    dfsRec(g, start, visited, dfsEdges, &dfsCnt, 0);
    comps++;
    for (i = 0; i < g->n; i++) {
        if (!visited[i]) {
            comps++;
            dfsRec(g, i, visited, dfsEdges, &dfsCnt, 0);
        }
    }

    {
        int queue[MAX_V];
        int front = 0, rear = 0;
        bfsVisited[start] = 1;
        queue[rear++] = start;
        while (front < rear) {
            int v = queue[front++];
            node_ptr w;
            for (w = g->adj[v]; w != NULL; w = w->link) {
                if (!bfsVisited[w->vertex]) {
                    bfsVisited[w->vertex] = 1;
                    bfsEdges[bfsCnt].u = v;
                    bfsEdges[bfsCnt].v = w->vertex;
                    bfsCnt++;
                    queue[rear++] = w->vertex;
                }
            }
        }
        for (i = 0; i < g->n; i++) {
            if (!bfsVisited[i]) {
                front = 0;
                rear = 0;
                bfsVisited[i] = 1;
                queue[rear++] = i;
                while (front < rear) {
                    int v = queue[front++];
                    node_ptr w;
                    for (w = g->adj[v]; w != NULL; w = w->link) {
                        if (!bfsVisited[w->vertex]) {
                            bfsVisited[w->vertex] = 1;
                            bfsEdges[bfsCnt].u = v;
                            bfsEdges[bfsCnt].v = w->vertex;
                            bfsCnt++;
                            queue[rear++] = w->vertex;
                        }
                    }
                }
            }
        }
    }

    if (comps == 1) {
        printf("DFS Spanning Tree Edges (%d edges, n-1 = %d): ", dfsCnt, g->n - 1);
    } else {
        printf("DFS Spanning Forest Edges (%d edges, n-c = %d): ", dfsCnt, g->n - comps);
    }
    for (i = 0; i < dfsCnt; i++) {
        printf("(%d,%d)%s", dfsEdges[i].u, dfsEdges[i].v, (i < dfsCnt - 1) ? " " : "");
    }
    printf("\n");

    if (comps == 1) {
        printf("BFS Spanning Tree Edges (%d edges, n-1 = %d): ", bfsCnt, g->n - 1);
    } else {
        printf("BFS Spanning Forest Edges (%d edges, n-c = %d): ", bfsCnt, g->n - comps);
    }
    for (i = 0; i < bfsCnt; i++) {
        printf("(%d,%d)%s", bfsEdges[i].u, bfsEdges[i].v, (i < bfsCnt - 1) ? " " : "");
    }
    printf("\n");
}

void dfnlowRec(Graph *g, int u, int v, int dfn[], int low[], int *num, int ap[]) {
    node_ptr ptr;
    int childCount = 0;
    dfn[u] = low[u] = (*num)++;

    for (ptr = g->adj[u]; ptr != NULL; ptr = ptr->link) {
        int w = ptr->vertex;
        if (dfn[w] < 0) {
            childCount++;
            dfnlowRec(g, w, u, dfn, low, num, ap);
            if (low[w] < low[u]) {
                low[u] = low[w];
            }
            if (v >= 0 && low[w] >= dfn[u]) {
                ap[u] = 1;
            }
        } else if (w != v) {
            if (dfn[w] < low[u]) {
                low[u] = dfn[w];
            }
        }
    }
    if (v < 0 && childCount > 1) {
        ap[u] = 1;
    }
}

void findArticulationPoints(Graph *g, int start) {
    int dfn[MAX_V], low[MAX_V], ap[MAX_V];
    int i, num = 0, any = 0;

    for (i = 0; i < g->n; i++) {
        dfn[i] = -1;
        low[i] = -1;
        ap[i] = 0;
    }

    dfnlowRec(g, start, -1, dfn, low, &num, ap);
    for (i = 0; i < g->n; i++) {
        if (dfn[i] < 0) {
            dfnlowRec(g, i, -1, dfn, low, &num, ap);
        }
    }

    printf("dfn/low table:\n  Vertex: ");
    for (i = 0; i < g->n; i++) printf("%-4d", i);
    printf("\n  dfn   : ");
    for (i = 0; i < g->n; i++) printf("%-4d", dfn[i]);
    printf("\n  low   : ");
    for (i = 0; i < g->n; i++) printf("%-4d", low[i]);
    printf("\nArticulation points: ");
    for (i = 0; i < g->n; i++) {
        if (ap[i]) {
            printf("%d ", i);
            any = 1;
        }
    }
    if (!any) {
        printf("None");
    }
    printf("\n");
}

void freeGraph(Graph *g) {
    int i;
    for (i = 0; i < g->n; i++) {
        node_ptr curr = g->adj[i];
        while (curr != NULL) {
            node_ptr temp = curr;
            curr = curr->link;
            free(temp);
        }
        g->adj[i] = NULL;
    }
}

int main(void) {
    int t, k;
    printf("Enter number of test graphs: ");
    if (scanf("%d", &t) != 1) {
        return 1;
    }

    for (k = 1; k <= t; k++) {
        Graph g;
        int n, e, i, u, v, start;

        printf("\n=== Graph Search Test %d ===\n", k);
        printf("Enter n, e, and start vertex: ");
        if (scanf("%d %d %d", &n, &e, &start) != 3) {
            break;
        }
        initGraph(&g, n);
        printf("Enter %d edges (u v):\n", e);
        for (i = 0; i < e; i++) {
            scanf("%d %d", &u, &v);
            addUndirectedEdge(&g, u, v);
        }

        dfs(&g, start);
        bfs(&g, start, NULL, NULL, 1);
        connected(&g);
        printSpanningTrees(&g, start);
        findArticulationPoints(&g, start);

        freeGraph(&g);
    }

    return 0;
}
