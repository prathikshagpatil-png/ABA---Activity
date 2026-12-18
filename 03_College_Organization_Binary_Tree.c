#include <stdio.h>
#include <stdlib.h>

struct Node {
    char name[30];
    struct Node *left, *right;
};

struct Node *newNode(const char *name) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (p == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->left = p->right = NULL;
    return p;
}

void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%s ", root->name);
        preorder(root->left);
        preorder(root->right);
    }
}

void freeTree(struct Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main(void) {
    /* Example: Principal -> two HODs -> faculty members */
    struct Node *root = newNode("Principal");
    root->left = newNode("HOD_CSE");
    root->right = newNode("HOD_ISE");
    root->left->left = newNode("Faculty_1");
    root->left->right = newNode("Faculty_2");
    root->right->left = newNode("Faculty_3");
    root->right->right = newNode("Faculty_4");

    printf("Organization hierarchy (preorder):\n");
    preorder(root);
    printf("\n");
    freeTree(root);
    return 0;
}
