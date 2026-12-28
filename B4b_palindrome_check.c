#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    char data;
    struct node *link;
} Node;

Node *top = NULL;                  /* linked stack */
Node *front = NULL, *rear = NULL;  /* linked queue */

Node *createNode(char c) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    p->data = c;
    p->link = NULL;
    return p;
}

void push(char c) {
    Node *p = createNode(c);
    p->link = top;
    top = p;
}

char pop(void) {
    Node *p = top;
    char c = p->data;
    top = p->link;
    free(p);
    return c;
}

void enqueue(char c) {
    Node *p = createNode(c);
    if (!front)
        front = p;
    else
        rear->link = p;
    rear = p;
}

char dequeue(void) {
    Node *p = front;
    char c = p->data;
    front = p->link;
    if (!front)
        rear = NULL;
    free(p);
    return c;
}

int main(void) {
    char word[100];
    int i, palindrome = 1;
    printf("Enter a word: ");
    if (scanf("%99s", word) != 1)
        return 0;
    for (i = 0; word[i]; i++) {
        push(word[i]);
        enqueue(word[i]);
    }
    printf("Stack  Queue\n");
    while (top) { /* empties both, so every node is freed */
        char a = pop(), b = dequeue();
        printf("  %c      %c\n", a, b);
        if (a != b)
            palindrome = 0;
    }
    printf("%s is %sa palindrome\n", word, palindrome ? "" : "not ");
    return 0;
}
