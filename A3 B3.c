#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* modified_search(struct Node *root, int key) {
    struct Node *parent = NULL;
    struct Node *current = root;
    while (current != NULL && current->data != key) {
        parent = current;
        if (key < current->data)
            current = current->left;
        else
            current = current->right;
    }
    return parent;
}

struct Node* insert(struct Node *root, int key) {
    struct Node *parent, *newNode;
    if (root == NULL)
        return createNode(key);
    parent = modified_search(root, key);
    if (parent->data == key) {
        printf("Duplicate key rejected.\n");
        return root;
    }
    newNode = createNode(key);
    if (key < parent->data)
        parent->left = newNode;
    else
        parent->right = newNode;
    printf("Inserted successfully.\n");
    return root;
}

struct Node* recursiveSearch(struct Node *root, int key) {
    if (root == NULL || root->data == key)
        return root;
    if (key < root->data)
        return recursiveSearch(root->left, key);
    return recursiveSearch(root->right, key);
}

struct Node* iterativeSearch(struct Node *root, int key) {
    while (root != NULL) {
        if (root->data == key)
            return root;
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return NULL;
}

struct Node* deleteNode(struct Node *root, int key) {
    struct Node *temp, *parent;
    if (root == NULL) {
        printf("Key not found.\n");
        return root;
    }
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL && root->right == NULL) {
            printf("Deletion case: Leaf node.\n");
            free(root);
            return NULL;
        }
        else if (root->left == NULL || root->right == NULL) {
            printf("Deletion case: One child.\n");
            temp = (root->left != NULL) ? root->left : root->right;
            free(root);
            return temp;
        }
        else {
            printf("Deletion case: Two children (largest key of left subtree).\n");
            parent = root->left;
            while (parent->right != NULL)
                parent = parent->right;
            root->data = parent->data;
            root->left = deleteNode(root->left, parent->data);
        }
    }
    return root;
}

void inorder(struct Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void displayTree(struct Node *root, int space) {
    int i;
    if (root == NULL)
        return;
    space += 5;
    displayTree(root->right, space);
    printf("\n");
    for (i = 5; i < space; i++)
        printf(" ");
    printf("%d\n", root->data);
    displayTree(root->left, space);
}

struct Node* minimum(struct Node *root) {
    if (root == NULL)
        return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

struct Node* maximum(struct Node *root) {
    if (root == NULL)
        return NULL;
    while (root->right != NULL)
        root = root->right;
    return root;
}

int height(struct Node *root) {
    int lh, rh;
    if (root == NULL)
        return 0;
    lh = height(root->left);
    rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int countNodes(struct Node *root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    struct Node *root = NULL, *result;
    int choice, key;
    do {
        printf("\n\n--- BST DICTIONARY ---\n");
        printf("1. Insert\n");
        printf("2. Recursive Search\n");
        printf("3. Iterative Search\n");
        printf("4. Delete\n");
        printf("5. Inorder Display\n");
        printf("6. Minimum\n");
        printf("7. Maximum\n");
        printf("8. Height\n");
        printf("9. Node Count\n");
        printf("10. Display Tree Shape\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                root = insert(root, key);
                break;
            case 2:
                printf("Enter key: ");
                scanf("%d", &key);
                result = recursiveSearch(root, key);
                if (result != NULL)
                    printf("Key found.\n");
                else
                    printf("Key not found.\n");
                break;
            case 3:
                printf("Enter key: ");
                scanf("%d", &key);
                result = iterativeSearch(root, key);
                if (result != NULL)
                    printf("Key found.\n");
                else
                    printf("Key not found.\n");
                break;
            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                if (recursiveSearch(root, key) == NULL)
                    printf("Key not found.\n");
                else
                    root = deleteNode(root, key);
                break;
            case 5:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;
            case 6:
                result = minimum(root);
                if (result != NULL)
                    printf("Minimum: %d\n", result->data);
                else
                    printf("Tree is empty.\n");
                break;
            case 7:
                result = maximum(root);
                if (result != NULL)
                    printf("Maximum: %d\n", result->data);
                else
                    printf("Tree is empty.\n");
                break;
            case 8:
                printf("Height: %d\n", height(root));
                break;
            case 9:
                printf("Node count: %d\n", countNodes(root));
                break;
            case 10:
                printf("Tree shape:\n");
                displayTree(root, 0);
                break;
            case 0:    printf("Exiting program.\n");     break;
            default:   printf("Invalid choice.\n");
        }
    } while (choice != 0);
    freeTree(root);
    return 0;
}

