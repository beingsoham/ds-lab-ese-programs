#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node *createNode(int x) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->next = NULL;
    return n;
}

void insertBeginning(int x) {
    struct node *n = createNode(x);
    n->next = head;
    head = n;
}

void insertEnd(int x) {
    struct node *n = createNode(x), *t;
    if (head == NULL) {
        head = n;
        return;
    }
    t = head;
    while (t->next != NULL)
        t = t->next;
    t->next = n;
}

void insertAtPosition(int x, int pos) {
    struct node *n, *t;
    int i;
    if (pos <= 1) {
        insertBeginning(x);
        return;
    }
    t = head;
    for (i = 1; i < pos - 1 && t != NULL; i++)
        t = t->next;
    if (t == NULL) {
        printf("Invalid position\n");
        return;
    }
    n = createNode(x);
    n->next = t->next;
    t->next = n;
}

void deleteNode(int key) {
    struct node *t = head, *prev = NULL;
    while (t != NULL && t->data != key) {
        prev = t;
        t = t->next;
    }
    if (t == NULL) {
        printf("%d not found\n", key);
        return;
    }
    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;
    free(t);
    printf("%d deleted\n", key);
}

void search(int key) {
    struct node *t = head;
    int pos = 1;
    while (t != NULL) {
        if (t->data == key) {
            printf("%d found at position %d\n", key, pos);
            return;
        }
        t = t->next;
        pos++;
    }
    printf("%d not found\n", key);
}

void reverse() {
    struct node *prev = NULL, *cur = head, *next;
    while (cur != NULL) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    head = prev;
    printf("List reversed\n");
}

void display() {
    struct node *t = head;
    int count = 0;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: ");
    while (t != NULL) {
        printf("%d -> ", t->data);
        t = t->next;
        count++;
    }
    printf("NULL\nNumber of nodes: %d\n", count);
}

int main() {
    int choice, x, pos;

    while (1) {
        printf("\n--- SINGLY LINKED LIST ---\n");
        printf("1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n");
        printf("4. Delete\n5. Search\n6. Reverse\n7. Display\n8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &x);
            insertBeginning(x);
            break;
        case 2:
            printf("Enter element: ");
            scanf("%d", &x);
            insertEnd(x);
            break;
        case 3:
            printf("Enter element and position: ");
            scanf("%d %d", &x, &pos);
            insertAtPosition(x, pos);
            break;
        case 4:
            printf("Enter element to delete: ");
            scanf("%d", &x);
            deleteNode(x);
            break;
        case 5:
            printf("Enter element to search: ");
            scanf("%d", &x);
            search(x);
            break;
        case 6:
            reverse();
            break;
        case 7:
            display();
            break;
        case 8:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
