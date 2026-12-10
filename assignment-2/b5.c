#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;

typedef struct matrixNode *matrixPointer;

typedef struct {
    int row;
    int col;
    int value;
} entryNode;

typedef struct matrixNode {
    matrixPointer down;
    matrixPointer right;
    tagfield tag;
    union {
        matrixPointer next;
        entryNode entry;
    } u;
} matrixNode;

matrixPointer hdnode[MAX_SIZE];

matrixPointer newNode(int *allocCount) {
    matrixPointer temp = (matrixPointer)malloc(sizeof(matrixNode));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    (*allocCount)++;
    return temp;
}

matrixPointer readMatrix(int *allocCount) {
    int numRows, numCols, numTerms, numHeads;
    int row, col, value, currentRow, i;
    matrixPointer temp, last, node;

    printf("Enter rows, cols, terms: ");
    if (scanf("%d %d %d", &numRows, &numCols, &numTerms) != 3) {
        return NULL;
    }

    numHeads = (numCols > numRows) ? numCols : numRows;
    node = newNode(allocCount);
    node->tag = entry;
    node->u.entry.row = numRows;
    node->u.entry.col = numCols;
    node->u.entry.value = numTerms;

    if (!numHeads) {
        node->right = node;
        return node;
    }

    for (i = 0; i < numHeads; i++) {
        temp = newNode(allocCount);
        hdnode[i] = temp;
        hdnode[i]->tag = head;
        hdnode[i]->right = temp;
        hdnode[i]->down = temp;
        hdnode[i]->u.next = temp;
    }

    currentRow = 0;
    last = hdnode[0];

    printf("Enter %d triples (row col value) in row-major order:\n", numTerms);
    for (i = 0; i < numTerms; i++) {
        scanf("%d %d %d", &row, &col, &value);
        if (row > currentRow) {
            last->right = hdnode[currentRow];
            currentRow = row;
            last = hdnode[row];
        }
        temp = newNode(allocCount);
        temp->tag = entry;
        temp->u.entry.row = row;
        temp->u.entry.col = col;
        temp->u.entry.value = value;
        last->right = temp;
        last = temp;
        hdnode[col]->u.next->down = temp;
        hdnode[col]->u.next = temp;
    }

    last->right = hdnode[currentRow];
    for (i = 0; i < numCols; i++) {
        hdnode[i]->u.next->down = hdnode[i];
    }
    for (i = 0; i < numHeads - 1; i++) {
        hdnode[i]->u.next = hdnode[i + 1];
    }
    hdnode[numHeads - 1]->u.next = node;
    node->right = hdnode[0];

    return node;
}

void printFullMatrix(matrixPointer node) {
    int numRows = node->u.entry.row;
    int numCols = node->u.entry.col;
    int r, c;
    matrixPointer currHead = node->right;
    matrixPointer curr;

    printf("\nMatrix (%d x %d):\n", numRows, numCols);
    for (r = 0; r < numRows; r++) {
        curr = currHead->right;
        for (c = 0; c < numCols; c++) {
            if (curr != currHead && curr->u.entry.col == c) {
                printf("%5d", curr->u.entry.value);
                curr = curr->right;
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
        currHead = currHead->u.next;
    }
}

void printColumnSums(matrixPointer node) {
    int numCols = node->u.entry.col;
    int c;
    matrixPointer currHead = node->right;
    matrixPointer curr;

    printf("\nColumn Sums (walking column lists):\n");
    for (c = 0; c < numCols; c++) {
        int sum = 0;
        for (curr = currHead->down; curr != currHead; curr = curr->down) {
            sum += curr->u.entry.value;
        }
        printf("  Column %d sum = %d\n", c, sum);
        currHead = currHead->u.next;
    }
}

void eraseMatrix(matrixPointer *node) {
    matrixPointer x, y, headPtr;
    int numHeads, i;

    if (*node == NULL) {
        return;
    }
    headPtr = (*node)->right;
    numHeads = ((*node)->u.entry.row > (*node)->u.entry.col)
                   ? (*node)->u.entry.row
                   : (*node)->u.entry.col;

    for (i = 0; i < numHeads; i++) {
        y = headPtr->right;
        while (y != headPtr) {
            x = y;
            y = y->right;
            free(x);
        }
        x = headPtr;
        headPtr = headPtr->u.next;
        free(x);
    }
    free(*node);
    *node = NULL;
}

int main(void) {
    int t, k;
    printf("Enter number of sparse matrices to test: ");
    if (scanf("%d", &t) != 1) {
        return 1;
    }

    for (k = 1; k <= t; k++) {
        int allocCount = 0;
        int rows, cols, terms, expected;
        matrixPointer mat;

        printf("\n=== Test Matrix %d ===\n", k);
        mat = readMatrix(&allocCount);
        if (mat == NULL) {
            break;
        }
        rows = mat->u.entry.row;
        cols = mat->u.entry.col;
        terms = mat->u.entry.value;
        expected = ((rows > cols) ? rows : cols) + terms + 1;

        printFullMatrix(mat);
        printf("\nNodes allocated: %d\n", allocCount);
        printf("Expected (max(rows, cols) + terms + 1): %d -> %s\n",
               expected, (allocCount == expected) ? "MATCH" : "MISMATCH");

        printColumnSums(mat);
        eraseMatrix(&mat);
    }

    return 0;
}
