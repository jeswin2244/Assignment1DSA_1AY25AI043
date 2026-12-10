#include <stdio.h>
#include <stdlib.h>

typedef struct node *nodePointer;
typedef struct node {
    nodePointer llink;
    int data;
    nodePointer rlink;
} node;

nodePointer createNode(int data) {
    nodePointer temp = (nodePointer)malloc(sizeof(node));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->data = data;
    temp->llink = temp;
    temp->rlink = temp;
    return temp;
}

void dinsert(nodePointer prevNode, nodePointer newnode) {
    newnode->llink = prevNode;
    newnode->rlink = prevNode->rlink;
    prevNode->rlink->llink = newnode;
    prevNode->rlink = newnode;
}

void ddelete(nodePointer headNode, nodePointer deleted) {
    if (headNode == deleted) {
        printf("Error: Deletion of head node is refused.\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}

nodePointer findNode(nodePointer headNode, int key) {
    nodePointer curr = headNode->rlink;
    while (curr != headNode) {
        if (curr->data == key) {
            return curr;
        }
        curr = curr->rlink;
    }
    return NULL;
}

void displayForward(nodePointer headNode) {
    nodePointer curr = headNode->rlink;
    printf("Forward : ");
    if (curr == headNode) {
        printf("[Empty list: head <-> head]\n");
        return;
    }
    printf("head <-> ");
    while (curr != headNode) {
        printf("%d <-> ", curr->data);
        curr = curr->rlink;
    }
    printf("head\n");
}

void displayBackward(nodePointer headNode) {
    nodePointer curr = headNode->llink;
    printf("Backward: ");
    if (curr == headNode) {
        printf("[Empty list: head <-> head]\n");
        return;
    }
    printf("head <-> ");
    while (curr != headNode) {
        printf("%d <-> ", curr->data);
        curr = curr->llink;
    }
    printf("head\n");
}

int verify(nodePointer headNode) {
    nodePointer ptr = headNode;
    do {
        if (!(ptr == ptr->llink->rlink && ptr == ptr->rlink->llink)) {
            printf("verify(): FAILED at node %d\n", ptr->data);
            return 0;
        }
        ptr = ptr->rlink;
    } while (ptr != headNode);
    printf("verify(): PASSED for all nodes.\n");
    return 1;
}

int main(void) {
    nodePointer headNode = createNode(-1);
    nodePointer target;
    int vals[3] = {10, 20, 30};
    int i;

    printf("Initial empty circular doubly linked list:\n");
    displayForward(headNode);
    displayBackward(headNode);
    verify(headNode);

    printf("\nInserting 10, 20, 30:\n");
    for (i = 0; i < 3; i++) {
        dinsert(headNode->llink, createNode(vals[i]));
    }
    displayForward(headNode);
    displayBackward(headNode);
    verify(headNode);

    printf("\nInserting 25 after 20:\n");
    target = findNode(headNode, 20);
    if (target != NULL) {
        dinsert(target, createNode(25));
    }
    displayForward(headNode);
    displayBackward(headNode);
    verify(headNode);

    printf("\nDeleting 20:\n");
    target = findNode(headNode, 20);
    if (target != NULL) {
        ddelete(headNode, target);
    }
    displayForward(headNode);
    displayBackward(headNode);
    verify(headNode);

    printf("\nAttempting to delete head node:\n");
    ddelete(headNode, headNode);
    displayForward(headNode);
    verify(headNode);

    printf("\nDeleting all remaining nodes (10, 25, 30):\n");
    while (headNode->rlink != headNode) {
        ddelete(headNode, headNode->rlink);
    }
    displayForward(headNode);
    displayBackward(headNode);
    verify(headNode);

    free(headNode);
    return 0;
}
