#include <stdio.h>
#include <stdlib.h>

struct Node {
    int usn;
    struct Node *left, *right;
};

struct Node *insert(struct Node *root, int usn) {
    if (root == NULL) {
        struct Node *p = (struct Node *)malloc(sizeof(struct Node));
        if (!p) exit(1);
        p->usn = usn;
        p->left = p->right = NULL;
        return p;
    }
    if (usn < root->usn) root->left = insert(root->left, usn);
    else if (usn > root->usn) root->right = insert(root->right, usn);
    else printf("USN already exists.\n");
    return root;
}

int search(struct Node *root, int usn) {
    if (!root) return 0;
    if (root->usn == usn) return 1;
    if (usn < root->usn) return search(root->left, usn);
    return search(root->right, usn);
}

void inorder(struct Node *root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->usn);
        inorder(root->right);
    }
}

void freeTree(struct Node *root) {
    if (root) { freeTree(root->left); freeTree(root->right); free(root); }
}

int main(void) {
    struct Node *root = NULL;
    int n, i, usn;
    printf("Number of student records: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter numeric USN/key: ");
        scanf("%d", &usn);
        root = insert(root, usn);
    }
    printf("Student keys in sorted order: ");
    inorder(root);
    printf("\nEnter key to search: ");
    scanf("%d", &usn);
    if (search(root, usn)) printf("Student record found.\n");
    else printf("Student record not found.\n");
    freeTree(root);
    return 0;
}
