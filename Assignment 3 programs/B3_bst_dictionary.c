#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node *newNode(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->key = x;
    p->left = p->right = NULL;
    return p;
}

Node *insert(Node *r, int x) {
    if (!r)
        return newNode(x);
    if (x < r->key)
        r->left = insert(r->left, x);
    else if (x > r->key)
        r->right = insert(r->right, x);
    else
        printf("Duplicate key %d rejected.\n", x);
    return r;
}

Node *searchRecursive(Node *r, int x) {
    if (!r || r->key == x)
        return r;
    return x < r->key ? searchRecursive(r->left, x)
                      : searchRecursive(r->right, x);
}

Node *searchIterative(Node *r, int x) {
    while (r && r->key != x)
        r = x < r->key ? r->left : r->right;
    return r;
}

Node *maximumNode(Node *r) {
    while (r && r->right)
        r = r->right;
    return r;
}

Node *minimumNode(Node *r) {
    while (r && r->left)
        r = r->left;
    return r;
}

Node *deleteKey(Node *r, int x, int *which) {
    if (!r)
        return NULL;
    if (x < r->key)
        r->left = deleteKey(r->left, x, which);
    else if (x > r->key)
        r->right = deleteKey(r->right, x, which);
    else {
        Node *t;
        if (!r->left && !r->right) {
            *which = 1;
            free(r);
            return NULL;
        }
        if (!r->left || !r->right) {
            *which = 2;
            t = r->left ? r->left : r->right;
            free(r);
            return t;
        }
        *which = 3;
        t = maximumNode(r->left);
        r->key = t->key;
        int tmp;
        r->left = deleteKey(r->left, t->key, &tmp);
    }
    return r;
}

void inorder(Node *r) {
    if (r) {
        inorder(r->left);
        printf("%d ", r->key);
        inorder(r->right);
    }
}

int height(Node *r) {
    if (!r)
        return 0;
    int a = height(r->left), b = height(r->right);
    return 1 + (a > b ? a : b);
}

int count(Node *r) {
    return r ? 1 + count(r->left) + count(r->right) : 0;
}

void display(Node *r, int space) {
    int i;
    if (!r)
        return;
    space += 5;
    display(r->right, space);
    printf("\n");
    for (i = 5; i < space; i++)
        printf(" ");
    printf("%d\n", r->key);
    display(r->left, space);
}

void freeTree(Node *r) {
    if (r) {
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }
}

int main(void) {
    Node *r = NULL, *p;
    int ch, x, kind;
    do {
        printf(
            "\n1.Insert 2.Recursive search 3.Iterative search 4.Delete 5.Inorder 6.Min/Max 7.Height/Count 8.Display tree 0.Exit\nChoice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1:
            printf("Key: ");
            scanf("%d", &x);
            r = insert(r, x);
            break;
        case 2:
        case 3:
            printf("Search key: ");
            scanf("%d", &x);
            p = ch == 2 ? searchRecursive(r, x) : searchIterative(r, x);
            printf(p ? "Found\n" : "Not found\n");
            break;
        case 4:
            printf("Delete key: ");
            scanf("%d", &x);
            kind = 0;
            r = deleteKey(r, x, &kind);
            if (kind)
                printf("Deleted (case %d: %s).\n", kind,
                       kind == 1   ? "leaf"
                       : kind == 2 ? "one child"
                                   : "two children");
            else
                printf("Key not found.\n");
            break;
        case 5:
            printf("Inorder: ");
            inorder(r);
            printf("\n");
            break;
        case 6:
            p = minimumNode(r);
            if (!p)
                printf("Tree empty.\n");
            else
                printf("Minimum=%d Maximum=%d\n", p->key, maximumNode(r)->key);
            break;
        case 7:
            printf("Height=%d Nodes=%d\n", height(r), count(r));
            break;
        case 8:
            display(r, 0);
            break;
        }
    } while (ch != 0);
    freeTree(r);
    return 0;
}
