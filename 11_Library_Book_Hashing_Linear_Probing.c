#include <stdio.h>
#define SIZE 10
#define EMPTY -1

int table[SIZE];

int hashFunction(int key) { return key % SIZE; }

void insert(int key) {
    int index = hashFunction(key), i;
    for (i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (table[pos] == key) { printf("Book ID already stored.\n"); return; }
        if (table[pos] == EMPTY) { table[pos] = key; printf("Book stored at index %d.\n", pos); return; }
    }
    printf("Hash table is full.\n");
}

void search(int key) {
    int index = hashFunction(key), i;
    for (i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (table[pos] == EMPTY) break;
        if (table[pos] == key) { printf("Book found at index %d.\n", pos); return; }
    }
    printf("Book not found.\n");
}

void display(void) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (table[i] == EMPTY) printf("[%d] : Empty\n", i);
        else printf("[%d] : %d\n", i, table[i]);
    }
}

int main(void) {
    int choice, id, i;
    for (i = 0; i < SIZE; i++) table[i] = EMPTY;
    do {
        printf("\n1.Insert book 2.Search book 3.Display table 4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Book ID: "); scanf("%d", &id); insert(id); break;
            case 2: printf("Book ID to search: "); scanf("%d", &id); search(id); break;
            case 3: display(); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
