#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 100

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node* queue[MAX];
int front = 0, rear = -1;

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

void resetQueue() {
    front = 0;
    rear = -1;
}

struct Node* createNode(char data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* buildTree() {
    char value[20];
    printf("Enter root value (# for empty tree): ");
    scanf("%19s", value);

    if (strcmp(value, "#") == 0)
        return NULL;

    struct Node *root = createNode(value[0]);
    resetQueue();
    enqueue(root);

    while (!isEmpty()) {
        struct Node *current = dequeue();
        printf("Enter left and right child of %c: ", current->data);

        scanf("%19s", value);
        if (strcmp(value, "#") != 0) {
            current->left = createNode(value[0]);
            enqueue(current->left);
        }

        scanf("%19s", value);
        if (strcmp(value, "#") != 0) {
            current->right = createNode(value[0]);
            enqueue(current->right);
        }
    }
    return root;
}

void preorder(struct Node *root) {
    if (root == NULL)
        return;
    printf("%c ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%c ", root->data);
}

void iterativeInorder(struct Node *root) {
    struct Node *stack[MAX];
    int top = -1;
    struct Node *current = root;

    while (current != NULL || top != -1) {
        while (current != NULL) {
            stack[++top] = current;
            current = current->left;
        }
        current = stack[top--];
        printf("%c ", current->data);
        current = current->right;
    }
}

void levelOrder(struct Node *root) {
    if (root == NULL)
        return;

    resetQueue();
    enqueue(root);

    while (!isEmpty()) {
        struct Node *current = dequeue();
        printf("%c ", current->data);

        if (current->left != NULL)
            enqueue(current->left);
        if (current->right != NULL)
            enqueue(current->right);
    }
}

int countNodes(struct Node *root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(struct Node *root) {
    if (root == NULL)
        return 0;
    if (root->left == NULL && root->right == NULL)
        return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int countDegree2(struct Node *root) {
    if (root == NULL)
        return 0;
    int count = (root->left != NULL && root->right != NULL);
    return count + countDegree2(root->left) + countDegree2(root->right);
}

int height(struct Node *root) {
    if (root == NULL)
        return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int isFull(struct Node *root) {
    if (root == NULL)
        return 1;
    if (root->left == NULL && root->right == NULL)
        return 1;
    if (root->left != NULL && root->right != NULL)
        return isFull(root->left) && isFull(root->right);
    return 0;
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    struct Node *root = buildTree();

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    levelOrder(root);

    int n = countNodes(root);
    int n0 = countLeaves(root);
    int n2 = countDegree2(root);
    int h = height(root);

    printf("\n\nTotal nodes: %d", n);
    printf("\nLeaf nodes (n0): %d", n0);
    printf("\nDegree 2 nodes (n2): %d", n2);
    printf("\nHeight: %d", h);

    printf("\nCheck n0 = n2 + 1: %s", n0 == n2 + 1 ? "TRUE" : "FALSE");

    int maximum = (int)pow(2, h) - 1;
    printf("\nMaximum possible nodes: %d", maximum);
    printf("\nIs Full Binary Tree: %s", isFull(root) ? "YES" : "NO");

    freeTree(root);
    return 0;
}

