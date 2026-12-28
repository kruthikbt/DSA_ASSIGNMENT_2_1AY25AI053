#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

int findChar(const char *s, char c) {
    int i;
    for (i = 0; s[i]; i++)
        if (s[i] == c)
            return i;
    return -1;
}

Node *build(const char *pre, const char *in, int *pi, int l, int r, int *ok) {
    if (l > r || !*ok)
        return NULL;
    char c = pre[(*pi)++];
    int k = findChar(in, c);
    if (k < l || k > r) {
        *ok = 0;
        return NULL;
    }
    Node *p = (Node *)malloc(sizeof(Node));
    p->data = c;
    p->left = build(pre, in, pi, l, k - 1, ok);
    p->right = build(pre, in, pi, k + 1, r, ok);
    return p;
}

void preOrder(Node *r) {
    if (r) {
        printf("%c ", r->data);
        preOrder(r->left);
        preOrder(r->right);
    }
}

void inOrder(Node *r) {
    if (r) {
        inOrder(r->left);
        printf("%c ", r->data);
        inOrder(r->right);
    }
}

void postOrder(Node *r) {
    if (r) {
        postOrder(r->left);
        postOrder(r->right);
        printf("%c ", r->data);
    }
}

void arrayPrint(Node *r, char a[], int i, int cap) {
    if (!r || i >= cap)
        return;
    a[i] = r->data;
    arrayPrint(r->left, a, 2 * i, cap);
    arrayPrint(r->right, a, 2 * i + 1, cap);
}

void freeTree(Node *r) {
    if (r) {
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }
}

int main(void) {
    char pre[100], in[100], checkPre[100] = "", checkIn[100] = "";
    int i = 0, j = 0, pi = 0, ok = 1, n;
    printf("Enter preorder: ");
    scanf("%99s", pre);
    printf("Enter inorder: ");
    scanf("%99s", in);
    if (strlen(pre) != strlen(in)) {
        printf("Error: lengths differ.\n");
        return 0;
    }
    n = (int)strlen(pre);
    for (i = 0; i < n; i++) {
        if (findChar(pre, pre[i]) < 0 || findChar(in, pre[i]) < 0) {
            ok = 0;
            break;
        }
        for (j = i + 1; j < n; j++)
            if (pre[i] == pre[j])
                ok = 0;
    }
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (in[i] == in[j])
                ok = 0;
    if (!ok) {
        printf("Error: sequences must contain the same distinct characters.\n");
        return 0;
    }
    Node *root = build(pre, in, &pi, 0, n - 1, &ok);
    if (!ok || pi != n) {
        printf("Error: inconsistent traversal sequences.\n");
        freeTree(root);
        return 0;
    }
    printf("Postorder: ");
    postOrder(root);
    printf("\nVerified preorder: ");
    preOrder(root);
    printf("\nVerified inorder: ");
    inOrder(root);
    printf("\n");
    /* Array representation: index 1 is root. */
    {
        int cap = 1;
        while (cap < (1 << (n < 15 ? n : 15)))
            cap *= 2;
        if (cap < 2)
            cap = 2;
        char *a = (char *)calloc(cap, sizeof(char));
        arrayPrint(root, a, 1, cap);
        printf("Array representation (index: value):\n");
        for (i = 1; i < cap; i++)
            if (a[i])
                printf("%d: %c\n", i, a[i]);
        printf("Enter an array index to inspect: ");
        {
            int x;
            scanf("%d", &x);
            printf("Parent: ");
            if (x > 1 && x / 2 < cap && a[x / 2])
                printf("%c\n", a[x / 2]);
            else
                printf("NULL\n");
            printf("Left child: ");
            if (2 * x < cap && a[2 * x])
                printf("%c\n", a[2 * x]);
            else
                printf("NULL\n");
            printf("Right child: ");
            if (2 * x + 1 < cap && a[2 * x + 1])
                printf("%c\n", a[2 * x + 1]);
            else
                printf("NULL\n");
        }
        {
            int used = 0;
            for (i = 1; i < cap; i++)
                if (a[i])
                    used++;
            printf("Allocated cells=%d, occupied=%d, wasted=%d\n", cap - 1,
                   used, (cap - 1) - used);
        }
        free(a);
    }
    freeTree(root);
    return 0;
}
