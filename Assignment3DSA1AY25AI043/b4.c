#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ThreadedNode *threaded_ptr;
typedef struct ThreadedNode {
    int left_thread;
    threaded_ptr left_child;
    char data;
    threaded_ptr right_child;
    int right_thread;
} ThreadedNode;

threaded_ptr createTNode(char data) {
    threaded_ptr node = (threaded_ptr)malloc(sizeof(ThreadedNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->left_thread = 0;
    node->left_child = NULL;
    node->data = data;
    node->right_child = NULL;
    node->right_thread = 0;
    return node;
}

threaded_ptr buildOrdinaryTree(const char *line) {
    char buf[512];
    char *tokens[256];
    threaded_ptr queue[256];
    int front = 0, rear = 0, count = 0, idx = 1;
    char *tok;
    threaded_ptr root;

    strncpy(buf, line, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    tok = strtok(buf, " \t\r\n");
    while (tok != NULL && count < 256) {
        tokens[count++] = tok;
        tok = strtok(NULL, " \t\r\n");
    }
    if (count == 0 || tokens[0][0] == '#') {
        return NULL;
    }

    root = createTNode(tokens[0][0]);
    queue[rear++] = root;

    while (front < rear && idx < count) {
        threaded_ptr curr = queue[front++];
        if (idx < count && tokens[idx][0] != '#') {
            curr->left_child = createTNode(tokens[idx][0]);
            queue[rear++] = curr->left_child;
        }
        idx++;
        if (idx < count && tokens[idx][0] != '#') {
            curr->right_child = createTNode(tokens[idx][0]);
            queue[rear++] = curr->right_child;
        }
        idx++;
    }
    return root;
}

int countNullLinks(threaded_ptr node) {
    int nulls = 0;
    if (node == NULL) {
        return 0;
    }
    if (node->left_child == NULL) nulls++;
    if (node->right_child == NULL) nulls++;
    return nulls + countNullLinks(node->left_child) + countNullLinks(node->right_child);
}

void threadHelper(threaded_ptr curr, threaded_ptr *prev) {
    if (curr == NULL) {
        return;
    }
    threadHelper(curr->left_child, prev);

    if (curr->left_child == NULL) {
        curr->left_thread = 1;
        curr->left_child = *prev;
    }
    if ((*prev)->right_child == NULL && *prev != curr) {
        (*prev)->right_thread = 1;
        (*prev)->right_child = curr;
    }
    *prev = curr;

    threadHelper(curr->right_child, prev);
}

threaded_ptr buildThreadedTree(threaded_ptr root) {
    threaded_ptr headNode = createTNode('@');
    threaded_ptr prev = headNode;

    headNode->left_thread = 0;
    headNode->left_child = root;
    headNode->right_thread = 0;
    headNode->right_child = headNode;

    if (root == NULL) {
        headNode->left_thread = 1;
        headNode->left_child = headNode;
        return headNode;
    }

    threadHelper(root, &prev);
    prev->right_thread = 1;
    prev->right_child = headNode;

    return headNode;
}

threaded_ptr insucc(threaded_ptr tree) {
    threaded_ptr temp = tree->right_child;
    if (!tree->right_thread) {
        while (!temp->left_thread) {
            temp = temp->left_child;
        }
    }
    return temp;
}

void tinorder(threaded_ptr headNode) {
    threaded_ptr temp = headNode;
    for (;;) {
        temp = insucc(temp);
        if (temp == headNode) {
            break;
        }
        printf("%c ", temp->data);
    }
}

void insert_right(threaded_ptr s, threaded_ptr r) {
    threaded_ptr temp;
    r->right_child = s->right_child;
    r->right_thread = s->right_thread;
    r->left_child = s;
    r->left_thread = 1;
    s->right_child = r;
    s->right_thread = 0;
    if (!r->right_thread) {
        temp = insucc(r);
        temp->left_child = r;
    }
}

const char *nodeName(threaded_ptr node, threaded_ptr headNode) {
    static char buf[2][8];
    static int toggle = 0;
    toggle = 1 - toggle;
    if (node == headNode) {
        strcpy(buf[toggle], "HEAD");
    } else {
        sprintf(buf[toggle], "%c", node->data);
    }
    return buf[toggle];
}

int countThreads(threaded_ptr headNode) {
    int threads = 0;
    threaded_ptr temp = headNode;
    for (;;) {
        temp = insucc(temp);
        if (temp == headNode) {
            break;
        }
        if (temp->left_thread) threads++;
        if (temp->right_thread) threads++;
    }
    return threads;
}

void printLinkTable(threaded_ptr headNode) {
    threaded_ptr temp = headNode;
    printf("\nNode | Left Link              | Right Link\n");
    printf("-----+------------------------+------------------------\n");
    for (;;) {
        temp = insucc(temp);
        if (temp == headNode) {
            break;
        }
        printf("  %c  | %-6s -> %-12s | %-6s -> %-12s\n",
               temp->data,
               temp->left_thread ? "THREAD" : "CHILD",
               nodeName(temp->left_child, headNode),
               temp->right_thread ? "THREAD" : "CHILD",
               nodeName(temp->right_child, headNode));
    }
}

threaded_ptr findThreadedNode(threaded_ptr headNode, char target) {
    threaded_ptr temp = headNode;
    for (;;) {
        temp = insucc(temp);
        if (temp == headNode) {
            return NULL;
        }
        if (temp->data == target) {
            return temp;
        }
    }
}

void freeThreadedTree(threaded_ptr headNode) {
    threaded_ptr nodes[256];
    int cnt = 0, i;
    threaded_ptr temp = headNode;
    for (;;) {
        temp = insucc(temp);
        if (temp == headNode) {
            break;
        }
        nodes[cnt++] = temp;
    }
    for (i = 0; i < cnt; i++) {
        free(nodes[i]);
    }
    free(headNode);
}

int main(void) {
    const char *sample = "A B C D E F G # # H # # # I # # # # #";
    threaded_ptr root = buildOrdinaryTree(sample);
    int nullCount = countNullLinks(root);
    threaded_ptr headNode = buildThreadedTree(root);
    int threadCount = countThreads(headNode);
    threaded_ptr target;

    printf("Sample B1 tree: %s\n", sample);
    printf("NULL links before threading: %d\n", nullCount);
    printf("Threads after threading    : %d\n", threadCount);

    printLinkTable(headNode);

    printf("\nThreaded Inorder (tinorder): ");
    tinorder(headNode);
    printf("\n");

    printf("\nTesting insert_right(B, X) where B already has right subtree (E->H):\n");
    target = findThreadedNode(headNode, 'B');
    if (target != NULL) {
        insert_right(target, createTNode('X'));
    }
    printf("Updated tinorder           : ");
    tinorder(headNode);
    printf("\n");
    printLinkTable(headNode);

    freeThreadedTree(headNode);
    return 0;
}
