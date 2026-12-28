#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TNode {
    char data;
    struct TNode *left, *right;
    int left_thread, right_thread;
} TNode;

TNode *head;

TNode *newNode(char c) {
    TNode *p = (TNode *)malloc(sizeof(TNode));
    p->data = c;
    p->left = p->right = NULL;
    p->left_thread = p->right_thread = 1;
    return p;
}

/* Build an ordinary tree from compact level-order input. */
TNode *buildOrdinary(const char *s) {
    TNode *q[1000], *root;
    int f = 0, r = 0, i = 0, n = (int)strlen(s);
    if (!n || s[0] == '#')
        return NULL;
    root = newNode(s[i++]);
    q[r++] = root;
    while (f < r && i < n) {
        TNode *p = q[f++];
        if (i < n && s[i] != '#') {
            p->left = newNode(s[i]);
            q[r++] = p->left;
        }
        i++;
        if (i < n && s[i] != '#') {
            p->right = newNode(s[i]);
            q[r++] = p->right;
        }
        i++;
    }
    return root;
}

void makeThreads(TNode *p, TNode **prev) {
    if (!p)
        return;
    makeThreads(p->left, prev);
    if (!p->left) {
        p->left = *prev;
        p->left_thread = 1;
    } else
        p->left_thread = 0;
    /* Mark a real right child before recursion; otherwise it is a thread. */
    if (p->right)
        p->right_thread = 0;
    else
        p->right_thread = 1;
    if (*prev && (*prev)->right_thread) {
        (*prev)->right = p;
        (*prev)->right_thread = 1;
    }
    *prev = p;
    if (!p->right_thread)
        makeThreads(p->right, prev);
}

void createThreaded(TNode *root) {
    head = newNode('\0');
    head->left = root;
    head->left_thread = 0;
    head->right = head;
    head->right_thread = 1;
    if (!root) {
        head->left = head;
        head->left_thread = 1;
        return;
    }
    TNode *prev = head;
    makeThreads(root, &prev);
    prev->right = head;
    prev->right_thread = 1;
    /* The first node's predecessor thread points to head. */
}

TNode *insucc(TNode *p) {
    TNode *q = p->right;
    if (p->right_thread)
        return q;
    while (!q->left_thread)
        q = q->left;
    return q;
}

void tinorder(void) {
    TNode *p = head->left;
    if (head->left_thread) {
        printf("(empty)\n");
        return;
    }
    while (!p->left_thread)
        p = p->left;
    while (p != head) {
        printf("%c ", p->data);
        p = insucc(p);
    }
    printf("\n");
}

void printLinks(TNode *p) {
    if (!p || p == head)
        return;
    printf("%c: left=%c (%s), right=%c (%s)\n", p->data,
           p->left == head ? 'H' : p->left->data,
           p->left_thread ? "thread" : "child",
           p->right == head ? 'H' : p->right->data,
           p->right_thread ? "thread" : "child");
    if (!p->left_thread)
        printLinks(p->left);
    if (!p->right_thread)
        printLinks(p->right);
}

TNode *findNode(TNode *p, char c) {
    if (!p || p == head)
        return NULL;
    if (p->data == c)
        return p;
    TNode *t = NULL;
    if (!p->left_thread)
        t = findNode(p->left, c);
    if (t)
        return t;
    if (!p->right_thread)
        t = findNode(p->right, c);
    return t;
}

/* Insert child as parent's right child while preserving inorder threads.
   If a right subtree exists, it becomes the new child's right subtree. */
void insert_right(TNode *parent, TNode *child) {
    if (!parent || !child)
        return;
    if (parent->right_thread) {
        child->right = parent->right;
        child->right_thread = 1;
    } else {
        child->right = parent->right;
        child->right_thread = 0;
        TNode *leftmost = child->right;
        while (!leftmost->left_thread)
            leftmost = leftmost->left;
        leftmost->left = child;
    }
    child->left = parent;
    child->left_thread = 1;
    parent->right = child;
    parent->right_thread = 0;
}

int countOrdinaryNulls(TNode *p) {
    if (!p)
        return 0;
    /* This function is used before threading only; here threads are not NULL. */
    return (p->left == NULL) + (p->right == NULL) +
           countOrdinaryNulls(p->left) + countOrdinaryNulls(p->right);
}

void freeThreaded(TNode *p) {
    if (!p || p == head)
        return;
    TNode *l = p->left_thread ? NULL : p->left,
          *r = p->right_thread ? NULL : p->right;
    freeThreaded(l);
    freeThreaded(r);
    free(p);
}

int main(void) {
    char s[1000], parentChar, childChar;
    TNode *root, *p, *c;
    printf("Enter compact level-order tree (# for NULL): ");
    if (scanf("%999s", s) != 1)
        return 0;
    root = buildOrdinary(s);
    /* Count original NULL links before converting. */
    {
        int nulls = 0;
        TNode *q[1000];
        int f = 0, r = 0;
        if (root) {
            q[r++] = root;
            while (f < r) {
                TNode *x = q[f++];
                if (x->left)
                    q[r++] = x->left;
                else
                    nulls++;
                if (x->right)
                    q[r++] = x->right;
                else
                    nulls++;
            }
        }
        printf("NULL links before threading = %d\n", nulls);
    }
    createThreaded(root);
    printf("Threaded inorder: ");
    tinorder();
    printf("Links (H means head node):\n");
    printLinks(root);
    printf(
        "Optional insert_right: enter parent and child characters (or - - to skip): ");
    scanf(" %c %c", &parentChar, &childChar);
    if (parentChar != '-' && childChar != '-') {
        p = findNode(root, parentChar);
        if (!p)
            printf("Parent not found.\n");
        else {
            c = newNode(childChar);
            insert_right(p, c);
            printf("After insertion, inorder: ");
            tinorder();
            printLinks(root);
        }
    }
    freeThreaded(root);
    free(head);
    return 0;
}
