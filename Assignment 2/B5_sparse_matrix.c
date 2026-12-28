#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;
typedef struct matrix_node *matrix_pointer;

struct entry_node {
    int row, col, value;
};

struct matrix_node {
    matrix_pointer down, right;
    tagfield tag;
    union {
        matrix_pointer next;
        struct entry_node entry;
    } u;
};

matrix_pointer hdnode[MAX_SIZE];
int allocated = 0;

matrix_pointer new_node(void) {
    matrix_pointer p = (matrix_pointer)malloc(sizeof(struct matrix_node));
    if (!p) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    allocated++;
    return p;
}

matrix_pointer mread(void) {
    int rows, cols, terms, heads, i;
    int row, col, value, current_row = 0, last_row = -1, last_col = -1;
    matrix_pointer node, temp, last;

    printf("Enter rows cols terms: ");
    if (scanf("%d %d %d", &rows, &cols, &terms) != 3 ||
        rows < 1 || cols < 1 || rows > MAX_SIZE || cols > MAX_SIZE ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid size\n");
        exit(1);
    }
    heads = rows > cols ? rows : cols;

    node = new_node(); /* header of the whole matrix */
    node->tag = entry;
    node->u.entry.row = rows;
    node->u.entry.col = cols;
    node->u.entry.value = terms;

    for (i = 0; i < heads; i++) {
        temp = new_node();
        hdnode[i] = temp;
        temp->tag = head;
        temp->right = temp;  /* empty circular row list */
        temp->u.next = temp; /* last node of the column so far */
    }

    last = hdnode[0];
    printf("Enter %d triples (row col value) in row-major order:\n", terms);
    for (i = 0; i < terms; i++) {
        if (scanf("%d %d %d", &row, &col, &value) != 3 ||
            row < 0 || row >= rows || col < 0 || col >= cols || value == 0 ||
            row < last_row || (row == last_row && col <= last_col)) {
            printf("Invalid triple\n");
            exit(1);
        }
        last_row = row;
        last_col = col;
        if (row > current_row) {
            last->right = hdnode[current_row]; /* close the row */
            current_row = row;
            last = hdnode[row];
        }
        temp = new_node();
        temp->tag = entry;
        temp->u.entry.row = row;
        temp->u.entry.col = col;
        temp->u.entry.value = value;
        last->right = temp;
        last = temp;
        hdnode[col]->u.next->down = temp;
        hdnode[col]->u.next = temp;
    }
    last->right = hdnode[current_row];

    for (i = 0; i < cols; i++)
        hdnode[i]->u.next->down = hdnode[i]; /* close the columns */
    for (i = cols; i < heads; i++)
        hdnode[i]->down = hdnode[i];

    for (i = 0; i < heads - 1; i++)
        hdnode[i]->u.next = hdnode[i + 1];
    hdnode[heads - 1]->u.next = node;
    node->right = hdnode[0];
    node->down = node;
    return node;
}

void mwrite(matrix_pointer node) {
    int i, j;
    matrix_pointer row_head = node->right, p;
    printf("\nMatrix:\n");
    for (i = 0; i < node->u.entry.row; i++) {
        p = row_head->right;
        for (j = 0; j < node->u.entry.col; j++) {
            if (p != row_head && p->u.entry.col == j) {
                printf("%5d", p->u.entry.value);
                p = p->right;
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
        row_head = row_head->u.next;
    }
}

void column_sums(matrix_pointer node) {
    int j, sum;
    matrix_pointer col_head = node->right, p;
    printf("\n");
    for (j = 0; j < node->u.entry.col; j++) {
        sum = 0;
        for (p = col_head->down; p != col_head; p = p->down)
            sum += p->u.entry.value;
        printf("Sum of column %d = %d\n", j, sum);
        col_head = col_head->u.next;
    }
}

void erase(matrix_pointer node) {
    int rows = node->u.entry.row, cols = node->u.entry.col;
    int heads = rows > cols ? rows : cols, i;
    matrix_pointer p, q;
    for (i = 0; i < rows; i++) {
        p = hdnode[i]->right;
        while (p != hdnode[i]) {
            q = p;
            p = p->right;
            free(q);
        }
    }
    for (i = 0; i < heads; i++)
        free(hdnode[i]);
    free(node);
}

int main(void) {
    matrix_pointer node = mread();
    int rows = node->u.entry.row, cols = node->u.entry.col;
    int expected = (rows > cols ? rows : cols) + node->u.entry.value + 1;
    mwrite(node);
    printf("\nNodes allocated = %d, max(rows, cols) + terms + 1 = %d: %s\n",
           allocated, expected, allocated == expected ? "OK" : "MISMATCH");
    column_sums(node);
    erase(node);
    return 0;
}
