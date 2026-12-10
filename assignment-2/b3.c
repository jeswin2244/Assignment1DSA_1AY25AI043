#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 12

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS + 1];
int numStacks;

void printState(void) {
    int i, j;
    printf("  top[]     : [");
    for (i = 0; i < numStacks; i++) {
        printf("%d%s", top[i], (i < numStacks - 1) ? ", " : "");
    }
    printf("]\n");

    printf("  boundary[]: [");
    for (i = 0; i <= numStacks; i++) {
        printf("%d%s", boundary[i], (i < numStacks) ? ", " : "");
    }
    printf("]\n");

    printf("  memory[]  : [");
    for (i = 0; i < MEMORY_SIZE; i++) {
        int occupied = 0;
        for (j = 0; j < numStacks; j++) {
            if (i > boundary[j] && i <= top[j]) {
                occupied = 1;
                break;
            }
        }
        if (occupied) {
            printf("%d", memory[i]);
        } else {
            printf("_");
        }
        if (i < MEMORY_SIZE - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void initStacks(int n) {
    int i;
    numStacks = n;
    boundary[0] = -1;
    top[0] = -1;
    for (i = 1; i < n; i++) {
        boundary[i] = (MEMORY_SIZE / n) * i - 1;
        top[i] = boundary[i];
    }
    boundary[n] = MEMORY_SIZE - 1;
    for (i = 0; i < MEMORY_SIZE; i++) {
        memory[i] = 0;
    }
    printf("Initialized %d stacks in memory[%d]:\n", n, MEMORY_SIZE);
    printState();
}

int stack_full(int i) {
    int j, k, s;

    for (j = i + 1; j < numStacks; j++) {
        if (top[j] < boundary[j + 1]) {
            printf("  [stack_full(%d)] Shifting stack(s) %d..%d right\n", i, i + 1, j);
            for (k = top[j]; k >= boundary[i + 1] + 1; k--) {
                memory[k + 1] = memory[k];
            }
            for (s = i + 1; s <= j; s++) {
                boundary[s]++;
                top[s]++;
            }
            return 1;
        }
    }

    for (j = i - 1; j >= 0; j--) {
        if (top[j] < boundary[j + 1]) {
            printf("  [stack_full(%d)] Shifting stack(s) %d..%d left\n", i, j + 1, i);
            for (k = boundary[j + 1] + 1; k <= top[i]; k++) {
                memory[k - 1] = memory[k];
            }
            for (s = j + 1; s <= i; s++) {
                boundary[s]--;
                top[s]--;
            }
            return 1;
        }
    }

    printf("  [stack_full(%d)] memory full\n", i);
    return 0;
}

void add(int i, int item) {
    if (i < 0 || i >= numStacks) {
        printf("Invalid stack index %d\n", i);
        return;
    }
    if (top[i] == boundary[i + 1]) {
        if (!stack_full(i)) {
            printf("Failed to push %d onto stack %d (memory full)\n", item, i);
            printState();
            return;
        }
    }
    memory[++top[i]] = item;
    printf("Pushed %d onto stack %d\n", item, i);
    printState();
}

void delete_item(int i) {
    int item;
    if (i < 0 || i >= numStacks) {
        printf("Invalid stack index %d\n", i);
        return;
    }
    if (top[i] == boundary[i]) {
        printf("Stack %d is empty\n", i);
        printState();
        return;
    }
    item = memory[top[i]--];
    printf("Popped %d from stack %d\n", item, i);
    printState();
}

int main(void) {
    int n, choice, s, item;

    printf("Enter number of stacks (1 to %d): ", MEMORY_SIZE);
    if (scanf("%d", &n) != 1 || n < 1 || n > MEMORY_SIZE) {
        printf("Invalid number of stacks.\n");
        return 1;
    }
    initStacks(n);
    printf("\nMenu: 1. Push (add)  2. Pop (delete)  3. Exit\n");

    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }
        if (choice == 1) {
            printf("Enter stack index (0..%d) and item: ", n - 1);
            scanf("%d %d", &s, &item);
            add(s, item);
        } else if (choice == 2) {
            printf("Enter stack index (0..%d): ", n - 1);
            scanf("%d", &s);
            delete_item(s);
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
