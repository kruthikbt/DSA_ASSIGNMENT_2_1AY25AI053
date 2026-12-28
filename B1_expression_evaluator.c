#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR 200

typedef struct {
    int *data;
    int top, capacity;
} Stack;

void init(Stack *s) {
    s->capacity = 4;
    s->top = -1;
    s->data = (int *)malloc(s->capacity * sizeof(int));
    if (!s->data) {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

void push(Stack *s, int item, int show) {
    if (s->top == s->capacity - 1) {
        int *temp = (int *)realloc(s->data, 2 * s->capacity * sizeof(int));
        if (!temp) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        s->data = temp;
        if (show)
            printf("  stack grew from %d to %d\n", s->capacity, 2 * s->capacity);
        s->capacity *= 2;
    }
    s->data[++s->top] = item;
}

int pop(Stack *s) {
    return s->data[s->top--];
}

/* in-stack precedence */
int isp(char c) {
    if (c == '+' || c == '-') return 12;
    if (c == '*' || c == '/' || c == '%') return 13;
    return 0; /* '(' and end marker '#' */
}

/* incoming precedence */
int icp(char c) {
    if (c == '(') return 20;
    return isp(c);
}

int isOperator(char c) {
    return c != '\0' && strchr("+-*/%", c) != NULL;
}

/* checks brackets and the order of operands and operators */
int isValid(const char *e) {
    int depth = 0, needOperand = 1, i;
    for (i = 0; e[i]; i++) {
        char c = e[i];
        if (isdigit((unsigned char)c) && needOperand)
            needOperand = 0;
        else if (c == '(' && needOperand)
            depth++;
        else if (c == ')' && !needOperand && depth > 0)
            depth--;
        else if (isOperator(c) && !needOperand)
            needOperand = 1;
        else
            return 0;
    }
    return depth == 0 && !needOperand;
}

void showOperators(const Stack *s) {
    int i;
    printf("stack: ");
    for (i = 1; i <= s->top; i++)
        printf("%c ", s->data[i]);
    if (s->top == 0)
        printf("empty");
    printf("\n");
}

/* strict = 1 is used for the prefix conversion */
void convert(const char *in, char *out, int strict, int show) {
    Stack s;
    int i, n = 0;
    init(&s);
    push(&s, '#', show);
    for (i = 0; in[i]; i++) {
        char c = in[i];
        if (isdigit((unsigned char)c)) {
            out[n++] = c;
        } else if (c == ')') {
            while (s.data[s.top] != '(')
                out[n++] = (char)pop(&s);
            pop(&s);
        } else {
            while (strict ? isp(s.data[s.top]) > icp(c)
                          : isp(s.data[s.top]) >= icp(c))
                out[n++] = (char)pop(&s);
            push(&s, c, show);
        }
        if (show) {
            printf("  token %c  ", c);
            showOperators(&s);
        }
    }
    while (s.top > 0)
        out[n++] = (char)pop(&s);
    out[n] = '\0';
    free(s.data);
}

void evaluate(const char *post) {
    Stack s;
    int i, j, a, b;
    init(&s);
    for (i = 0; post[i]; i++) {
        char c = post[i];
        if (isdigit((unsigned char)c)) {
            push(&s, c - '0', 1);
        } else {
            b = pop(&s);
            a = pop(&s);
            if ((c == '/' || c == '%') && b == 0) {
                printf("Error: division by zero\n");
                free(s.data);
                return;
            }
            if (c == '+') a += b;
            else if (c == '-') a -= b;
            else if (c == '*') a *= b;
            else if (c == '/') a /= b;
            else a %= b;
            push(&s, a, 1);
        }
        printf("  token %c  stack: ", c);
        for (j = 0; j <= s.top; j++)
            printf("%d ", s.data[j]);
        printf("\n");
    }
    printf("Result: %d\n", pop(&s));
    free(s.data);
}

void reverse(const char *src, char *dest) {
    int i, n = (int)strlen(src);
    for (i = 0; i < n; i++) {
        char c = src[n - 1 - i];
        dest[i] = c == '(' ? ')' : c == ')' ? '(' : c;
    }
    dest[n] = '\0';
}

void printSpaced(const char *label, const char *s) {
    printf("%s: ", label);
    for (; *s; s++)
        printf("%c ", *s);
    printf("\n");
}

int main(void) {
    char infix[MAX_EXPR], post[MAX_EXPR], rev[MAX_EXPR], temp[MAX_EXPR], pre[MAX_EXPR];
    printf("Enter infix expression (no spaces): ");
    if (scanf("%199s", infix) != 1)
        return 0;
    if (!isValid(infix)) {
        printf("Rejected: unbalanced or invalid expression\n");
        return 0;
    }
    printf("\nConversion to postfix:\n");
    convert(infix, post, 0, 1);
    printSpaced("Postfix", post);
    printf("\nEvaluation:\n");
    evaluate(post);
    reverse(infix, rev);
    convert(rev, temp, 1, 0);
    reverse(temp, pre);
    printSpaced("Prefix", pre);
    return 0;
}
