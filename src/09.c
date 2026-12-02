#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *last = NULL; /* last->next is the first node */

struct node *createNode(int x) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->next = NULL;
    return n;
}

void insertBeginning(int x) {
    struct node *n = createNode(x);
    if (last == NULL) {
        last = n;
        last->next = last;
    } else {
        n->next = last->next;
        last->next = n;
    }
}

void insertEnd(int x) {
    insertBeginning(x);
    last = last->next; /* new node becomes last */
}

void deleteBeginning() {
    struct node *first;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    first = last->next;
    printf("%d deleted\n", first->data);
    if (first == last)
        last = NULL;
    else
        last->next = first->next;
    free(first);
}

void deleteEnd() {
    struct node *t;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("%d deleted\n", last->data);
    if (last->next == last) {
        free(last);
        last = NULL;
        return;
    }
    t = last->next;
    while (t->next != last)
        t = t->next;
    t->next = last->next;
    free(last);
    last = t;
}

void deleteKey(int key) {
    struct node *cur, *prev;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    prev = last;
    cur = last->next;
    do {
        if (cur->data == key) {
            if (cur == prev) { /* single node */
                last = NULL;
            } else {
                prev->next = cur->next;
                if (cur == last)
                    last = prev;
            }
            free(cur);
            printf("%d deleted\n", key);
            return;
        }
        prev = cur;
        cur = cur->next;
    } while (cur != last->next);
    printf("%d not found\n", key);
}

void search(int key) {
    struct node *t;
    int pos = 1;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    t = last->next;
    do {
        if (t->data == key) {
            printf("%d found at position %d\n", key, pos);
            return;
        }
        t = t->next;
        pos++;
    } while (t != last->next);
    printf("%d not found\n", key);
}

void display() {
    struct node *t;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    t = last->next;
    printf("List: ");
    do {
        printf("%d -> ", t->data);
        t = t->next;
    } while (t != last->next);
    printf("(back to %d)\n", last->next->data);
}

int main() {
    int choice, x;

    while (1) {
        printf("\n--- CIRCULAR LINKED LIST ---\n");
        printf("1. Insert at Beginning\n2. Insert at End\n3. Delete from Beginning\n");
        printf("4. Delete from End\n5. Delete a Value\n6. Search\n7. Display\n8. Exit\n");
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
            deleteBeginning();
            break;
        case 4:
            deleteEnd();
            break;
        case 5:
            printf("Enter value to delete: ");
            scanf("%d", &x);
            deleteKey(x);
            break;
        case 6:
            printf("Enter value to search: ");
            scanf("%d", &x);
            search(x);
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
