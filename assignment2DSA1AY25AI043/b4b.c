#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cnode *cnode_ptr;
typedef struct cnode {
    char ch;
    cnode_ptr link;
} cnode;

typedef struct {
    cnode_ptr top;
} LinkedStack;

typedef struct {
    cnode_ptr front;
    cnode_ptr rear;
} LinkedQueue;

void initStack(LinkedStack *s) {
    s->top = NULL;
}

void push(LinkedStack *s, char ch) {
    cnode_ptr temp = (cnode_ptr)malloc(sizeof(cnode));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->ch = ch;
    temp->link = s->top;
    s->top = temp;
}

char pop(LinkedStack *s) {
    cnode_ptr temp = s->top;
    char ch = temp->ch;
    s->top = temp->link;
    free(temp);
    return ch;
}

void freeStack(LinkedStack *s) {
    while (s->top != NULL) {
        pop(s);
    }
}

void initQueue(LinkedQueue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(LinkedQueue *q, char ch) {
    cnode_ptr temp = (cnode_ptr)malloc(sizeof(cnode));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->ch = ch;
    temp->link = NULL;
    if (q->front == NULL) {
        q->front = temp;
        q->rear = temp;
    } else {
        q->rear->link = temp;
        q->rear = temp;
    }
}

char dequeue(LinkedQueue *q) {
    cnode_ptr temp = q->front;
    char ch = temp->ch;
    q->front = temp->link;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return ch;
}

void freeQueue(LinkedQueue *q) {
    while (q->front != NULL) {
        dequeue(q);
    }
}

int isPalindrome(const char *word) {
    LinkedStack s;
    LinkedQueue q;
    int i, len = (int)strlen(word);
    int match = 1;

    initStack(&s);
    initQueue(&q);

    for (i = 0; i < len; i++) {
        push(&s, word[i]);
        enqueue(&q, word[i]);
    }

    printf("Comparing stack pop vs queue dequeue for \"%s\":\n", word);
    while (s.top != NULL && q.front != NULL) {
        char sChar = pop(&s);
        char qChar = dequeue(&q);
        printf("  stack='%c' , queue='%c'\n", sChar, qChar);
        if (sChar != qChar) {
            match = 0;
        }
    }

    freeStack(&s);
    freeQueue(&q);
    return match;
}

int main(void) {
    char word[100];
    int n, i;

    printf("Enter number of words to test: ");
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (i = 1; i <= n; i++) {
        printf("\nEnter word %d: ", i);
        scanf("%99s", word);
        if (isPalindrome(word)) {
            printf("Result: \"%s\" is a PALINDROME.\n", word);
        } else {
            printf("Result: \"%s\" is NOT a palindrome.\n", word);
        }
    }

    return 0;
}
