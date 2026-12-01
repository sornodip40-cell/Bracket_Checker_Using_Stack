#include <stdio.h>
#define MAX 1000
char stack[MAX];
int top = -1;

void push(char ch) { if (top < MAX - 1) stack[++top] = ch; }
char pop(void) { return top == -1 ? '\0' : stack[top--]; }

int matching(char a, char b) {
    return (a == '(' && b == ')') || (a == '{' && b == '}') || (a == '[' && b == ']');
}

int isBalanced(const char expression[]) {
    top = -1;
    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];
        if (ch == '(' || ch == '{' || ch == '[') {
            if (top == MAX - 1) return 0;
            push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            char opening = pop();
            if (opening == '\0' || !matching(opening, ch)) return 0;
        }
    }
    return top == -1;
}

int main(void) {
    char expression[MAX];
    printf("Enter an expression: ");
    if (fgets(expression, sizeof(expression), stdin) == NULL) return 1;
    puts(isBalanced(expression) ? "Balanced brackets." : "Unbalanced brackets.");
    return 0;
}
