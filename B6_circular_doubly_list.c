#include <stdio.h>
#include <stdlib.h>

typedef struct node *node_pointer;
struct node {
    node_pointer llink;
    int item;
    node_pointer rlink;
};

node_pointer head;

node_pointer createNode(int item) {
    node_pointer p = (node_pointer)malloc(sizeof(struct node));
    if (!p) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    p->item = item;
    p->llink = p->rlink = p; /* points to itself both ways */
    return p;
}

/* insert newnode to the right of node */
void dinsert(node_pointer node, node_pointer newnode) {
    newnode->llink = node;
    newnode->rlink = node->rlink;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

/* node is the head node, deleted is the node to remove */
void ddelete(node_pointer node, node_pointer deleted) {
    if (node == deleted) {
        printf("Deletion of head node not permitted\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}

node_pointer find(int item) {
    node_pointer p;
    for (p = head->rlink; p != head; p = p->rlink)
        if (p->item == item)
            return p;
    return NULL;
}

void display(void) {
    node_pointer p;
    if (head->rlink == head) {
        printf("List is empty (head points to itself both ways)\n");
        return;
    }
    printf("Forward : ");
    for (p = head->rlink; p != head; p = p->rlink)
        printf("%d ", p->item);
    printf("\nBackward: ");
    for (p = head->llink; p != head; p = p->llink)
        printf("%d ", p->item);
    printf("\n");
}

void verify(void) {
    node_pointer p = head;
    do {
        if (p != p->llink->rlink || p != p->rlink->llink) {
            printf("verify: FAILED\n");
            return;
        }
        p = p->rlink;
    } while (p != head);
    printf("verify: all links are correct\n");
}

int main(void) {
    int choice, x, key;
    node_pointer p;
    head = createNode(0);
    printf("1.Insert at end 2.Insert after 3.Delete 4.Delete head\n");
    printf("5.Delete all 6.Display 0.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1:
            printf("Value: ");
            if (scanf("%d", &x) == 1)
                dinsert(head->llink, createNode(x));
            break;
        case 2:
            printf("Key and new value: ");
            if (scanf("%d %d", &key, &x) == 2) {
                p = find(key);
                if (p)
                    dinsert(p, createNode(x));
                else
                    printf("Key not found\n");
            }
            break;
        case 3:
            printf("Value to delete: ");
            if (scanf("%d", &x) == 1) {
                p = find(x);
                if (p)
                    ddelete(head, p);
                else
                    printf("Value not found\n");
            }
            break;
        case 4:
            ddelete(head, head);
            break;
        case 5:
            while (head->rlink != head)
                ddelete(head, head->rlink);
            break;
        case 6:
            break;
        case 0:
            break;
        default:
            printf("Invalid choice\n");
        }
        if (choice >= 1 && choice <= 6) {
            display();
            verify();
        }
    } while (choice != 0);

    while (head->rlink != head)
        ddelete(head, head->rlink);
    free(head);
    return 0;
}
