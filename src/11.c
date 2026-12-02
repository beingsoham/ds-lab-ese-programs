/* Generalized Linked List
   Input format example: (a,(b,c),d,(e,(f)))
   Atoms are single characters. */
#include <stdio.h>
#include <stdlib.h>

struct gnode {
    int tag; /* 0 = atom, 1 = sublist */
    union {
        char atom;
        struct gnode *down;
    } u;
    struct gnode *next;
};

struct gnode *newNode(int tag) {
    struct gnode *n = (struct gnode *)malloc(sizeof(struct gnode));
    n->tag = tag;
    n->u.down = NULL;
    n->next = NULL;
    return n;
}

/* s[*i] must be '(' when called */
struct gnode *parse(char s[], int *i) {
    struct gnode *head = NULL, *tail = NULL, *n;
    (*i)++; /* skip '(' */
    while (s[*i] != ')' && s[*i] != '\0') {
        if (s[*i] == ',' || s[*i] == ' ') {
            (*i)++;
            continue;
        }
        if (s[*i] == '(') {
            n = newNode(1);
            n->u.down = parse(s, i);
        } else {
            n = newNode(0);
            n->u.atom = s[*i];
            (*i)++;
        }
        if (head == NULL)
            head = tail = n;
        else {
            tail->next = n;
            tail = n;
        }
    }
    if (s[*i] == ')')
        (*i)++; /* skip ')' */
    return head;
}

void display(struct gnode *list) {
    printf("(");
    while (list != NULL) {
        if (list->tag == 0)
            printf("%c", list->u.atom);
        else
            display(list->u.down);
        if (list->next != NULL)
            printf(",");
        list = list->next;
    }
    printf(")");
}

int depth(struct gnode *list) {
    int max = 0, d;
    while (list != NULL) {
        if (list->tag == 1) {
            d = depth(list->u.down);
            if (d > max)
                max = d;
        }
        list = list->next;
    }
    return max + 1;
}

int countAtoms(struct gnode *list) {
    int c = 0;
    while (list != NULL) {
        if (list->tag == 0)
            c++;
        else
            c += countAtoms(list->u.down);
        list = list->next;
    }
    return c;
}

int length(struct gnode *list) { /* top-level elements */
    int c = 0;
    while (list != NULL) {
        c++;
        list = list->next;
    }
    return c;
}

struct gnode *copy(struct gnode *list) {
    struct gnode *n;
    if (list == NULL)
        return NULL;
    n = newNode(list->tag);
    if (list->tag == 0)
        n->u.atom = list->u.atom;
    else
        n->u.down = copy(list->u.down);
    n->next = copy(list->next);
    return n;
}

int equal(struct gnode *a, struct gnode *b) {
    while (a != NULL && b != NULL) {
        if (a->tag != b->tag)
            return 0;
        if (a->tag == 0 && a->u.atom != b->u.atom)
            return 0;
        if (a->tag == 1 && !equal(a->u.down, b->u.down))
            return 0;
        a = a->next;
        b = b->next;
    }
    return a == NULL && b == NULL;
}

int search(struct gnode *list, char key) {
    while (list != NULL) {
        if (list->tag == 0 && list->u.atom == key)
            return 1;
        if (list->tag == 1 && search(list->u.down, key))
            return 1;
        list = list->next;
    }
    return 0;
}

struct gnode *readList() {
    char s[200];
    int i = 0;
    printf("Enter GLL (e.g. (a,(b,c),d)): ");
    scanf(" %[^\n]", s);
    while (s[i] == ' ')
        i++;
    if (s[i] != '(') {
        printf("List must start with '('\n");
        return NULL;
    }
    return parse(s, &i);
}

int main() {
    int choice;
    char key;
    struct gnode *L1 = NULL, *L2 = NULL, *C;

    while (1) {
        printf("\n--- GENERALIZED LINKED LIST ---\n");
        printf("1. Create List\n2. Display\n3. Depth\n4. Length (top level)\n");
        printf("5. Count Atoms\n6. Search Atom\n7. Copy List\n8. Check Equality with another list\n9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            L1 = readList();
            break;
        case 2:
            display(L1);
            printf("\n");
            break;
        case 3:
            printf("Depth = %d\n", depth(L1));
            break;
        case 4:
            printf("Length = %d\n", length(L1));
            break;
        case 5:
            printf("Number of atoms = %d\n", countAtoms(L1));
            break;
        case 6:
            printf("Enter atom to search: ");
            scanf(" %c", &key);
            printf(search(L1, key) ? "Found\n" : "Not found\n");
            break;
        case 7:
            C = copy(L1);
            printf("Copied list: ");
            display(C);
            printf("\n");
            break;
        case 8:
            printf("Second list - ");
            L2 = readList();
            printf(equal(L1, L2) ? "Lists are EQUAL\n" : "Lists are NOT equal\n");
            break;
        case 9:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
