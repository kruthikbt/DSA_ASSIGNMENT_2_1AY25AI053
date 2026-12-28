#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

Node *newNode(char c) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->data = c;
    p->left = p->right = NULL;
    return p;
}

/* Input is a compact level-order string; # represents a missing child. */
Node *buildTree(const char *s) {
    Node *root, *q[1000];
    int front = 0, rear = 0, i = 0, n = (int)strlen(s);
    if (n == 0 || s[0] == '#')
        return NULL;
    root = newNode(s[i++]);
    q[rear++] = root;
    while (front < rear && i < n) {
        Node *cur = q[front++];
        if (i < n && s[i] != '#') {
            cur->left = newNode(s[i]);
            q[rear++] = cur->left;
        }
        i++;
        if (i < n && s[i] != '#') {
            cur->right = newNode(s[i]);
            q[rear++] = cur->right;
        }
        i++;
    }
    return root;
}

void preorder(Node *r) {
    if (r) {
        printf("%c ", r->data);
        preorder(r->left);
        preorder(r->right);
    }
}

void inorder(Node *r) {
    if (r) {
        inorder(r->left);
        printf("%c ", r->data);
        inorder(r->right);
    }
}

void postorder(Node *r) {
    if (r) {
        postorder(r->left);
        postorder(r->right);
        printf("%c ", r->data);
    }
}

void iterativeInorder(Node *root) {
    Node *st[1000];
    int top = -1;
    Node *cur = root;
    while (cur || top >= 0) {
        while (cur) {
            st[++top] = cur;
            cur = cur->left;
        }
        cur = st[top--];
        printf("%c ", cur->data);
        cur = cur->right;
    }
}

void levelOrder(Node *root) {
    Node *q[1000];
    int f = 0, r = 0;
    if (!root)
        return;
    q[r++] = root;
    while (f < r) {
        Node *p = q[f++];
        printf("%c ", p->data);
        if (p->left)
            q[r++] = p->left;
        if (p->right)
            q[r++] = p->right;
    }
}

int countNodes(Node *r) {
    return r ? 1 + countNodes(r->left) + countNodes(r->right) : 0;
}

int countLeaves(Node *r) {
    return !r ? 0
           : (!r->left && !r->right)
               ? 1
               : countLeaves(r->left) + countLeaves(r->right);
}

int countDegree2(Node *r) {
    return r ? ((!r->left || !r->right) ? 0 : 1) + countDegree2(r->left) +
                   countDegree2(r->right)
             : 0;
}

int height(Node *r) {
    if (!r)
        return 0;
    int a = height(r->left), b = height(r->right);
    return 1 + (a > b ? a : b);
}

int isFull(Node *r) {
    return !r || ((!r->left && !r->right) ||
                  (r->left && r->right && isFull(r->left) && isFull(r->right)));
}

void freeTree(Node *r) {
    if (r) {
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }
}

int main(void) {
    char s[1000];
    printf("Enter compact level-order string (# for NULL): ");
    if (scanf("%999s", s) != 1)
        return 0;
    Node *root = buildTree(s);
    int n = countNodes(root), h = height(root), leaves = countLeaves(root),
        d2 = countDegree2(root);
    printf("\nPreorder: ");
    preorder(root);
    printf("\nInorder: ");
    inorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\nIterative inorder: ");
    iterativeInorder(root);
    printf("\nLevel order: ");
    levelOrder(root);
    printf("\n\nNodes=%d  Leaves=%d  Degree-2 nodes=%d  Height=%d\n", n, leaves,
           d2, h);
    printf("Check n0 = n2 + 1: %s\n", leaves == d2 + 1 ? "TRUE" : "FALSE");
    printf("Maximum nodes for height %d = %.0f\n", h, pow(2, h) - 1);
    printf("Tree is full: %s\n", isFull(root) ? "YES" : "NO");
    freeTree(root);
    return 0;
}
