#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TNode *tptr;
typedef struct TNode {
    char data;
    tptr left;
    tptr right;
} TNode;

tptr newTNode(char ch) {
    tptr n = (tptr)malloc(sizeof(TNode));
    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = ch;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int validateSequences(const char *pre, const char *in) {
    int len1 = (int)strlen(pre);
    int len2 = (int)strlen(in);
    int seen1[256] = {0};
    int seen2[256] = {0};
    int i;

    if (len1 == 0 || len1 != len2) {
        return 0;
    }
    for (i = 0; i < len1; i++) {
        unsigned char c1 = (unsigned char)pre[i];
        unsigned char c2 = (unsigned char)in[i];
        if (seen1[c1] || seen2[c2]) {
            return 0;
        }
        seen1[c1] = 1;
        seen2[c2] = 1;
    }
    for (i = 0; i < 256; i++) {
        if (seen1[i] != seen2[i]) {
            return 0;
        }
    }
    return 1;
}

tptr buildTree(const char *pre, const char *in, int inStart, int inEnd, int *preIdx) {
    int i, inPos = -1;
    tptr root;

    if (inStart > inEnd) {
        return NULL;
    }

    root = newTNode(pre[*preIdx]);
    (*preIdx)++;

    if (inStart == inEnd) {
        return root;
    }

    for (i = inStart; i <= inEnd; i++) {
        if (in[i] == root->data) {
            inPos = i;
            break;
        }
    }
    if (inPos == -1) {
        return root;
    }

    root->left = buildTree(pre, in, inStart, inPos - 1, preIdx);
    root->right = buildTree(pre, in, inPos + 1, inEnd, preIdx);
    return root;
}

void getPreorder(tptr root, char *out, int *idx) {
    if (root == NULL) {
        return;
    }
    out[(*idx)++] = root->data;
    getPreorder(root->left, out, idx);
    getPreorder(root->right, out, idx);
}

void getInorder(tptr root, char *out, int *idx) {
    if (root == NULL) {
        return;
    }
    getInorder(root->left, out, idx);
    out[(*idx)++] = root->data;
    getInorder(root->right, out, idx);
}

void printPostorder(tptr root) {
    if (root == NULL) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    printf("%c", root->data);
}

void fillArray(tptr root, int idx, char arr[], tptr ptrMap[], tptr parentMap[], tptr parent, int *maxIdx) {
    if (root == NULL || idx >= 128) {
        return;
    }
    arr[idx] = root->data;
    ptrMap[idx] = root;
    parentMap[idx] = parent;
    if (idx > *maxIdx) {
        *maxIdx = idx;
    }
    fillArray(root->left, 2 * idx, arr, ptrMap, parentMap, root, maxIdx);
    fillArray(root->right, 2 * idx + 1, arr, ptrMap, parentMap, root, maxIdx);
}

int countTreeNodes(tptr root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countTreeNodes(root->left) + countTreeNodes(root->right);
}

void freeT(tptr root) {
    if (root == NULL) {
        return;
    }
    freeT(root->left);
    freeT(root->right);
    free(root);
}

int main(void) {
    int t, k;
    printf("Enter number of test cases: ");
    if (scanf("%d", &t) != 1) {
        return 1;
    }

    for (k = 1; k <= t; k++) {
        char pre[64], in[64];
        char regenPre[64], regenIn[64];
        char arr[128];
        tptr ptrMap[128];
        tptr parentMap[128];
        int preIdx = 0, pLen = 0, iLen = 0, maxIdx = 0;
        int i, queryIdx, nodeCount, wasted;
        tptr root;

        printf("\n=== Test Case %d ===\n", k);
        printf("Enter preorder sequence: ");
        scanf("%63s", pre);
        printf("Enter inorder sequence : ");
        scanf("%63s", in);

        if (!validateSequences(pre, in)) {
            printf("Error: Inconsistent or duplicate characters in sequences (pre=\"%s\", in=\"%s\").\n", pre, in);
            continue;
        }

        root = buildTree(pre, in, 0, (int)strlen(in) - 1, &preIdx);

        printf("Postorder : ");
        printPostorder(root);
        printf("\n");

        getPreorder(root, regenPre, &pLen);
        regenPre[pLen] = '\0';
        getInorder(root, regenIn, &iLen);
        regenIn[iLen] = '\0';

        printf("Regen Pre : %s (%s)\n", regenPre, strcmp(pre, regenPre) == 0 ? "VERIFIED" : "MISMATCH");
        printf("Regen In  : %s (%s)\n", regenIn, strcmp(in, regenIn) == 0 ? "VERIFIED" : "MISMATCH");

        for (i = 0; i < 128; i++) {
            arr[i] = ' ';
            ptrMap[i] = NULL;
            parentMap[i] = NULL;
        }
        fillArray(root, 1, arr, ptrMap, parentMap, NULL, &maxIdx);

        printf("Array form (index 1..%d):\n  Index: ", maxIdx);
        for (i = 1; i <= maxIdx; i++) {
            printf("%-3d", i);
        }
        printf("\n  Value: ");
        for (i = 1; i <= maxIdx; i++) {
            printf("%-3c", arr[i] == ' ' ? '_' : arr[i]);
        }
        printf("\n");

        nodeCount = countTreeNodes(root);
        wasted = maxIdx - nodeCount;
        printf("Cells used: %d | Max index: %d | Cells wasted: %d\n", nodeCount, maxIdx, wasted);

        printf("Enter array index i to inspect: ");
        scanf("%d", &queryIdx);

        if (queryIdx < 1 || queryIdx > maxIdx || ptrMap[queryIdx] == NULL) {
            printf("Index %d has no node in the tree.\n", queryIdx);
        } else {
            tptr node = ptrMap[queryIdx];
            char arrParent = (queryIdx / 2 >= 1) ? arr[queryIdx / 2] : ' ';
            char arrLeft = (2 * queryIdx <= maxIdx) ? arr[2 * queryIdx] : ' ';
            char arrRight = (2 * queryIdx + 1 <= maxIdx) ? arr[2 * queryIdx + 1] : ' ';
            char ptrParent = (parentMap[queryIdx] != NULL) ? parentMap[queryIdx]->data : ' ';
            char ptrLeft = (node->left != NULL) ? node->left->data : ' ';
            char ptrRight = (node->right != NULL) ? node->right->data : ' ';

            printf("Node at i=%d is '%c':\n", queryIdx, node->data);
            printf("  Parent     -> formula [%d]=%c , pointer=%c (%s)\n",
                   queryIdx / 2, arrParent == ' ' ? '-' : arrParent, ptrParent == ' ' ? '-' : ptrParent,
                   arrParent == ptrParent ? "MATCH" : "MISMATCH");
            printf("  Left child -> formula [%d]=%c , pointer=%c (%s)\n",
                   2 * queryIdx, arrLeft == ' ' ? '-' : arrLeft, ptrLeft == ' ' ? '-' : ptrLeft,
                   arrLeft == ptrLeft ? "MATCH" : "MISMATCH");
            printf("  Right child-> formula [%d]=%c , pointer=%c (%s)\n",
                   2 * queryIdx + 1, arrRight == ' ' ? '-' : arrRight, ptrRight == ' ' ? '-' : ptrRight,
                   arrRight == ptrRight ? "MATCH" : "MISMATCH");
        }

        freeT(root);
    }

    return 0;
}
