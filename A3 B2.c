#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 4096
struct Node {
    char data;
    struct Node *left, *right;
};
struct Node *arr[MAX];
int preIndex = 0, error = 0, maxIndex = 0;
struct Node* createNode(char data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
int findIndex(char key, char in[], int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        if (in[i] == key)
            return i;
    }
    return -1;
}
struct Node* buildTree(char pre[], char in[], int start, int end) {
    int pos;
    char key;
    struct Node *root;
    if (start > end || error)
        return NULL;
    key = pre[preIndex++];
    pos = findIndex(key, in, start, end);
    if (pos == -1) {
        error = 1;
        return NULL;
    }
    root = createNode(key);
    root->left = buildTree(pre, in, start, pos - 1);
    root->right = buildTree(pre, in, pos + 1, end);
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
void generatePreorder(struct Node *root, char result[], int *k) {
    if (root == NULL)
        return;
    result[(*k)++] = root->data;
    generatePreorder(root->left, result, k);
    generatePreorder(root->right, result, k);
}
void generateInorder(struct Node *root, char result[], int *k) {
    if (root == NULL)
        return;
    generateInorder(root->left, result, k);
    result[(*k)++] = root->data;
    generateInorder(root->right, result, k);
}
int checkInput(char pre[], char in[]) {
    int n, i, j;
    n = strlen(pre);
    if (n != strlen(in) || n == 0 || n >= MAX)
        return 0;
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (pre[i] == pre[j] || in[i] == in[j])
                return 0;
        }
        if (findIndex(pre[i], in, 0, n - 1) == -1)
            return 0;
    }
    return 1;
}
void storeArray(struct Node *root, int index) {
    if (root == NULL)
        return;
    if (index >= MAX) {
        error = 1;
        return;
    }
    arr[index] = root;
    if (index > maxIndex)
        maxIndex = index;
    if (root->left != NULL)
        storeArray(root->left, 2 * index);
    if (root->right != NULL)
        storeArray(root->right, 2 * index + 1);
}
struct Node* getNode(int index) {
    if (index < 1 || index >= MAX)
        return NULL;
    return arr[index];
}
void printNode(struct Node *p) {
    if (p == NULL)
        printf("NULL");
    else
        printf("%c", p->data);
}
void checkIndex(int i) {
    struct Node *current, *parent, *left, *right;
    current = getNode(i);
    parent = getNode(i / 2);
    left = getNode(2 * i);
    right = getNode(2 * i + 1);
    printf("\nParent at index %d: ", i / 2);
    if (i == 1)
        printf("NULL");
    else
        printNode(parent);
    printf("\nLeft child at index %d: ", 2 * i);
    printNode(left);
    printf("\nRight child at index %d: ", 2 * i + 1);
    printNode(right);
    printf("\n\nPointer comparison:");
    printf("\nLeft pointer: ");
    printNode(current == NULL ? NULL : current->left);
    printf("\nRight pointer: ");
    printNode(current == NULL ? NULL : current->right);
    printf("\n");
}
void freeTree(struct Node *root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
int main() {
    char pre[MAX], in[MAX], generatedPre[MAX], generatedIn[MAX];
    int k1 = 0, k2 = 0, n, i, wasted;
    struct Node *root;
    printf("Enter preorder: ");
    scanf("%4095s", pre);
    printf("Enter inorder: ");
    scanf("%4095s", in);
    if (!checkInput(pre, in)) {
        printf("Error: Inconsistent input or duplicate characters.\n");
        return 0;
    }
    n = strlen(pre);
    root = buildTree(pre, in, 0, n - 1);
    if (error || preIndex != n) {
        printf("Error: Cannot construct the tree from given traversals.\n");
        freeTree(root);
        return 0;
    }
    printf("\nPostorder: ");
    postorder(root);
    generatePreorder(root, generatedPre, &k1);
    generatedPre[k1] = '\0';
    generateInorder(root, generatedIn, &k2);
    generatedIn[k2] = '\0';
    printf("\n\nGenerated Preorder: %s", generatedPre);
    printf("\nGenerated Inorder: %s", generatedIn);
    if (strcmp(pre, generatedPre) == 0 && strcmp(in, generatedIn) == 0)
        printf("\nVerification: SUCCESS");
    else
        printf("\nVerification: FAILED");
    for (i = 0; i < MAX; i++)
        arr[i] = NULL;
    error = 0;
    maxIndex = 0;
    storeArray(root, 1);
    if (error) {
        printf("\nArray representation exceeds maximum capacity.\n");
        freeTree(root);
        return 0;
    }
    printf("\n\nArray Representation:\n");
    for (i = 1; i <= maxIndex; i++) {
        printf("%d: ", i);
        printNode(arr[i]);
        printf("\n");
    }
    wasted = maxIndex - n;
    printf("\nTotal nodes: %d", n);
    printf("\nTotal array cells used: %d", maxIndex);
    printf("\nWasted cells: %d", wasted);
    printf("\n\nEnter index to check: ");
    scanf("%d", &i);
    if (i < 1 || i >= MAX)
        printf("Invalid index.\n");
    else
        checkIndex(i);
    freeTree(root);
    return 0;
}

