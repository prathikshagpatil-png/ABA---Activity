#include <stdio.h>
#include <stdlib.h>

/* Merge two min leftist heaps representing two emergency departments.
   Smaller priority value indicates a more urgent patient. */
struct Node {
    int priority, patientId, npl;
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

struct Node *addPatient(struct Node *root, int id, int priority) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (!p) { printf("Memory allocation failed.\n"); return root; }
    p->patientId = id; p->priority = priority; p->npl = 0;
    p->left = p->right = NULL;
    return merge(root, p);
}

struct Node *servePatient(struct Node *root) {
    struct Node *old;
    if (!root) { printf("No patients waiting.\n"); return NULL; }
    printf("Serve patient %d (priority %d)\n", root->patientId, root->priority);
    old = root;
    root = merge(root->left, root->right);
    free(old);
    return root;
}

void freeHeap(struct Node *root) {
    if (root) { freeHeap(root->left); freeHeap(root->right); free(root); }
}

int main(void) {
    struct Node *emergencyA = NULL, *emergencyB = NULL, *allPatients = NULL;
    int choice, id, priority;

    do {
        printf("\n1.Add patient to A 2.Add patient to B 3.Merge departments");
        printf("\n4.Serve most urgent patient 5.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
            case 2:
                printf("Patient ID: "); scanf("%d", &id);
                printf("Priority (1 = most urgent): "); scanf("%d", &priority);
                if (choice == 1) emergencyA = addPatient(emergencyA, id, priority);
                else emergencyB = addPatient(emergencyB, id, priority);
                break;
            case 3:
                allPatients = merge(allPatients, emergencyA);
                allPatients = merge(allPatients, emergencyB);
                emergencyA = emergencyB = NULL;
                printf("Emergency queues merged.\n");
                break;
            case 4:
                allPatients = servePatient(allPatients);
                break;
            case 5:
                freeHeap(emergencyA);
                freeHeap(emergencyB);
                freeHeap(allPatients);
                break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
    return 0;
}
