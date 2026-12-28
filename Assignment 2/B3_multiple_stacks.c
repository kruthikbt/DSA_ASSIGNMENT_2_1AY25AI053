#include <stdio.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 12

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS + 1];
int n;

void printState(void) {
    int i, s, used;
    printf("  top[]      : ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);
    printf("\n  boundary[] : ");
    for (i = 0; i <= n; i++)
        printf("%d ", boundary[i]);
    printf("\n  memory     : ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        used = 0;
        for (s = 0; s < n; s++)
            if (i > boundary[s] && i <= top[s])
                used = 1;
        if (used)
            printf("%d ", memory[i]);
        else
            printf("- ");
    }
    printf("\n");
}

/* makes one free cell for stack i; returns 0 if memory is full */
int stack_full(int i) {
    int j, k;

    /* look to the right */
    for (j = i + 1; j < n; j++)
        if (top[j] < boundary[j + 1])
            break;
    if (j < n) {
        for (k = top[j]; k > boundary[i + 1]; k--)
            memory[k + 1] = memory[k];
        for (k = i + 1; k <= j; k++) {
            top[k]++;
            boundary[k]++;
        }
        printf("  stack_full(%d): shifted stack(s) %d to %d right\n", i, i + 1, j);
        return 1;
    }

    /* look to the left */
    for (j = i - 1; j >= 0; j--)
        if (top[j] < boundary[j + 1])
            break;
    if (j >= 0) {
        for (k = boundary[j + 1] + 1; k <= top[i]; k++)
            memory[k - 1] = memory[k];
        for (k = j + 1; k <= i; k++) {
            top[k]--;
            boundary[k]--;
        }
        printf("  stack_full(%d): shifted stack(s) %d to %d left\n", i, j + 1, i);
        return 1;
    }
    return 0;
}

void add(int i, int item) {
    printf("\nadd(%d, %d)\n", i, item);
    if (top[i] == boundary[i + 1] && !stack_full(i))
        printf("  Error: memory full\n");
    else
        memory[++top[i]] = item;
    printState();
}

void delete(int i) {
    printf("\ndelete(%d)\n", i);
    if (top[i] == boundary[i])
        printf("  Error: stack %d is empty\n", i);
    else
        printf("  Deleted %d\n", memory[top[i]--]);
    printState();
}

int main(void) {
    int i, choice, s, item;
    printf("Enter number of stacks (1 to %d): ", MAX_STACKS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STACKS) {
        printf("Invalid number of stacks\n");
        return 0;
    }
    for (i = 0; i < n; i++)
        top[i] = boundary[i] = (MEMORY_SIZE / n) * i - 1;
    boundary[n] = MEMORY_SIZE - 1;
    printState();

    do {
        printf("\n1.Add 2.Delete 0.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        if (choice == 1 || choice == 2) {
            printf("Stack number: ");
            if (scanf("%d", &s) != 1 || s < 0 || s >= n) {
                printf("Invalid stack number\n");
                continue;
            }
            if (choice == 2) {
                delete(s);
            } else {
                printf("Item: ");
                if (scanf("%d", &item) == 1)
                    add(s, item);
            }
        }
    } while (choice != 0);
    return 0;
}
