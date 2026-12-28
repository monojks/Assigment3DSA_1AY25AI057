#include <stdio.h>
#include <stdlib.h>
#define MAX 50

struct Node {
    int vertex;
    struct Node *next;
};

struct Node *adj[MAX];
int visited[MAX];
int dfn[MAX], low[MAX], parent[MAX];
int articulation[MAX];
int timer = 0;
int n, e;

void insertEdge(int u, int v) {
    struct Node *newNode, *temp;
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    if (adj[u] == NULL)
        adj[u] = newNode;
    else {
        temp = adj[u];
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = u;
    newNode->next = NULL;
    if (adj[v] == NULL)
        adj[v] = newNode;
    else {
        temp = adj[v];
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

void resetVisited() {
    int i;
    for (i = 0; i < n; i++)
        visited[i] = 0;
}

void dfs(int v) {
    struct Node *temp;
    visited[v] = 1;
    printf("%d ", v);
    temp = adj[v];
    while (temp != NULL) {
        if (!visited[temp->vertex])
            dfs(temp->vertex);
        temp = temp->next;
    }
}

void bfs(int start) {
    int queue[MAX], front, rear, v;
    struct Node *temp;
    resetVisited();
    front = 0;
    rear = -1;
    queue[++rear] = start;
    visited[start] = 1;
    while (front <= rear) {
        v = queue[front++];
        printf("%d ", v);
        temp = adj[v];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                queue[++rear] = temp->vertex;
            }
            temp = temp->next;
        }
    }
}

void connected() {
    int i, components;
    resetVisited();
    components = 0;
    printf("\nConnected Components:\n");
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            components++;
            printf("Component %d: ", components);
            dfs(i);
            printf("\n");
        }
    }
    printf("Total components: %d\n", components);
}

void dfsTree(int v, int *count) {
    struct Node *temp;
    visited[v] = 1;
    temp = adj[v];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            printf("%d - %d\n", v, temp->vertex);
            (*count)++;
            dfsTree(temp->vertex, count);
        }
        temp = temp->next;
    }
}

void bfsTree(int start, int *count) {
    int queue[MAX], front, rear, v;
    struct Node *temp;
    resetVisited();
    front = 0;
    rear = -1;
    *count = 0;
    queue[++rear] = start;
    visited[start] = 1;
    while (front <= rear) {
        v = queue[front++];
        temp = adj[v];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                queue[++rear] = temp->vertex;
                printf("%d - %d\n", v, temp->vertex);
                (*count)++;
            }
            temp = temp->next;
        }
    }
}

void articulationDFS(int u) {
    struct Node *temp;
    int children, v;
    visited[u] = 1;
    dfn[u] = low[u] = ++timer;
    children = 0;
    temp = adj[u];
    while (temp != NULL) {
        v = temp->vertex;
        if (!visited[v]) {
            children++;
            parent[v] = u;
            articulationDFS(v);
            if (low[v] < low[u])
                low[u] = low[v];
            if (parent[u] == -1 && children > 1)
                articulation[u] = 1;
            if (parent[u] != -1 && low[v] >= dfn[u])
                articulation[u] = 1;
        }
        else if (v != parent[u]) {
            if (dfn[v] < low[u])
                low[u] = dfn[v];
        }
        temp = temp->next;
    }
}

void findArticulation() {
    int i, found;
    timer = 0;
    resetVisited();
    for (i = 0; i < n; i++) {
        dfn[i] = 0;
        low[i] = 0;
        parent[i] = -1;
        articulation[i] = 0;
    }
    for (i = 0; i < n; i++) {
        if (!visited[i])
            articulationDFS(i);
    }
    printf("\nDFN and LOW Values:\n");
    for (i = 0; i < n; i++)
        printf("Vertex %d: DFN = %d, LOW = %d\n", i, dfn[i], low[i]);
    printf("\nArticulation Points: ");
    found = 0;
    for (i = 0; i < n; i++) {
        if (articulation[i]) {
            printf("%d ", i);
            found = 1;
        }
    }
    if (!found)
        printf("None");
    printf("\n");
}

void displayList() {
    int i;
    struct Node *temp;
    printf("\nAdjacency List:\n");
    for (i = 0; i < n; i++) {
        printf("%d -> ", i);
        temp = adj[i];
        while (temp != NULL) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void freeList() {
    int i;
    struct Node *temp;
    for (i = 0; i < n; i++) {
        while (adj[i] != NULL) {
            temp = adj[i];
            adj[i] = adj[i]->next;
            free(temp);
        }
    }
}

int main() {
    int i, u, v, choice, count;
    for (i = 0; i < MAX; i++)
        adj[i] = NULL;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 0;
    }
    printf("Enter number of edges: ");
    scanf("%d", &e);
    if (e < 0 || e > n * (n - 1) / 2) {
        printf("Invalid number of edges.\n");
        return 0;
    }
    printf("Enter edges (u v):\n");
    for (i = 0; i < e; i++) {
        scanf("%d %d", &u, &v);
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            printf("Invalid edge. Enter again.\n");
            i--;
        }
        else
            insertEdge(u, v);
    }
    do {
        printf("\n--- GRAPH SEARCHES ---\n");
        printf("1. Display Adjacency List\n");
        printf("2. DFS\n");
        printf("3. BFS\n");
        printf("4. Connected Components\n");
        printf("5. DFS Spanning Tree\n");
        printf("6. BFS Spanning Tree\n");
        printf("7. Articulation Points\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayList();
                break;
            case 2:
                printf("Enter starting vertex: ");
                scanf("%d", &u);
                if (u < 0 || u >= n)
                    printf("Invalid vertex.\n");
                else {
                    resetVisited();
                    printf("DFS: ");
                    dfs(u);
                    printf("\n");
                }
                break;
            case 3:
                printf("Enter starting vertex: ");
                scanf("%d", &u);
                if (u < 0 || u >= n)
                    printf("Invalid vertex.\n");
                else {
                    printf("BFS: ");
                    bfs(u);
                    printf("\n");
                }
                break;
            case 4:
                connected();
                break;
            case 5:
                printf("Enter starting vertex: ");
                scanf("%d", &u);
                if (u < 0 || u >= n)
                    printf("Invalid vertex.\n");
                else {
                    resetVisited();
                    count = 0;
                    printf("DFS Spanning Tree Edges:\n");
                    dfsTree(u, &count);
                    printf("Total edges: %d\n", count);
                    printf("Expected edges for connected graph: %d\n", n - 1);
                    if (count == n - 1)
                        printf("Verification: SUCCESS\n");
                    else
                        printf("Verification: Graph is disconnected or start reaches only part of graph.\n");
                }
                break;
            case 6:
                printf("Enter starting vertex: ");
                scanf("%d", &u);
                if (u < 0 || u >= n)
                    printf("Invalid vertex.\n");
                else {
                    printf("BFS Spanning Tree Edges:\n");
                    bfsTree(u, &count);
                    printf("Total edges: %d\n", count);
                    printf("Expected edges for connected graph: %d\n", n - 1);
                    if (count == n - 1)
                        printf("Verification: SUCCESS\n");
                    else
                        printf("Verification: Graph is disconnected or start reaches only part of graph.\n");
                }
                break;
            case 7:
                findArticulation();
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);
    freeList();
    return 0;
}

