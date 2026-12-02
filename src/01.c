#include <stdio.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = c;
}

char pop() {
    if (top == -1)
        return '\0';
    return stack[top--];
}

void reverseString(char str[]) {
    int i;
    top = -1;
    for (i = 0; str[i] != '\0'; i++)
        push(str[i]);
    printf("Reversed string: ");
    while (top != -1)
        printf("%c", pop());
    printf("\n");
}

int isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

void checkParenthesis(char exp[]) {
    int i;
    top = -1;
    for (i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];
        if (c == '(' || c == '[' || c == '{') {
            push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (top == -1 || !isMatching(pop(), c)) {
                printf("Expression is NOT balanced\n");
                return;
            }
        }
    }
    if (top == -1)
        printf("Expression is balanced\n");
    else
        printf("Expression is NOT balanced\n");
}

void checkPalindrome(char str[]) {
    int i, len = strlen(str);
    top = -1;
    for (i = 0; i < len; i++)
        push(str[i]);
    for (i = 0; i < len; i++) {
        if (str[i] != pop()) {
            printf("\"%s\" is NOT a palindrome\n", str);
            return;
        }
    }
    printf("\"%s\" is a palindrome\n", str);
}

int main() {
    int choice;
    char str[MAX];

    while (1) {
        printf("\n--- STACK OPERATIONS ---\n");
        printf("1. String Reverse\n");
        printf("2. Balancing Parenthesis\n");
        printf("3. Palindrome Check\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter string: ");
            scanf(" %[^\n]", str);
            reverseString(str);
            break;
        case 2:
            printf("Enter expression: ");
            scanf(" %[^\n]", str);
            checkParenthesis(str);
            break;
        case 3:
            printf("Enter string: ");
            scanf(" %[^\n]", str);
            checkPalindrome(str);
            break;
        case 4:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
