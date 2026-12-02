/* Threaded Binary Tree (in-order threaded BST)
   lthread = 1 -> left pointer is a thread to inorder predecessor
   rthread = 1 -> right pointer is a thread to inorder successor */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node *root = NULL;

struct node *createNode(int x) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;
    return n;
}

void insert(int x) {
    struct node *ptr = root, *par = NULL, *n;

    while (ptr != NULL) {
        if (x == ptr->data) {
            printf("Duplicate value\n");
            return;
        }
        par = ptr;
        if (x < ptr->data) {
            if (ptr->lthread == 0) ptr = ptr->left;
            else break;
        } else {
            if (ptr->rthread == 0) ptr = ptr->right;
            else break;
        }
    }

    n = createNode(x);
    if (par == NULL) {
        root = n;
    } else if (x < par->data) {
        n->left = par->left;   /* predecessor thread */
        n->right = par;        /* successor thread */
        par->lthread = 0;
        par->left = n;
    } else {
        n->left = par;
        n->right = par->right;
        par->rthread = 0;
        par->right = n;
    }
    printf("%d inserted\n", x);
}

struct node *inorderSuccessor(struct node *p) {
    if (p->rthread == 1)
        return p->right;
    p = p->right;
    while (p->lthread == 0)
        p = p->left;
    return p;
}

struct node *inorderPredecessor(struct node *p) {
    if (p->lthread == 1)
        return p->left;
    p = p->left;
    while (p->rthread == 0)
        p = p->right;
    return p;
}

void inorder() {
    struct node *p = root;
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }
    while (p->lthread == 0) /* go to leftmost node */
        p = p->left;
    printf("Inorder: ");
    while (p != NULL) {
        printf("%d ", p->data);
        p = inorderSuccessor(p);
    }
    printf("\n");
}

void search(int key) {
    struct node *p = root;
    while (p != NULL) {
        if (key == p->data) {
            printf("%d found\n", key);
            return;
        }
        if (key < p->data) {
            if (p->lthread == 0) p = p->left;
            else break;
        } else {
            if (p->rthread == 0) p = p->right;
            else break;
        }
    }
    printf("%d not found\n", key);
}

/* Case A: leaf node */
void caseA(struct node *par, struct node *ptr) {
    if (par == NULL)
        root = NULL;
    else if (ptr == par->left) {
        par->lthread = 1;
        par->left = ptr->left;
    } else {
        par->rthread = 1;
        par->right = ptr->right;
    }
    free(ptr);
}

/* Case B: node with exactly one child */
void caseB(struct node *par, struct node *ptr) {
    struct node *child, *s, *p;

    child = (ptr->lthread == 0) ? ptr->left : ptr->right;

    if (par == NULL)
        root = child;
    else if (ptr == par->left)
        par->left = child;
    else
        par->right = child;

    s = inorderSuccessor(ptr);
    p = inorderPredecessor(ptr);

    if (ptr->lthread == 0) /* had left subtree */
        p->right = s;
    else                   /* had right subtree */
        s->left = p;

    free(ptr);
}

/* Case C: node with two children */
void caseC(struct node *ptr) {
    struct node *parsucc = ptr, *succ = ptr->right;

    while (succ->lthread == 0) {
        parsucc = succ;
        succ = succ->left;
    }
    ptr->data = succ->data;

    if (succ->lthread == 1 && succ->rthread == 1)
        caseA(parsucc, succ);
    else
        caseB(parsucc, succ);
}

void deleteNode(int key) {
    struct node *par = NULL, *ptr = root;

    while (ptr != NULL) {
        if (key == ptr->data)
            break;
        par = ptr;
        if (key < ptr->data) {
            if (ptr->lthread == 0) ptr = ptr->left;
            else { ptr = NULL; break; }
        } else {
            if (ptr->rthread == 0) ptr = ptr->right;
            else { ptr = NULL; break; }
        }
    }

    if (ptr == NULL) {
        printf("%d not found\n", key);
        return;
    }

    if (ptr->lthread == 0 && ptr->rthread == 0)
        caseC(ptr);
    else if (ptr->lthread == 0 || ptr->rthread == 0)
        caseB(par, ptr);
    else
        caseA(par, ptr);
    printf("%d deleted\n", key);
}

int main() {
    int choice, x, n, i;

    while (1) {
        printf("\n--- THREADED BINARY TREE ---\n");
        printf("1. Create (insert n nodes)\n2. Insert Element\n3. Search\n");
        printf("4. Delete Element\n5. Inorder Traversal\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter number of nodes: ");
            scanf("%d", &n);
            printf("Enter %d elements: ", n);
            for (i = 0; i < n; i++) {
                scanf("%d", &x);
                insert(x);
            }
            break;
        case 2:
            printf("Enter element: ");
            scanf("%d", &x);
            insert(x);
            break;
        case 3:
            printf("Enter element to search: ");
            scanf("%d", &x);
            search(x);
            break;
        case 4:
            printf("Enter element to delete: ");
            scanf("%d", &x);
            deleteNode(x);
            break;
        case 5:
            inorder();
            break;
        case 6:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
