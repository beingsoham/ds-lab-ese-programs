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

void infixToPostfix(char infix[], char postfix[]) {
    int i, k = 0;
    char c;
    top = -1;

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];
        if (c == ' ')
            continue;
        if (isalnum(c)) {
            postfix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && peek() != '(')
                postfix[k++] = pop();
            pop(); /* remove '(' */
        } else if (isOperator(c)) {
            /* '^' is right associative */
            while (top != -1 && peek() != '(' &&
                   (precedence(peek()) > precedence(c) ||
                    (precedence(peek()) == precedence(c) && c != '^')))
                postfix[k++] = pop();
            push(c);
        }
    }
    while (top != -1)
        postfix[k++] = pop();
    postfix[k] = '\0';
}

int power(int a, int b) {
    int r = 1;
    while (b-- > 0)
        r *= a;
    return r;
}

int evaluatePostfix(char postfix[]) {
    int i, a, b;
    char c;
    vtop = -1;

    for (i = 0; postfix[i] != '\0'; i++) {
        c = postfix[i];
        if (isdigit(c)) {
            vpush(c - '0');
        } else if (isOperator(c)) {
            b = vpop();
            a = vpop();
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
    char infix[MAX], postfix[MAX];

    while (1) {
        printf("\n--- INFIX TO POSTFIX ---\n");
        printf("1. Convert Infix to Postfix\n");
        printf("2. Evaluate Postfix Expression\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter infix expression (e.g. a+b*(c-d)): ");
            scanf(" %[^\n]", infix);
            infixToPostfix(infix, postfix);
            printf("Postfix expression: %s\n", postfix);
            break;
        case 2:
            printf("Enter postfix expression with single digits (e.g. 23*5+): ");
            scanf(" %[^\n]", postfix);
            printf("Result = %d\n", evaluatePostfix(postfix));
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
