#include <stdio.h>
#include <stdlib.h>

/* lthread=1 means left points to inorder predecessor.
   rthread=1 means right points to inorder successor. */
struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node *newNode(int value) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (!p) exit(1);
    p->data = value;
    p->left = p->right = NULL;
    p->lthread = p->rthread = 1;
    return p;
}

/* Insert into an inorder threaded binary search tree. */
struct Node *insert(struct Node *root, int key) {
    struct Node *parent = NULL, *cur = root, *p;
    while (cur != NULL) {
        if (key == cur->data) {
            printf("Duplicate key ignored: %d\n", key);
            return root;
        }
        parent = cur;
        if (key < cur->data) {
            if (cur->lthread == 0) cur = cur->left;
            else break;
        } else {
            if (cur->rthread == 0) cur = cur->right;
            else break;
        }
    }

    p = newNode(key);
    if (parent == NULL) return p;

    if (key < parent->data) {
        p->left = parent->left;       /* predecessor thread */
        p->right = parent;            /* successor thread */
        parent->lthread = 0;
        parent->left = p;
    } else {
        p->left = parent;             /* predecessor thread */
        p->right = parent->right;     /* successor thread */
        parent->rthread = 0;
        parent->right = p;
    }
    return root;
}

struct Node *leftMost(struct Node *p) {
    if (p == NULL) return NULL;
    while (p->lthread == 0) p = p->left;
    return p;
}

void inorder(struct Node *root) {
    struct Node *cur = leftMost(root);
    while (cur != NULL) {
        printf("%d ", cur->data);
        if (cur->rthread == 1) cur = cur->right;
        else cur = leftMost(cur->right);
    }
}

void freeTree(struct Node *root) {
    /* Free only child links, never follow threads. */
    if (root == NULL) return;
    if (root->lthread == 0) freeTree(root->left);
    if (root->rthread == 0) freeTree(root->right);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int values[] = {40, 20, 60, 10, 30, 50, 70};
    int i;
    for (i = 0; i < 7; i++) root = insert(root, values[i]);

    printf("Inorder traversal using threads: ");
    inorder(root);
    printf("\n");
    freeTree(root);
    return 0;
}
