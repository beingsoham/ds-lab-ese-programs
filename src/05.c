#include <stdio.h>

#define MAX 5

int cq[MAX];
int front = -1, rear = -1;

int isFull() { return (rear + 1) % MAX == front; }
int isEmpty() { return front == -1; }

void addq(int x) {
    if (isFull()) {
        printf("Circular Queue is FULL\n");
        return;
    }
    if (isEmpty())
        front = 0;
    rear = (rear + 1) % MAX;
    cq[rear] = x;
    printf("%d inserted\n", x);
}

void delq() {
    if (isEmpty()) {
        printf("Circular Queue is EMPTY\n");
        return;
    }
    printf("%d deleted\n", cq[front]);
    if (front == rear)
        front = rear = -1; /* only one element was present */
    else
        front = (front + 1) % MAX;
}

void display() {
    int i;
    if (isEmpty()) {
        printf("Circular Queue is EMPTY\n");
        return;
    }
    printf("Queue: ");
    i = front;
    while (1) {
        printf("%d ", cq[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n(front = %d, rear = %d)\n", front, rear);
}

int main() {
    int choice, x;

    while (1) {
        printf("\n--- CIRCULAR QUEUE ---\n");
        printf("1. Addq\n2. Delq\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &x);
            addq(x);
            break;
        case 2:
            delq();
            break;
        case 3:
            display();
            break;
        case 4:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
