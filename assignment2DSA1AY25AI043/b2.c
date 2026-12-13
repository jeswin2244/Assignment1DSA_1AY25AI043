#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} PrintJob;

typedef struct {
    PrintJob *arr;
    int front;
    int rear;
    int capacity;
} CircularQueue;

void initQueue(CircularQueue *q, int cap) {
    int i;
    q->arr = (PrintJob *)malloc(cap * sizeof(PrintJob));
    if (q->arr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    q->front = 0;
    q->rear = 0;
    q->capacity = cap;
    for (i = 0; i < cap; i++) {
        q->arr[i].id = -1;
        strcpy(q->arr[i].name, "-");
    }
}

int isEmpty(CircularQueue *q) {
    return q->front == q->rear;
}

int isFull(CircularQueue *q) {
    return (q->rear + 1) % q->capacity == q->front;
}

void resizeQueue(CircularQueue *q) {
    int oldCap = q->capacity;
    int newCap = oldCap * 2;
    PrintJob *newArr = (PrintJob *)malloc(newCap * sizeof(PrintJob));
    int start, i, j = 0;

    if (newArr == NULL) {
        printf("Memory allocation failed during resize\n");
        free(q->arr);
        exit(1);
    }
    for (i = 0; i < newCap; i++) {
        newArr[i].id = -1;
        strcpy(newArr[i].name, "-");
    }

    start = (q->front + 1) % oldCap;
    if (start <= q->rear) {
        printf("  [Resize: not wrapped] capacity %d -> %d\n", oldCap, newCap);
        for (i = start; i <= q->rear; i++) {
            newArr[j++] = q->arr[i];
        }
    } else {
        printf("  [Resize: wrapped around] capacity %d -> %d\n", oldCap, newCap);
        for (i = start; i < oldCap; i++) {
            newArr[j++] = q->arr[i];
        }
        for (i = 0; i <= q->rear; i++) {
            newArr[j++] = q->arr[i];
        }
    }

    free(q->arr);
    q->arr = newArr;
    q->capacity = newCap;
    q->front = newCap - 1;
    q->rear = j - 1;
}

void printArrayState(CircularQueue *q) {
    int i;
    printf("  front=%d, rear=%d, capacity=%d, array=[", q->front, q->rear, q->capacity);
    for (i = 0; i < q->capacity; i++) {
        if (q->arr[i].id == -1) {
            printf("_");
        } else {
            printf("J%d(%s)", q->arr[i].id, q->arr[i].name);
        }
        if (i < q->capacity - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void addJob(CircularQueue *q, int id, const char *name) {
    if (isFull(q)) {
        resizeQueue(q);
    }
    q->rear = (q->rear + 1) % q->capacity;
    q->arr[q->rear].id = id;
    strncpy(q->arr[q->rear].name, name, sizeof(q->arr[q->rear].name) - 1);
    q->arr[q->rear].name[sizeof(q->arr[q->rear].name) - 1] = '\0';
    printf("Added Job %d (%s)\n", id, q->arr[q->rear].name);
    printArrayState(q);
}

void processJob(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty. No job to process.\n");
        return;
    }
    q->front = (q->front + 1) % q->capacity;
    PrintJob job = q->arr[q->front];
    q->arr[q->front].id = -1;
    strcpy(q->arr[q->front].name, "-");
    printf("Processed Job %d (%s)\n", job.id, job.name);
    printArrayState(q);
}

void displayQueue(CircularQueue *q) {
    int i;
    if (isEmpty(q)) {
        printf("Print Queue is empty.\n");
        return;
    }
    printf("Print Queue (front to rear): ");
    i = (q->front + 1) % q->capacity;
    while (1) {
        printf("[ID:%d, Name:%s]", q->arr[i].id, q->arr[i].name);
        if (i == q->rear) {
            break;
        }
        printf(" -> ");
        i = (i + 1) % q->capacity;
    }
    printf("\n");
}

void showStatus(CircularQueue *q) {
    printf("Front: %d | Rear: %d | Capacity: %d\n", q->front, q->rear, q->capacity);
}

int main(void) {
    CircularQueue q;
    int choice, id;
    char name[50];

    initQueue(&q, 4);
    printf("Print Spooler Initialized (capacity = 4)\n");
    printf("\n--- Print Spooler Menu ---\n");
    printf("1. Add job\n");
    printf("2. Process job\n");
    printf("3. Display queue\n");
    printf("4. Show front, rear and capacity\n");
    printf("5. Exit\n");

    while (1) {
        printf("\nEnter choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter job ID and name: ");
                scanf("%d %49s", &id, name);
                addJob(&q, id, name);
                break;
            case 2:
                processJob(&q);
                break;
            case 3:
                displayQueue(&q);
                break;
            case 4:
                showStatus(&q);
                break;
            case 5:
                free(q.arr);
                printf("Exiting Print Spooler.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    free(q.arr);
    return 0;
}
