#include <stdio.h>
#include <stdlib.h>

/* Inorder threaded BST: threads make traversal possible without recursion. */
struct Node {
    int key;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node *makeNode(int key) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (!p) exit(1);
    p->key = key;
    p->left = p->right = NULL;
    p->lthread = p->rthread = 1;
    return p;
}

struct Node *insert(struct Node *root, int key) {
    struct Node *cur = root, *parent = NULL, *p;
    while (cur) {
        if (cur->key == key) return root;
        parent = cur;
        if (key < cur->key) {
            if (!cur->lthread) cur = cur->left;
            else break;
        } else {
            if (!cur->rthread) cur = cur->right;
            else break;
        }
    }
    p = makeNode(key);
    if (!parent) return p;
    if (key < parent->key) {
        p->left = parent->left;
        p->right = parent;
        parent->lthread = 0;
        parent->left = p;
    } else {
        p->left = parent;
        p->right = parent->right;
        parent->rthread = 0;
        parent->right = p;
    }
    return root;
}

int search(struct Node *root, int key) {
    struct Node *cur = root;
    while (cur) {
        if (key == cur->key) return 1;
        if (key < cur->key) {
            if (cur->lthread) return 0;
            cur = cur->left;
        } else {
            if (cur->rthread) return 0;
            cur = cur->right;
        }
    }
    return 0;
}

struct Node *leftMost(struct Node *p) {
    if (p) while (!p->lthread) p = p->left;
    return p;
}

void inorder(struct Node *root) {
    struct Node *cur = leftMost(root);
    while (cur) {
        printf("%d ", cur->key);
        if (cur->rthread) cur = cur->right;
        else cur = leftMost(cur->right);
    }
}

void freeTree(struct Node *root) {
    if (!root) return;
    if (!root->lthread) freeTree(root->left);
    if (!root->rthread) freeTree(root->right);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int i, key;
    for (i = 0; i < 7; i++) root = insert(root, values[i]);

    printf("Stored keys (inorder): ");
    inorder(root);
    printf("\nEnter key to search: ");
    scanf("%d", &key);

    if (search(root, key)) printf("%d found.\n", key);
    else printf("%d not found.\n", key);

    freeTree(root);
    return 0;
}
