#include <stdio.h>
#include <stdlib.h>

/* Min leftist heap: smaller priority number means more urgent task. */
struct Node {
    int priority;
    char task[50];
    int npl;
    struct Node *left, *right;
};

int npl(struct Node *p) { return p ? p->npl : -1; }

struct Node *merge(struct Node *a, struct Node *b) {
    struct Node *temp;
    if (!a) return b;
    if (!b) return a;
    if (a->priority > b->priority) { temp = a; a = b; b = temp; }
    a->right = merge(a->right, b);
    if (npl(a->left) < npl(a->right)) {
        temp = a->left; a->left = a->right; a->right = temp;
    }
    a->npl = npl(a->right) + 1;
    return a;
}

struct Node *insert(struct Node *root, int priority, const char *task) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (!p) { printf("Memory allocation failed.\n"); return root; }
    p->priority = priority;
    snprintf(p->task, sizeof(p->task), "%s", task);
    p->npl = 0; p->left = p->right = NULL;
    return merge(root, p);
}

struct Node *removeHighestPriority(struct Node *root) {
    struct Node *old;
    if (!root) { printf("No tasks available.\n"); return NULL; }
    printf("Next task: %s (priority %d)\n", root->task, root->priority);
    old = root;
    root = merge(root->left, root->right);
    free(old);
    return root;
}

void freeHeap(struct Node *root) {
    if (root) { freeHeap(root->left); freeHeap(root->right); free(root); }
}

int main(void) {
    struct Node *root = NULL;
    int choice, priority;
    char task[50];
    do {
        printf("\n1.Add task 2.Process most urgent task 3.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Task name (one word): "); scanf("%49s", task);
                printf("Priority (smaller number = higher priority): "); scanf("%d", &priority);
                root = insert(root, priority, task);
                break;
            case 2: root = removeHighestPriority(root); break;
            case 3: freeHeap(root); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
    return 0;
}
