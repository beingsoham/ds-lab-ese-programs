/* Output Restricted Deque:
   Deletion only from FRONT, insertion at both FRONT and REAR */
#include <stdio.h>

#define MAX 5

int dq[MAX];
int front = -1, rear = -1;

int isFull() { return (front == 0 && rear == MAX - 1) || front == rear + 1; }
int isEmpty() { return front == -1; }

void insertRear(int x) {
    if (isFull()) {
        printf("Deque is FULL\n");
        return;
    }
    if (isEmpty())
        front = rear = 0;
    else if (rear == MAX - 1)
        rear = 0;
    else
        rear++;
    dq[rear] = x;
    printf("%d inserted at rear\n", x);
}

void insertFront(int x) {
    if (isFull()) {
        printf("Deque is FULL\n");
        return;
    }
    if (isEmpty())
        front = rear = 0;
    else if (front == 0)
        front = MAX - 1;
    else
        front--;
    dq[front] = x;
    printf("%d inserted at front\n", x);
}

void deleteFront() {
    if (isEmpty()) {
        printf("Deque is EMPTY\n");
        return;
    }
    printf("%d deleted from front\n", dq[front]);
    if (front == rear)
        front = rear = -1;
    else if (front == MAX - 1)
        front = 0;
    else
        front++;
}

void display() {
    int i;
    if (isEmpty()) {
        printf("Deque is EMPTY\n");
        return;
    }
    printf("Deque: ");
    i = front;
    while (1) {
        printf("%d ", dq[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    int choice, x;

    while (1) {
        printf("\n--- OUTPUT RESTRICTED DEQUE ---\n");
        printf("1. Insert at Front\n2. Insert at Rear\n3. Delete from Front\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &x);
            insertFront(x);
            break;
        case 2:
            printf("Enter element: ");
            scanf("%d", &x);
            insertRear(x);
            break;
        case 3:
            deleteFront();
            break;
        case 4:
            display();
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
