#include <stdio.h>
#include <stdlib.h>

typedef struct node *list_pointer;
struct node {
    int data;
    list_pointer link;
};

list_pointer createNode(int x) {
    list_pointer p = (list_pointer)malloc(sizeof(struct node));
    if (!p) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    p->data = x;
    p->link = NULL;
    return p;
}

list_pointer search(list_pointer head, int key) {
    while (head && head->data != key)
        head = head->link;
    return head;
}

void insertFront(list_pointer *ptr, int x) {
    list_pointer p = createNode(x);
    p->link = *ptr;
    *ptr = p;
}

void concatenate(list_pointer *first, list_pointer second) {
    list_pointer p = *first;
    if (!p) {
        *first = second;
        return;
    }
    while (p->link)
        p = p->link;
    p->link = second;
}

void insertEnd(list_pointer *ptr, int x) {
    concatenate(ptr, createNode(x));
}

void insertAfter(list_pointer head, int key, int x) {
    list_pointer p = search(head, key), q;
    if (!p) {
        printf("Key %d not found\n", key);
        return;
    }
    q = createNode(x);
    q->link = p->link;
    p->link = q;
}

void deleteKey(list_pointer *ptr, int key) {
    list_pointer trail = NULL, p = *ptr;
    while (p && p->data != key) {
        trail = p;
        p = p->link;
    }
    if (!p) {
        printf("Key %d not found\n", key);
        return;
    }
    if (trail)
        trail->link = p->link; /* middle or last node */
    else
        *ptr = p->link;        /* first node */
    printf("Deleted %d\n", p->data);
    free(p);
}

int length(list_pointer head) {
    int n = 0;
    for (; head; head = head->link)
        n++;
    return n;
}

list_pointer invert(list_pointer lead) {
    list_pointer middle = NULL, trail;
    while (lead) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    return middle;
}

void display(list_pointer head) {
    printf("Chain: ");
    for (; head; head = head->link)
        printf("%d -> ", head->data);
    printf("NULL\n");
}

int main(void) {
    list_pointer head = NULL, second, p;
    int choice, x, key, count;
    printf("1.Insert front 2.Insert end 3.Insert after 4.Delete\n");
    printf("5.Search 6.Display 7.Length 8.Invert 9.Concatenate 0.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1:
        case 2:
            printf("Value: ");
            if (scanf("%d", &x) == 1) {
                if (choice == 1)
                    insertFront(&head, x);
                else
                    insertEnd(&head, x);
                display(head);
            }
            break;
        case 3:
            printf("Key and new value: ");
            if (scanf("%d %d", &key, &x) == 2) {
                insertAfter(head, key, x);
                display(head);
            }
            break;
        case 4:
            printf("Key to delete: ");
            if (scanf("%d", &key) == 1) {
                deleteKey(&head, key);
                display(head);
            }
            break;
        case 5:
            printf("Key to search: ");
            if (scanf("%d", &key) == 1)
                printf(search(head, key) ? "Found\n" : "Not found\n");
            break;
        case 6:
            display(head);
            break;
        case 7:
            printf("Length: %d\n", length(head));
            break;
        case 8:
            head = invert(head);
            display(head);
            break;
        case 9:
            second = NULL;
            printf("Number of nodes in second chain, then values: ");
            if (scanf("%d", &count) == 1)
                while (count-- > 0 && scanf("%d", &x) == 1)
                    insertEnd(&second, x);
            concatenate(&head, second);
            display(head);
            break;
        case 0:
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 0);

    while (head) {
        p = head;
        head = head->link;
        free(p);
    }
    return 0;
}
