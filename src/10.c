#include <stdio.h>
#include <stdlib.h>

/* ---------- Singly Linked List polynomial ---------- */
struct snode {
    int coef, exp;
    struct snode *next;
};

/* insert term in descending order of exponent, combining like terms */
struct snode *sInsert(struct snode *head, int coef, int exp) {
    struct snode *n, *t, *prev = NULL;
    if (coef == 0)
        return head;
    t = head;
    while (t != NULL && t->exp > exp) {
        prev = t;
        t = t->next;
    }
    if (t != NULL && t->exp == exp) {
        t->coef += coef;
        return head;
    }
    n = (struct snode *)malloc(sizeof(struct snode));
    n->coef = coef;
    n->exp = exp;
    n->next = t;
    if (prev == NULL)
        return n;
    prev->next = n;
    return head;
}

struct snode *sAccept() {
    struct snode *head = NULL;
    int n, i, c, e;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Term %d - coefficient and exponent: ", i + 1);
        scanf("%d %d", &c, &e);
        head = sInsert(head, c, e);
    }
    return head;
}

void sDisplay(struct snode *head) {
    int first = 1;
    if (head == NULL) {
        printf("0\n");
        return;
    }
    while (head != NULL) {
        if (head->coef != 0) {
            if (!first && head->coef > 0)
                printf(" + ");
            else if (head->coef < 0)
                printf(" - ");
            printf("%d", abs(head->coef));
            if (head->exp > 1)
                printf("x^%d", head->exp);
            else if (head->exp == 1)
                printf("x");
            first = 0;
        }
        head = head->next;
    }
    printf("\n");
}

struct snode *sAdd(struct snode *p1, struct snode *p2) {
    struct snode *res = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            res = sInsert(res, p1->coef, p1->exp);
            p1 = p1->next;
        } else if (p1->exp < p2->exp) {
            res = sInsert(res, p2->coef, p2->exp);
            p2 = p2->next;
        } else {
            res = sInsert(res, p1->coef + p2->coef, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }
    for (; p1 != NULL; p1 = p1->next)
        res = sInsert(res, p1->coef, p1->exp);
    for (; p2 != NULL; p2 = p2->next)
        res = sInsert(res, p2->coef, p2->exp);
    return res;
}

/* ---------- Doubly Linked List polynomial ---------- */
struct dnode {
    int coef, exp;
    struct dnode *prev, *next;
};

struct dnode *dInsert(struct dnode *head, int coef, int exp) {
    struct dnode *n, *t, *p = NULL;
    if (coef == 0)
        return head;
    t = head;
    while (t != NULL && t->exp > exp) {
        p = t;
        t = t->next;
    }
    if (t != NULL && t->exp == exp) {
        t->coef += coef;
        return head;
    }
    n = (struct dnode *)malloc(sizeof(struct dnode));
    n->coef = coef;
    n->exp = exp;
    n->next = t;
    n->prev = p;
    if (t != NULL)
        t->prev = n;
    if (p == NULL)
        return n;
    p->next = n;
    return head;
}

struct dnode *dAccept() {
    struct dnode *head = NULL;
    int n, i, c, e;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Term %d - coefficient and exponent: ", i + 1);
        scanf("%d %d", &c, &e);
        head = dInsert(head, c, e);
    }
    return head;
}

void dDisplay(struct dnode *head) {
    int first = 1;
    if (head == NULL) {
        printf("0\n");
        return;
    }
    while (head != NULL) {
        if (head->coef != 0) {
            if (!first && head->coef > 0)
                printf(" + ");
            else if (head->coef < 0)
                printf(" - ");
            printf("%d", abs(head->coef));
            if (head->exp > 1)
                printf("x^%d", head->exp);
            else if (head->exp == 1)
                printf("x");
            first = 0;
        }
        head = head->next;
    }
    printf("\n");
}

struct dnode *dAdd(struct dnode *p1, struct dnode *p2) {
    struct dnode *res = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            res = dInsert(res, p1->coef, p1->exp);
            p1 = p1->next;
        } else if (p1->exp < p2->exp) {
            res = dInsert(res, p2->coef, p2->exp);
            p2 = p2->next;
        } else {
            res = dInsert(res, p1->coef + p2->coef, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }
    for (; p1 != NULL; p1 = p1->next)
        res = dInsert(res, p1->coef, p1->exp);
    for (; p2 != NULL; p2 = p2->next)
        res = dInsert(res, p2->coef, p2->exp);
    return res;
}

int main() {
    int choice;
    struct snode *s1 = NULL, *s2 = NULL, *s3;
    struct dnode *d1 = NULL, *d2 = NULL, *d3;

    while (1) {
        printf("\n--- POLYNOMIAL OPERATIONS ---\n");
        printf("Singly Linked List:\n");
        printf("  1. Accept two polynomials\n  2. Display\n  3. Add\n");
        printf("Doubly Linked List:\n");
        printf("  4. Accept two polynomials\n  5. Display\n  6. Add\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Polynomial 1:\n");
            s1 = sAccept();
            printf("Polynomial 2:\n");
            s2 = sAccept();
            break;
        case 2:
            printf("P1 = ");
            sDisplay(s1);
            printf("P2 = ");
            sDisplay(s2);
            break;
        case 3:
            s3 = sAdd(s1, s2);
            printf("P1 + P2 = ");
            sDisplay(s3);
            break;
        case 4:
            printf("Polynomial 1:\n");
            d1 = dAccept();
            printf("Polynomial 2:\n");
            d2 = dAccept();
            break;
        case 5:
            printf("P1 = ");
            dDisplay(d1);
            printf("P2 = ");
            dDisplay(d2);
            break;
        case 6:
            d3 = dAdd(d1, d2);
            printf("P1 + P2 = ");
            dDisplay(d3);
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
