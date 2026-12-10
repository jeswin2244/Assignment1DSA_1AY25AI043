#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *data;
    int top;
    int capacity;
} CharStack;

typedef struct {
    int *data;
    int top;
    int capacity;
} IntStack;

void initCharStack(CharStack *s, int cap) {
    s->data = (char *)malloc(cap * sizeof(char));
    if (s->data == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    s->top = -1;
    s->capacity = cap;
}

void pushChar(CharStack *s, char ch, int reportResize) {
    if (s->top == s->capacity - 1) {
        int oldCap = s->capacity;
        int newCap = oldCap * 2;
        char *temp = (char *)realloc(s->data, newCap * sizeof(char));
        if (temp == NULL) {
            printf("Realloc failed\n");
            free(s->data);
            exit(1);
        }
        s->data = temp;
        s->capacity = newCap;
        if (reportResize) {
            printf("  [Notice] stack grew from %d to %d\n", oldCap, newCap);
        }
    }
    s->data[++(s->top)] = ch;
}

char popChar(CharStack *s) {
    return s->data[(s->top)--];
}

char peekChar(CharStack *s) {
    return s->data[s->top];
}

void printCharStack(CharStack *s) {
    int i;
    printf("[");
    for (i = 0; i <= s->top; i++) {
        printf("%c", s->data[i]);
        if (i < s->top) {
            printf(" ");
        }
    }
    printf("]");
}

void freeCharStack(CharStack *s) {
    free(s->data);
}

void initIntStack(IntStack *s, int cap) {
    s->data = (int *)malloc(cap * sizeof(int));
    if (s->data == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    s->top = -1;
    s->capacity = cap;
}

void pushInt(IntStack *s, int val) {
    if (s->top == s->capacity - 1) {
        int newCap = s->capacity * 2;
        int *temp = (int *)realloc(s->data, newCap * sizeof(int));
        if (temp == NULL) {
            printf("Realloc failed\n");
            free(s->data);
            exit(1);
        }
        s->data = temp;
        s->capacity = newCap;
    }
    s->data[++(s->top)] = val;
}

int popInt(IntStack *s) {
    return s->data[(s->top)--];
}

void printIntStack(IntStack *s) {
    int i;
    printf("[");
    for (i = 0; i <= s->top; i++) {
        printf("%d", s->data[i]);
        if (i < s->top) {
            printf(" ");
        }
    }
    printf("]");
}

void freeIntStack(IntStack *s) {
    free(s->data);
}

int isp(char ch) {
    switch (ch) {
        case '#': return 0;
        case '(': return 0;
        case '+':
        case '-': return 12;
        case '*':
        case '/':
        case '%': return 13;
        case ')': return 19;
    }
    return -1;
}

int icp(char ch) {
    switch (ch) {
        case '(': return 20;
        case '+':
        case '-': return 12;
        case '*':
        case '/':
        case '%': return 13;
        case ')': return 19;
    }
    return -1;
}

int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%';
}

int checkBalanced(const char *expr) {
    int count = 0;
    int i;
    for (i = 0; expr[i] != '\0'; i++) {
        if (expr[i] == '(') {
            count++;
        } else if (expr[i] == ')') {
            count--;
            if (count < 0) {
                return 0;
            }
        }
    }
    return count == 0;
}

void infixToPostfix(const char *infix, char *postfix) {
    CharStack s;
    int i, k = 0;
    initCharStack(&s, 4);
    pushChar(&s, '#', 1);

    printf("\n--- Infix to Postfix Conversion ---\n");
    printf("%-8s %-25s %-25s\n", "Token", "Operator Stack", "Postfix So Far");

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (isdigit((unsigned char)ch)) {
            postfix[k++] = ch;
            postfix[k++] = ' ';
        } else if (ch == ')') {
            while (peekChar(&s) != '(') {
                postfix[k++] = popChar(&s);
                postfix[k++] = ' ';
            }
            popChar(&s);
        } else if (ch == '(' || isOperator(ch)) {
            while (isp(peekChar(&s)) >= icp(ch)) {
                postfix[k++] = popChar(&s);
                postfix[k++] = ' ';
            }
            pushChar(&s, ch, 1);
        }
        postfix[k] = '\0';
        printf("%-8c ", ch);
        printCharStack(&s);
        printf(" %*s %s\n", 24 - (s.top * 2 + 2), "", postfix);
    }

    while (peekChar(&s) != '#') {
        postfix[k++] = popChar(&s);
        postfix[k++] = ' ';
    }
    if (k > 0 && postfix[k - 1] == ' ') {
        k--;
    }
    postfix[k] = '\0';
    printf("%-8s ", "END");
    printCharStack(&s);
    printf(" %*s %s\n", 24 - (s.top * 2 + 2), "", postfix);

    freeCharStack(&s);
}

void infixToPrefix(const char *infix, char *prefix) {
    char rev[256];
    char revPost[256];
    CharStack s;
    int len = (int)strlen(infix);
    int i, j = 0, k = 0;

    for (i = len - 1; i >= 0; i--) {
        char ch = infix[i];
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (ch == '(') {
            rev[j++] = ')';
        } else if (ch == ')') {
            rev[j++] = '(';
        } else {
            rev[j++] = ch;
        }
    }
    rev[j] = '\0';

    initCharStack(&s, 4);
    pushChar(&s, '#', 0);

    for (i = 0; rev[i] != '\0'; i++) {
        char ch = rev[i];
        if (isdigit((unsigned char)ch)) {
            revPost[k++] = ch;
            revPost[k++] = ' ';
        } else if (ch == ')') {
            while (peekChar(&s) != '(') {
                revPost[k++] = popChar(&s);
                revPost[k++] = ' ';
            }
            popChar(&s);
        } else if (ch == '(' || isOperator(ch)) {
            while (isp(peekChar(&s)) > icp(ch)) {
                revPost[k++] = popChar(&s);
                revPost[k++] = ' ';
            }
            pushChar(&s, ch, 0);
        }
    }
    while (peekChar(&s) != '#') {
        revPost[k++] = popChar(&s);
        revPost[k++] = ' ';
    }
    if (k > 0 && revPost[k - 1] == ' ') {
        k--;
    }
    revPost[k] = '\0';
    freeCharStack(&s);

    j = 0;
    for (i = k - 1; i >= 0; i--) {
        prefix[j++] = revPost[i];
    }
    prefix[j] = '\0';
}

int evaluatePostfix(const char *postfix) {
    IntStack s;
    int i, result;
    initIntStack(&s, 4);

    printf("\n--- Postfix Evaluation ---\n");
    printf("%-8s %-25s\n", "Token", "Operand Stack");

    for (i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (isdigit((unsigned char)ch)) {
            pushInt(&s, ch - '0');
        } else if (isOperator(ch)) {
            int op2 = popInt(&s);
            int op1 = popInt(&s);
            int res = 0;
            switch (ch) {
                case '+': res = op1 + op2; break;
                case '-': res = op1 - op2; break;
                case '*': res = op1 * op2; break;
                case '/': res = op1 / op2; break;
                case '%': res = op1 % op2; break;
            }
            pushInt(&s, res);
        }
        printf("%-8c ", ch);
        printIntStack(&s);
        printf("\n");
    }

    result = popInt(&s);
    freeIntStack(&s);
    return result;
}

int main(void) {
    char infix[256];
    char postfix[512];
    char prefix[512];
    int n, i;

    printf("Enter number of expressions to evaluate: ");
    if (scanf("%d", &n) != 1) {
        return 1;
    }
    getchar();

    for (i = 1; i <= n; i++) {
        printf("\n========================================\n");
        printf("Enter infix expression %d: ", i);
        if (fgets(infix, sizeof(infix), stdin) == NULL) {
            break;
        }
        infix[strcspn(infix, "\r\n")] = '\0';
        printf("Infix: %s\n", infix);

        if (!checkBalanced(infix)) {
            printf("Error: Unbalanced parentheses in \"%s\". Expression rejected.\n", infix);
            continue;
        }

        infixToPostfix(infix, postfix);
        infixToPrefix(infix, prefix);
        printf("\nPostfix Form: %s\n", postfix);
        printf("Prefix Form : %s\n", prefix);

        int result = evaluatePostfix(postfix);
        printf("\nResult: %d\n", result);
    }

    return 0;
}
