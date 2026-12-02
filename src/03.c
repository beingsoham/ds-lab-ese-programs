#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

int valStack[MAX];
int vtop = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }
char peek() { return stack[top]; }

void vpush(int v) { valStack[++vtop] = v; }
int vpop() { return valStack[vtop--]; }

int precedence(char op) {
    switch (op) {
    case '^': return 3;
    case '*':
    case '/': return 2;
    case '+':
    case '-': return 1;
    }
    return 0;
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

void reverse(char s[]) {
    int i, j;
    char t;
    for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
        t = s[i];
        s[i] = s[j];
        s[j] = t;
    }
}

void infixToPrefix(char infix[], char prefix[]) {
    char rev[MAX];
    int i, k = 0;
    char c;

    /* Step 1: reverse the infix and swap brackets */
    strcpy(rev, infix);
    reverse(rev);
    for (i = 0; rev[i] != '\0'; i++) {
        if (rev[i] == '(') rev[i] = ')';
        else if (rev[i] == ')') rev[i] = '(';
    }

    /* Step 2: convert to (modified) postfix */
    top = -1;
    for (i = 0; rev[i] != '\0'; i++) {
        c = rev[i];
        if (c == ' ')
            continue;
        if (isalnum(c)) {
            prefix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && peek() != '(')
                prefix[k++] = pop();
            pop();
        } else if (isOperator(c)) {
            while (top != -1 && peek() != '(' &&
                   (precedence(peek()) > precedence(c) ||
                    (precedence(peek()) == precedence(c) && c == '^')))
                prefix[k++] = pop();
            push(c);
        }
    }
    while (top != -1)
        prefix[k++] = pop();
    prefix[k] = '\0';

    /* Step 3: reverse the result */
    reverse(prefix);
}

int power(int a, int b) {
    int r = 1;
    while (b-- > 0)
        r *= a;
    return r;
}

int evaluatePrefix(char prefix[]) {
    int i, a, b;
    char c;
    vtop = -1;

    /* scan from right to left */
    for (i = strlen(prefix) - 1; i >= 0; i--) {
        c = prefix[i];
        if (isdigit(c)) {
            vpush(c - '0');
        } else if (isOperator(c)) {
            a = vpop();
            b = vpop();
            switch (c) {
            case '+': vpush(a + b); break;
            case '-': vpush(a - b); break;
            case '*': vpush(a * b); break;
            case '/': vpush(a / b); break;
            case '^': vpush(power(a, b)); break;
            }
        }
    }
    return vpop();
}

int main() {
    int choice;
    char infix[MAX], prefix[MAX];

    while (1) {
        printf("\n--- INFIX TO PREFIX ---\n");
        printf("1. Convert Infix to Prefix\n");
        printf("2. Evaluate Prefix Expression\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter infix expression (e.g. (a+b)*c): ");
            scanf(" %[^\n]", infix);
            infixToPrefix(infix, prefix);
            printf("Prefix expression: %s\n", prefix);
            break;
        case 2:
            printf("Enter prefix expression with single digits (e.g. +*235): ");
            scanf(" %[^\n]", prefix);
            printf("Result = %d\n", evaluatePrefix(prefix));
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
