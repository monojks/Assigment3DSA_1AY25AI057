
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100

struct Node {
    char data;
    int left_thread;
    struct Node *left_child;
    struct Node *right_child;
    int right_thread;
};

struct Node *queue[MAX];
int front = 0, rear = -1;

struct Node* createNode(char data) {
    struct Node *newNode;
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left_thread = 0;
    newNode->right_thread = 0;
    newNode->left_child = NULL;
    newNode->right_child = NULL;
    return newNode;
}

void enqueue(struct Node *p) {
    if (rear < MAX - 1)
        queue[++rear] = p;
}

struct Node* dequeue() {
    if (front <= rear)
        return queue[front++];
    return NULL;
}

int isEmpty() {
    return front > rear;
}

struct Node* buildTree() {
    char value[20];
    struct Node *root, *current;

    printf("Enter root (# for empty): ");
    scanf("%19s", value);

    if (strcmp(value, "#") == 0)
        return NULL;

    root = createNode(value[0]);
    front = 0;
    rear = -1;
    enqueue(root);

    while (!isEmpty()) {
        current = dequeue();

        printf("Enter left and right child of %c: ", current->data);

        scanf("%19s", value);
        if (strcmp(value, "#") != 0) {
            current->left_child = createNode(value[0]);
            enqueue(current->left_child);
        }

        scanf("%19s", value);
        if (strcmp(value, "#") != 0) {
            current->right_child = createNode(value[0]);
            enqueue(current->right_child);
        }
    }
    return root;
}

int countNull(struct Node *root) {
    if (root == NULL)
        return 0;

    return (root->left_child == NULL) +
           (root->right_child == NULL) +
           countNull(root->left_child) +
           countNull(root->right_child);
}

void threadTree(struct Node *root, struct Node *head) {
    struct Node *previous, *current;
    struct Node *stack[MAX];
    int top = -1;

    previous = head;
    current = root;

    while (current != NULL || top != -1) {
        while (current != NULL) {
            stack[++top] = current;
            current = current->left_child;
        }

        current = stack[top--];

        if (current->left_child == NULL) {
            current->left_thread = 1;
            current->left_child = previous;
        }

        if (previous != head && previous->right_child == NULL) {
            previous->right_thread = 1;
            previous->right_child = current;
        }

        previous = current;
        current = current->right_child;

        if (current != NULL && current->right_thread == 1)
            current = NULL;
    }

    previous->right_thread = 1;
    previous->right_child = head;

    head->left_child = root;
    head->right_child = head;
    head->left_thread = 0;
    head->right_thread = 0;
}

struct Node* insucc(struct Node *ptr) {
    struct Node *temp;

    temp = ptr->right_child;

    if (ptr->right_thread == 0) {
        while (temp->left_thread == 0)
            temp = temp->left_child;
    }

    return temp;
}

void tinorder(struct Node *head) {
    struct Node *current;

    current = head->left_child;

    while (current->left_thread == 0)
        current = current->left_child;

    while (current != head) {
        printf("%c ", current->data);
        current = insucc(current);
    }
}

void insert_right(struct Node *parent, struct Node *child) {
    struct Node *temp;

    if (parent->right_thread == 1) {
        child->right_child = parent->right_child;
        child->right_thread = 1;

        child->left_child = parent;
        child->left_thread = 1;

        parent->right_child = child;
        parent->right_thread = 0;
    }
    else {
        temp = parent->right_child;

        while (temp->left_thread == 0)
            temp = temp->left_child;

        child->left_child = parent;
        child->left_thread = 1;

        child->right_child = parent->right_child;
        child->right_thread = 0;

        temp->left_child = child;
        temp->left_thread = 1;

        parent->right_child = child;
    }
}

void displayLinks(struct Node *head) {
    struct Node *current;

    current = head->left_child;

    while (current->left_thread == 0)
        current = current->left_child;

    while (current != head) {
        printf("\nNode %c:\n", current->data);

        printf("Left: %c (%s)\n",
               current->left_child->data,
               current->left_thread ? "Thread" : "Child");

        printf("Right: %c (%s)\n",
               current->right_child->data,
               current->right_thread ? "Thread" : "Child");

        current = insucc(current);
    }
}

int countThreads(struct Node *head) {
    struct Node *current;
    int count = 0;

    current = head->left_child;

    while (current->left_thread == 0)
        current = current->left_child;

    while (current != head) {
        if (current->left_thread == 1)
            count++;

        if (current->right_thread == 1)
            count++;

        current = insucc(current);
    }

    return count;
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;

    if (root->left_thread == 0)
        freeTree(root->left_child);

    if (root->right_thread == 0)
        freeTree(root->right_child);

    free(root);
}

int main() {
    struct Node *root, *head, *parent, *child;
    int nullCount, threadCount;
    char key;

    root = buildTree();

    if (root == NULL) {
        printf("Empty tree.\n");
        return 0;
    }

    nullCount = countNull(root);

    head = createNode('#');
    head->left_child = head;
    head->right_child = head;

    threadTree(root, head);

    printf("\nInorder threaded traversal: ");
    tinorder(head);

    printf("\n\nThreaded links:");
    displayLinks(head);

    threadCount = countThreads(head);

    printf("\nNULL links before threading: %d", nullCount);
    printf("\nThreads after threading: %d", threadCount);
    printf("\nExpected count (n + 1): %d", nullCount);

    printf("\nVerification: %s",
           nullCount == threadCount ? "SUCCESS" : "FAILED");

    printf("\n\nEnter parent node for right insertion: ");
    scanf(" %c", &key);

    parent = head->left_child;

    while (parent->left_thread == 0)
        parent = parent->left_child;

    while (parent != head && parent->data != key)
        parent = insucc(parent);

    if (parent == head) {
        printf("Parent not found.\n");
    }
    else {
        printf("Enter new child value: ");
        scanf(" %c", &key);

        child = createNode(key);

        insert_right(parent, child);

        printf("\nInorder after insertion: ");
        tinorder(head);

        printf("\n");
        displayLinks(head);
    }

    freeTree(root);
    free(head);

    return 0;
}

