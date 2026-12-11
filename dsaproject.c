
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// Stack for operators
char stack[MAX];
int top = -1;

// Stack for expression strings
char expStack[MAX][MAX];
int expTop = -1;

// Stack for numerical evaluation
int numStack[MAX];
int numTop = -1;

// ---------------- STACK OPERATIONS ----------------

void push(char ch) {
    if (top < MAX - 1)
        stack[++top] = ch;
}

char pop() {
    if (top >= 0)
        return stack[top--];
    return '\0';
}

char peek() {
    if (top >= 0)
        return stack[top];
    return '\0';
}

void pushNum(int n) {
    if (numTop < MAX - 1)
        numStack[++numTop] = n;
}

int popNum() {
    if (numTop >= 0)
        return numStack[numTop--];
    return 0;
}

void pushExp(char *s) {
    if (expTop < MAX - 1)
        strcpy(expStack[++expTop], s);
}

void popExp(char *s) {
    if (expTop >= 0)
        strcpy(s, expStack[expTop--]);
}

// ---------------- PRECEDENCE ----------------

int precedence(char ch) {
    if (ch == '^')
        return 3;
    if (ch == '*' || ch == '/' || ch == '%')
        return 2;
    if (ch == '+' || ch == '-')
        return 1;
    return 0;
}

// ---------------- INFIX TO POSTFIX ----------------

int infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    char ch;

    top = -1;

    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];

        if (isalnum((unsigned char)ch)) {
            postfix[j++] = ch;
        }
        else if (ch == '(') {
            push(ch);
        }
        else if (ch == ')') {
            while (top != -1 && peek() != '(')
                postfix[j++] = pop();

            if (top == -1)
                return 0;

            pop();
        }
        else if (ch == '+' || ch == '-' ||
                 ch == '*' || ch == '/' ||
                 ch == '%' || ch == '^') {

            while (top != -1 && peek() != '(' &&
                (precedence(peek()) > precedence(ch) ||
                (precedence(peek()) == precedence(ch)
                && ch != '^'))) {
                postfix[j++] = pop();
            }

            push(ch);
        }
        else {
            return 0;
        }
    }

    while (top != -1) {
        if (peek() == '(')
            return 0;

        postfix[j++] = pop();
    }

    postfix[j] = '\0';
    return 1;
}

// ---------------- POSTFIX TO PREFIX ----------------

int postfixToPrefix(char postfix[], char prefix[]) {
    int i;
    char a[MAX], b[MAX], temp[MAX];

    expTop = -1;

    for (i = 0; postfix[i] != '\0'; i++) {

        if (isalnum((unsigned char)postfix[i])) {
            temp[0] = postfix[i];
            temp[1] = '\0';
            pushExp(temp);
        }
        else {
            if (expTop < 1)
                return 0;

            popExp(b);
            popExp(a);

            temp[0] = postfix[i];
            temp[1] = '\0';

            strcat(temp, a);
            strcat(temp, b);

            pushExp(temp);
        }
    }

    if (expTop != 0)
        return 0;

    popExp(prefix);
    return 1;
}

// ---------------- POSTFIX EVALUATION ----------------

int evaluatePostfix(char exp[], int *result) {
    int i, a, b, ans;
    numTop = -1;

    for (i = 0; exp[i] != '\0'; i++) {

        if (isdigit((unsigned char)exp[i])) {
            pushNum(exp[i] - '0');
        }
        else {
            if (numTop < 1)
                return 0;

            b = popNum();
            a = popNum();

            switch (exp[i]) {
                case '+': ans = a + b; break;
                case '-': ans = a - b; break;
                case '*': ans = a * b; break;

                case '/':
                    if (b == 0) return 0;
                    ans = a / b;
                    break;

                case '%':
                    if (b == 0) return 0;
                    ans = a % b;
                    break;

                case '^':
                    ans = 1;
                    if (b < 0) return 0;
                    for (int k = 0; k < b; k++)
                        ans *= a;
                    break;

                default:
                    return 0;
            }

            pushNum(ans);
        }
    }

    if (numTop != 0)
        return 0;

    *result = popNum();
    return 1;
}

// ---------------- PREFIX EVALUATION ----------------

int evaluatePrefix(char exp[], int *result) {
    int i, a, b, ans;

    numTop = -1;

    for (i = (int)strlen(exp) - 1; i >= 0; i--) {

        if (isdigit((unsigned char)exp[i])) {
            pushNum(exp[i] - '0');
        }
        else {
            if (numTop < 1)
                return 0;

            a = popNum();
            b = popNum();

            switch (exp[i]) {
                case '+': ans = a + b; break;
                case '-': ans = a - b; break;
                case '*': ans = a * b; break;

                case '/':
                    if (b == 0) return 0;
                    ans = a / b;
                    break;

                case '%':
                    if (b == 0) return 0;
                    ans = a % b;
                    break;

                case '^':
                    ans = 1;
                    if (b < 0) return 0;
                    for (int k = 0; k < b; k++)
                        ans *= a;
                    break;

                default:
                    return 0;
            }

            pushNum(ans);
        }
    }

    if (numTop != 0)
        return 0;

    *result = popNum();
    return 1;
}

// ---------------- MAIN MENU ----------------

int main() {

    int choice, result;
    char infix[MAX], postfix[MAX], prefix[MAX];

    do {
        printf("\n====================================\n");
        printf(" EXPRESSION CONVERSION & EVALUATION\n");
        printf("====================================\n");

        printf("1. Infix to Postfix\n");
        printf("2. Infix to Prefix\n");
        printf("3. Evaluate Postfix\n");
        printf("4. Evaluate Prefix\n");
        printf("5. Display Operator Precedence\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu input.\n");
            return 1;
        }

        switch (choice) {

            case 1:
                printf("Enter infix expression: ");
                scanf("%99s", infix);

                if (infixToPostfix(infix, postfix))
                    printf("Postfix: %s\n", postfix);
                else
                    printf("Invalid expression!\n");
                break;

            case 2:
                printf("Enter infix expression: ");
                scanf("%99s", infix);

                if (infixToPostfix(infix, postfix) &&
                    postfixToPrefix(postfix, prefix)) {
                    printf("Prefix: %s\n", prefix);
                }
                else {
                    printf("Invalid expression!\n");
                }
                break;

            case 3:
                printf("Enter postfix expression: ");
                scanf("%99s", postfix);

                if (evaluatePostfix(postfix, &result))
                    printf("Result: %d\n", result);
                else
                    printf("Invalid expression or arithmetic error!\n");
                break;

            case 4:
                printf("Enter prefix expression: ");
                scanf("%99s", prefix);

                if (evaluatePrefix(prefix, &result))
                    printf("Result: %d\n", result);
                else
                    printf("Invalid expression or arithmetic error!\n");
                break;

            case 5:
                printf("\nOperator Precedence\n");
                printf("^       : 3\n");
                printf("* / %%   : 2\n");
                printf("+ -     : 1\n");
                break;

            case 6:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
