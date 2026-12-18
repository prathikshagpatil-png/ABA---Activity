#include <stdio.h>
#define SIZE 5

int queue[SIZE], front = -1, rear = -1;

void enqueue(void) {
    int id;
    if (rear == SIZE - 1) {
        printf("Queue is full. (Linear queue)\n");
        return;
    }
    printf("Enter customer ID: ");
    scanf("%d", &id);
    if (front == -1) front = 0;
    queue[++rear] = id;
    printf("Customer added to queue.\n");
}

void dequeue(void) {
    if (front == -1) printf("No customers waiting.\n");
    else {
        printf("Customer served: %d\n", queue[front]);
        if (front == rear) front = rear = -1;
        else front++;
    }
}

void display(void) {
    int i;
    if (front == -1) printf("Queue is empty.\n");
    else {
        printf("Waiting customer IDs: ");
        for (i = front; i <= rear; i++) printf("%d ", queue[i]);
        printf("\n");
    }
}

int main(void) {
    int choice;
    do {
        printf("\n1.Enqueue 2.Dequeue 3.Display 4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: enqueue(); break;
            case 2: dequeue(); break;
            case 3: display(); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
