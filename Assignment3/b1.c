#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TreeNode *tree_ptr;
typedef struct TreeNode {
    char data;
    tree_ptr left;
    tree_ptr right;
} TreeNode;

typedef struct {
    tree_ptr items[256];
    int front;
    int rear;
} NodeQueue;

typedef struct {
    tree_ptr items[256];
    int top;
} NodeStack;

void initQueue(NodeQueue *q) {
    q->front = 0;
    q->rear = 0;
}

int isQueueEmpty(NodeQueue *q) {
    return q->front == q->rear;
}

void enqueue(NodeQueue *q, tree_ptr node) {
    q->items[q->rear++] = node;
}

tree_ptr dequeue(NodeQueue *q) {
    return q->items[q->front++];
}

void initStack(NodeStack *s) {
    s->top = -1;
}

int isStackEmpty(NodeStack *s) {
    return s->top == -1;
}

void push(NodeStack *s, tree_ptr node) {
    s->items[++(s->top)] = node;
}

tree_ptr pop(NodeStack *s) {
    return s->items[(s->top)--];
}

tree_ptr createNode(char data) {
    tree_ptr node = (tree_ptr)malloc(sizeof(TreeNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

tree_ptr buildFromLevelOrder(const char *line) {
    char buf[512];
    char *tokens[256];
    int count = 0;
    char *tok;
    NodeQueue q;
    tree_ptr root;
    int idx = 1;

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

    initQueue(&q);
    root = createNode(tokens[0][0]);
    enqueue(&q, root);

    while (!isQueueEmpty(&q) && idx < count) {
        tree_ptr curr = dequeue(&q);
        if (idx < count && tokens[idx][0] != '#') {
            curr->left = createNode(tokens[idx][0]);
            enqueue(&q, curr->left);
        }
        idx++;
        if (idx < count && tokens[idx][0] != '#') {
            curr->right = createNode(tokens[idx][0]);
            enqueue(&q, curr->right);
        }
        idx++;
    }

    return root;
}

void preorder(tree_ptr root) {
    if (root == NULL) {
        return;
    }
    printf("%c ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(tree_ptr root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

void postorder(tree_ptr root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%c ", root->data);
}

void iterativeInorder(tree_ptr root) {
    NodeStack s;
    tree_ptr curr = root;
    initStack(&s);

    while (curr != NULL || !isStackEmpty(&s)) {
        while (curr != NULL) {
            push(&s, curr);
            curr = curr->left;
        }
        curr = pop(&s);
        printf("%c ", curr->data);
        curr = curr->right;
    }
}

void levelOrder(tree_ptr root) {
    NodeQueue q;
    if (root == NULL) {
        return;
    }
    initQueue(&q);
    enqueue(&q, root);
    while (!isQueueEmpty(&q)) {
        tree_ptr curr = dequeue(&q);
        printf("%c ", curr->data);
        if (curr->left != NULL) {
            enqueue(&q, curr->left);
        }
        if (curr->right != NULL) {
            enqueue(&q, curr->right);
        }
    }
}

int countNodes(tree_ptr root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(tree_ptr root) {
    if (root == NULL) {
        return 0;
    }
    if (root->left == NULL && root->right == NULL) {
        return 1;
    }
    return countLeaves(root->left) + countLeaves(root->right);
}

int countDegree2(tree_ptr root) {
    int self;
    if (root == NULL) {
        return 0;
    }
    self = (root->left != NULL && root->right != NULL) ? 1 : 0;
    return self + countDegree2(root->left) + countDegree2(root->right);
}

int treeHeight(tree_ptr root) {
    int lh, rh;
    if (root == NULL) {
        return 0;
    }
    lh = treeHeight(root->left);
    rh = treeHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

void freeTree(tree_ptr root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void analyzeTree(const char *label, const char *input) {
    tree_ptr root = buildFromLevelOrder(input);
    int n = countNodes(root);
    int n0 = countLeaves(root);
    int n2 = countDegree2(root);
    int k = treeHeight(root);
    int maxNodes = (1 << k) - 1;

    printf("\n=== %s ===\n", label);
    printf("Level-order input: %s\n", input);

    printf("Preorder (rec)   : ");
    if (n == 0) printf("(empty)"); else preorder(root);
    printf("\n");

    printf("Inorder (rec)    : ");
    if (n == 0) printf("(empty)"); else inorder(root);
    printf("\n");

    printf("Inorder (iter)   : ");
    if (n == 0) printf("(empty)"); else iterativeInorder(root);
    printf("\n");

    printf("Postorder (rec)  : ");
    if (n == 0) printf("(empty)"); else postorder(root);
    printf("\n");

    printf("Level-order      : ");
    if (n == 0) printf("(empty)"); else levelOrder(root);
    printf("\n");

    printf("Nodes (n)        : %d\n", n);
    printf("Leaves (n0)      : %d\n", n0);
    printf("Degree-2 (n2)    : %d\n", n2);
    printf("Height (k)       : %d\n", k);

    if (n == 0) {
        printf("Check n0 == n2+1 : N/A (empty tree)\n");
    } else {
        printf("Check n0 == n2+1 : %d == %d (%s)\n", n0, n2 + 1, (n0 == n2 + 1) ? "TRUE" : "FALSE");
    }
    printf("Max nodes (2^k-1): %d\n", maxNodes);
    printf("Is Full Tree     : %s\n", (n == maxNodes) ? "YES" : "NO");

    freeTree(root);
}

int main(void) {
    char line[512];
    int t, i;

    printf("Enter number of trees to test: ");
    if (scanf("%d", &t) != 1) {
        return 1;
    }
    getchar();

    for (i = 1; i <= t; i++) {
        char label[64];
        printf("\nEnter level-order input %d: ", i);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';
        sprintf(label, "Test Case %d", i);
        analyzeTree(label, line);
    }

    return 0;
}
