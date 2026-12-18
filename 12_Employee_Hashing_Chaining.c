#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

struct Employee {
    int id;
    struct Employee *next;
};
struct Employee *table[SIZE] = {NULL};

int hashFunction(int id) { return id % SIZE; }

void insert(int id) {
    int index = hashFunction(id);
    struct Employee *cur, *p;
    for (cur = table[index]; cur; cur = cur->next)
        if (cur->id == id) { printf("Employee ID already exists.\n"); return; }
    p = (struct Employee *)malloc(sizeof(struct Employee));
    if (!p) { printf("Memory allocation failed.\n"); return; }
    p->id = id;
    p->next = table[index];
    table[index] = p;
    printf("Employee added.\n");
}

void search(int id) {
    struct Employee *cur = table[hashFunction(id)];
    while (cur) {
        if (cur->id == id) { printf("Employee %d found.\n", id); return; }
        cur = cur->next;
    }
    printf("Employee not found.\n");
}

void display(void) {
    int i;
    struct Employee *cur;
    for (i = 0; i < SIZE; i++) {
        printf("Bucket %d: ", i);
        for (cur = table[i]; cur; cur = cur->next) printf("%d -> ", cur->id);
        printf("NULL\n");
    }
}

void cleanup(void) {
    int i;
    for (i = 0; i < SIZE; i++) {
        struct Employee *cur = table[i];
        while (cur) {
            struct Employee *next = cur->next;
            free(cur);
            cur = next;
        }
    }
}

int main(void) {
    int choice, id;
    do {
        printf("\n1.Add employee 2.Search employee 3.Display 4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Employee ID: "); scanf("%d", &id); insert(id); break;
            case 2: printf("Employee ID to search: "); scanf("%d", &id); search(id); break;
            case 3: display(); break;
            case 4: cleanup(); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
