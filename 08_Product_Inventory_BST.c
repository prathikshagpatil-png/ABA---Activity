#include <stdio.h>
#include <stdlib.h>

struct Node {
    int id;
    struct Node *left, *right;
};

struct Node *newNode(int id) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (!p) exit(1);
    p->id = id; p->left = p->right = NULL;
    return p;
}

struct Node *insert(struct Node *root, int id) {
    if (!root) return newNode(id);
    if (id < root->id) root->left = insert(root->left, id);
    else if (id > root->id) root->right = insert(root->right, id);
    else printf("Product ID already exists.\n");
    return root;
}

struct Node *minimum(struct Node *root) {
    while (root && root->left) root = root->left;
    return root;
}

struct Node *deleteNode(struct Node *root, int id) {
    struct Node *temp;
    if (!root) return NULL;
    if (id < root->id) root->left = deleteNode(root->left, id);
    else if (id > root->id) root->right = deleteNode(root->right, id);
    else {
        if (!root->left) {
            temp = root->right; free(root); return temp;
        }
        if (!root->right) {
            temp = root->left; free(root); return temp;
        }
        temp = minimum(root->right);
        root->id = temp->id;
        root->right = deleteNode(root->right, temp->id);
    }
    return root;
}

void inorder(struct Node *root) {
    if (root) { inorder(root->left); printf("%d ", root->id); inorder(root->right); }
}
void freeTree(struct Node *root) {
    if (root) { freeTree(root->left); freeTree(root->right); free(root); }
}

int main(void) {
    struct Node *root = NULL;
    int choice, id;
    do {
        printf("\n1.Add product 2.Delete product 3.Display sorted IDs 4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Product ID: "); scanf("%d", &id); root = insert(root, id); break;
            case 2: printf("Product ID to delete: "); scanf("%d", &id); root = deleteNode(root, id); break;
            case 3: printf("Product IDs: "); inorder(root); printf("\n"); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    freeTree(root);
    return 0;
}
