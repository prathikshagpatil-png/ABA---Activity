#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int value) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (p == NULL) exit(1);
    p->data = value;
    p->left = p->right = NULL;
    return p;
}

void preorder(struct Node *r) {
    if (r) { printf("%d ", r->data); preorder(r->left); preorder(r->right); }
}
void inorder(struct Node *r) {
    if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); }
}
void postorder(struct Node *r) {
    if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); }
}
void freeTree(struct Node *r) {
    if (r) { freeTree(r->left); freeTree(r->right); free(r); }
}

int main(void) {
    /* Example tree:
             1
            / \
           2   3
          / \
         4   5
    */
    struct Node *root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);

    printf("Preorder : "); preorder(root);
    printf("\nInorder  : "); inorder(root);
    printf("\nPostorder: "); postorder(root);
    printf("\n");
    freeTree(root);
    return 0;
}
