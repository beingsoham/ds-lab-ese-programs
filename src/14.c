#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node *insert(struct node *r, int x) {
    if (r == NULL) {
        r = (struct node *)malloc(sizeof(struct node));
        r->data = x;
        r->left = r->right = NULL;
    } else if (x < r->data)
        r->left = insert(r->left, x);
    else if (x > r->data)
        r->right = insert(r->right, x);
    else
        printf("Duplicate value not allowed\n");
    return r;
}

struct node *search(struct node *r, int key) {
    while (r != NULL && r->data != key)
        r = (key < r->data) ? r->left : r->right;
    return r;
}

struct node *findMin(struct node *r) {
    while (r->left != NULL)
        r = r->left;
    return r;
}

struct node *deleteNode(struct node *r, int key) {
    struct node *t;
    if (r == NULL) {
        printf("%d not found\n", key);
        return NULL;
    }
    if (key < r->data)
        r->left = deleteNode(r->left, key);
    else if (key > r->data)
        r->right = deleteNode(r->right, key);
    else {
        /* case 1 & 2: zero or one child */
        if (r->left == NULL) {
            t = r->right;
            free(r);
            return t;
        }
        if (r->right == NULL) {
            t = r->left;
            free(r);
            return t;
        }
        /* case 3: two children - replace with inorder successor */
        t = findMin(r->right);
        r->data = t->data;
        r->right = deleteNode(r->right, t->data);
    }
    return r;
}

void inorder(struct node *r) {
    if (r == NULL) return;
    inorder(r->left);
    printf("%d ", r->data);
    inorder(r->right);
}

int main() {
    struct node *root = NULL;
    int choice, x;

    while (1) {
        printf("\n--- BST OPERATIONS ---\n");
        printf("1. Insert\n2. Search\n3. Delete\n4. Display (Inorder)\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;
        case 2:
            printf("Enter element to search: ");
            scanf("%d", &x);
            if (search(root, x) != NULL)
                printf("%d found in BST\n", x);
            else
                printf("%d not found\n", x);
            break;
        case 3:
            printf("Enter element to delete: ");
            scanf("%d", &x);
            root = deleteNode(root, x);
            break;
        case 4:
            printf("Inorder: ");
            inorder(root);
            printf("\n");
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
