#include <stdio.h>
#include <stdlib.h>
#define MAX 50

struct Node {
    int vertex;
    struct Node *next;
};

int matrix[MAX][MAX];
struct Node *list[MAX];
int n, e, directed;

int IsEmpty() {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (matrix[i][j] != 0)
                return 0;
        }
    }
    return 1;
}

int Adjacent(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n)
        return 0;
    return matrix[u][v];
}

void InsertEdge(int u, int v) {
    struct Node *temp;
    if (u < 0 || u >= n || v < 0 || v >= n) {
        printf("Invalid vertices.\n");
        return;
    }
    if (u == v) {
        printf("Self-loops are not allowed.\n");
        return;
    }
    if (matrix[u][v] == 1) {
        printf("Duplicate edge rejected.\n");
        return;
    }
    matrix[u][v] = 1;
    temp = (struct Node*)malloc(sizeof(struct Node));
    temp->vertex = v;
    temp->next = list[u];
    list[u] = temp;
    if (!directed) {
        matrix[v][u] = 1;
        temp = (struct Node*)malloc(sizeof(struct Node));
        temp->vertex = u;
        temp->next = list[v];
        list[v] = temp;
    }
    e++;
    printf("Edge inserted successfully.\n");
}

void DeleteEdge(int u, int v) {
    struct Node *temp, *prev;
    int found;
    if (u < 0 || u >= n || v < 0 || v >= n) {
        printf("Invalid vertices.\n");
        return;
    }
    if (matrix[u][v] == 0) {
        printf("Edge does not exist.\n");
        return;
    }
    matrix[u][v] = 0;
    if (!directed)
        matrix[v][u] = 0;
    prev = NULL;
    temp = list[u];
    found = 0;
    while (temp != NULL) {
        if (temp->vertex == v) {
            if (prev == NULL)
                list[u] = temp->next;
            else
                prev->next = temp->next;
            free(temp);
            found = 1;
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    if (!directed) {
        prev = NULL;
        temp = list[v];
        while (temp != NULL) {
            if (temp->vertex == u) {
                if (prev == NULL)
                    list[v] = temp->next;
                else
                    prev->next = temp->next;
                free(temp);
                break;
            }
            prev = temp;
            temp = temp->next;
        }
    }
    if (found) {
        e--;
        printf("Edge deleted successfully.\n");
    }
}

void displayMatrix() {
    int i, j;
    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", matrix[i][j]);
        printf("\n");
    }
}

void displayList() {
    int i;
    struct Node *temp;
    printf("\nAdjacency List:\n");
    for (i = 0; i < n; i++) {
        printf("%d -> ", i);
        temp = list[i];
        while (temp != NULL) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void displayDegrees() {
    int i, j, degree, indegree, outdegree;
    if (!directed) {
        printf("\nDegrees:\n");
        for (i = 0; i < n; i++) {
            degree = 0;
            for (j = 0; j < n; j++)
                degree += matrix[i][j];
            printf("Degree of %d = %d\n", i, degree);
        }
        degree = 0;
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++)
                degree += matrix[i][j];
        }
        printf("Sum of degrees = %d\n", degree);
        printf("2 * Edges = %d\n", 2 * e);
        printf("Verification: %s\n", degree == 2 * e ? "SUCCESS" : "FAILED");
    }
    else {
        printf("\nIn-degree and Out-degree:\n");
        for (i = 0; i < n; i++) {
            indegree = 0;
            outdegree = 0;
            for (j = 0; j < n; j++) {
                outdegree += matrix[i][j];
                indegree += matrix[j][i];
            }
            printf("Vertex %d: In-degree = %d, Out-degree = %d\n",
                   i, indegree, outdegree);
        }
        indegree = 0;
        outdegree = 0;
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                indegree += matrix[j][i];
                outdegree += matrix[i][j];
            }
        }
        printf("Sum of in-degrees = %d\n", indegree);
        printf("Sum of out-degrees = %d\n", outdegree);
        printf("Verification: %s\n",
               indegree == e && outdegree == e ? "SUCCESS" : "FAILED");
    }
}

void memoryUsed() {
    int matrixCells, listNodes;
    matrixCells = n * n;
    if (directed)
        listNodes = e;
    else
        listNodes = 2 * e;
    printf("\nMemory Comparison:\n");
    printf("Adjacency Matrix cells = %d\n", matrixCells);
    printf("Adjacency List nodes = %d\n", listNodes);
    printf("Adjacency List total cells = %d\n", n + listNodes);
    printf("Sparse graphs are better represented using adjacency lists.\n");
}

void freeList() {
    int i;
    struct Node *temp;
    for (i = 0; i < n; i++) {
        while (list[i] != NULL) {
            temp = list[i];
            list[i] = list[i]->next;
            free(temp);
        }
    }
}

int main() {
    int i, u, v, choice;
    for (i = 0; i < MAX; i++)
        list[i] = NULL;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 0;
    }
    printf("Enter number of edges: ");
    scanf("%d", &e);
    if (e < 0 || e > n * (n - 1)) {
        printf("Invalid number of edges.\n");
        return 0;
    }
    printf("Enter 1 for directed, 0 for undirected: ");
    scanf("%d", &directed);
    if (directed != 0 && directed != 1) {
        printf("Invalid graph type.\n");
        return 0;
    }
    {
        int edges, a, b;
        edges = e;
        e = 0;
        printf("Enter edges (u v):\n");
        for (i = 0; i < edges; i++) {
            scanf("%d %d", &a, &b);
            InsertEdge(a, b);
        }
    }
    do {
        printf("\n--- GRAPH ADT ---\n");
        printf("1. Insert Edge\n");
        printf("2. Delete Edge\n");
        printf("3. Check Adjacent\n");
        printf("4. Check IsEmpty\n");
        printf("5. Display Matrix\n");
        printf("6. Display List\n");
        printf("7. Display Degrees\n");
        printf("8. Memory Comparison\n");
        printf("9. Display All\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter vertices: ");
                scanf("%d %d", &u, &v);
                InsertEdge(u, v);
                break;
            case 2:
                printf("Enter vertices: ");
                scanf("%d %d", &u, &v);
                DeleteEdge(u, v);
                break;
            case 3:
                printf("Enter vertices: ");
                scanf("%d %d", &u, &v);
                if (Adjacent(u, v))
                    printf("Vertices are adjacent.\n");
                else
                    printf("Vertices are not adjacent.\n");
                break;
            case 4:
                printf(IsEmpty() ? "Graph is empty.\n" : "Graph is not empty.\n");
                break;
            case 5:
                displayMatrix();
                break;
            case 6:
                displayList();
                break;
            case 7:
                displayDegrees();
                break;
            case 8:
                memoryUsed();
                break;
            case 9:
                displayMatrix();
                displayList();
                displayDegrees();
                memoryUsed();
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

