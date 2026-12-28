#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[30];
} Job;

Job *queue;
int capacity = 4, front = 0, rear = 0; /* front is one place before the first job */

void resize(void) {
    Job *bigger = (Job *)malloc(2 * capacity * sizeof(Job));
    int size = capacity - 1;
    int start = (front + 1) % capacity;
    if (!bigger) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    if (start <= rear) {
        /* not wrapped: one block */
        memcpy(&bigger[1], &queue[start], size * sizeof(Job));
        printf("Resize (not wrapped): ");
    } else {
        /* wrapped: copy the end part first, then the beginning part */
        int first = capacity - start;
        memcpy(&bigger[1], &queue[start], first * sizeof(Job));
        memcpy(&bigger[1 + first], &queue[0], (rear + 1) * sizeof(Job));
        printf("Resize (wrapped): ");
    }
    printf("capacity %d -> %d\n", capacity, 2 * capacity);
    free(queue);
    queue = bigger;
    capacity *= 2;
    front = 0;
    rear = size;
}

void addJob(int id, const char *name) {
    if ((rear + 1) % capacity == front)
        resize();
    rear = (rear + 1) % capacity;
    queue[rear].id = id;
    strcpy(queue[rear].name, name);
    printf("Added job %d (%s)\n", id, name);
}

void processJob(void) {
    if (front == rear) {
        printf("Queue is empty\n");
        return;
    }
    front = (front + 1) % capacity;
    printf("Processed job %d (%s)\n", queue[front].id, queue[front].name);
}

void display(void) {
    int i;
    if (front == rear) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    for (i = (front + 1) % capacity; ; i = (i + 1) % capacity) {
        printf("[%d:%s] ", queue[i].id, queue[i].name);
        if (i == rear)
            break;
    }
    printf("\n");
}

/* true if slot i holds a waiting job */
int inUse(int i) {
    int offset = (i - front + capacity) % capacity;
    int size = (rear - front + capacity) % capacity;
    return offset >= 1 && offset <= size;
}

void showState(void) {
    int i;
    printf("front=%d rear=%d capacity=%d\nArray: ", front, rear, capacity);
    for (i = 0; i < capacity; i++) {
        if (inUse(i))
            printf("%d ", queue[i].id);
        else
            printf("- ");
    }
    printf("\n");
}

int main(void) {
    int choice, id;
    char name[30];
    queue = (Job *)malloc(capacity * sizeof(Job));
    if (!queue)
        return 1;
    do {
        printf("\n1.Add 2.Process 3.Display 4.Front/Rear/Capacity 0.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1:
            printf("Job id and name: ");
            if (scanf("%d %29s", &id, name) == 2) {
                addJob(id, name);
                showState();
            }
            break;
        case 2:
            processJob();
            showState();
            break;
        case 3:
            display();
            break;
        case 4:
            showState();
            break;
        case 0:
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 0);
    free(queue);
    return 0;
}
