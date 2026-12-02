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
    return r;
}

struct node *create() {
    struct node *r = NULL;
    int n, i, x;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &x);
        r = insert(r, x);
    }
    return r;
}

void preorder(struct node *r) {
    if (r == NULL) return;
    printf("%d ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void inorder(struct node *r) {
    if (r == NULL) return;
    inorder(r->left);
    printf("%d ", r->data);
    inorder(r->right);
}

void postorder(struct node *r) {
    if (r == NULL) return;
    postorder(r->left);
    postorder(r->right);
    printf("%d ", r->data);
}

/* swaps children in place - no new tree is created */
void mirror(struct node *r) {
    struct node *t;
    if (r == NULL) return;
    t = r->left;
    r->left = r->right;
    r->right = t;
    mirror(r->left);
    mirror(r->right);
}

int height(struct node *r) {
    int lh, rh;
    if (r == NULL) return 0;
    lh = height(r->left);
    rh = height(r->right);
    return (lh > rh ? lh : rh) + 1;
}

void printLevel(struct node *r, int level) {
    if (r == NULL) return;
    if (level == 1)
        printf("%d ", r->data);
    else {
        printLevel(r->left, level - 1);
        printLevel(r->right, level - 1);
    }
}

void levelWise(struct node *r) {
    int i, h = height(r);
    for (i = 1; i <= h; i++) {
        printf("Level %d: ", i - 1);
        printLevel(r, i);
        printf("\n");
    }
}

void leafNodes(struct node *r) {
    if (r == NULL) return;
    if (r->left == NULL && r->right == NULL)
        printf("%d ", r->data);
    leafNodes(r->left);
    leafNodes(r->right);
}

int isEqual(struct node *a, struct node *b) {
    if (a == NULL && b == NULL) return 1;
    if (a == NULL || b == NULL) return 0;
    return a->data == b->data &&
           isEqual(a->left, b->left) &&
           isEqual(a->right, b->right);
}

int main() {
    struct node *root = NULL, *root2 = NULL;
    int choice;

    while (1) {
        printf("\n--- BINARY SEARCH TREE ---\n");
        printf("1. Create BST\n2. Preorder\n3. Inorder\n4. Postorder\n");
        printf("5. Mirror Image\n6. Height\n7. Level-wise Display\n");
        printf("8. Leaf Nodes\n9. Equality of Two Trees\n10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            root = create();
            break;
        case 2:
            printf("Preorder: ");
            preorder(root);
            printf("\n");
            break;
        case 3:
            printf("Inorder: ");
            inorder(root);
            printf("\n");
            break;
        case 4:
            printf("Postorder: ");
            postorder(root);
            printf("\n");
            break;
        case 5:
            mirror(root);
            printf("Mirror image (level-wise):\n");
            levelWise(root);
            mirror(root); /* restore so the BST stays valid */
            break;
        case 6:
            printf("Height = %d\n", height(root));
            break;
        case 7:
            levelWise(root);
            break;
        case 8:
            printf("Leaf nodes: ");
            leafNodes(root);
            printf("\n");
            break;
        case 9:
            printf("Create second BST:\n");
            root2 = create();
            printf(isEqual(root, root2) ? "Trees are EQUAL\n" : "Trees are NOT equal\n");
            break;
        case 10:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
