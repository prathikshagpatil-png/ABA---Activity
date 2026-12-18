#include <stdio.h>
#define SIZE 5

int stack[SIZE], top = -1;

void push(void) {
    int id;
    if (top == SIZE - 1) {
        printf("Stack is full.\n");
        return;
    }
    printf("Enter book ID: ");
    scanf("%d", &id);
    stack[++top] = id;
    printf("Book added.\n");
}

void pop(void) {
    if (top == -1) printf("No books to remove.\n");
    else printf("Removed book ID: %d\n", stack[top--]);
}

void display(void) {
    int i;
    if (top == -1) printf("Stack is empty.\n");
    else {
        printf("Books (top to bottom): ");
        for (i = top; i >= 0; i--) printf("%d ", stack[i]);
        printf("\n");
    }
}

int main(void) {
    int choice;
    do {
        printf("\n1.Push 2.Pop 3.Display 4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: push(); break;
            case 2: pop(); break;
            case 3: display(); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
