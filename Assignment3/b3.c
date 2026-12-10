#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode *bst_ptr;
typedef struct BSTNode {
    int key;
    bst_ptr left;
    bst_ptr right;
} BSTNode;

bst_ptr createBSTNode(int key) {
    bst_ptr node = (bst_ptr)malloc(sizeof(BSTNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

bst_ptr modifiedSearch(bst_ptr root, int key) {
    bst_ptr curr = root;
    bst_ptr parent = NULL;
    while (curr != NULL) {
        if (key == curr->key) {
            return NULL;
        }
        parent = curr;
        if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return parent;
}

void insertBST(bst_ptr *root, int key) {
    bst_ptr parent, temp;
    if (*root == NULL) {
        *root = createBSTNode(key);
        return;
    }
    parent = modifiedSearch(*root, key);
    if (parent == NULL) {
        printf("Duplicate key %d rejected.\n", key);
        return;
    }
    temp = createBSTNode(key);
    if (key < parent->key) {
        parent->left = temp;
    } else {
        parent->right = temp;
    }
}

bst_ptr searchRecursive(bst_ptr root, int key) {
    if (root == NULL || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return searchRecursive(root->left, key);
    }
    return searchRecursive(root->right, key);
}

bst_ptr searchIterative(bst_ptr root, int key) {
    bst_ptr curr = root;
    while (curr != NULL) {
        if (key == curr->key) {
            return curr;
        }
        if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return NULL;
}

bst_ptr findMaxNode(bst_ptr root) {
    bst_ptr curr = root;
    while (curr != NULL && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

bst_ptr findMinNode(bst_ptr root) {
    bst_ptr curr = root;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

bst_ptr deleteBST(bst_ptr root, int key, int *caseType) {
    bst_ptr temp;
    if (root == NULL) {
        *caseType = 0;
        return NULL;
    }
    if (key < root->key) {
        root->left = deleteBST(root->left, key, caseType);
    } else if (key > root->key) {
        root->right = deleteBST(root->right, key, caseType);
    } else {
        if (root->left == NULL && root->right == NULL) {
            *caseType = 1;
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            *caseType = 2;
            temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            *caseType = 2;
            temp = root->left;
            free(root);
            return temp;
        } else {
            int dummy = 0;
            *caseType = 3;
            temp = findMaxNode(root->left);
            root->key = temp->key;
            root->left = deleteBST(root->left, temp->key, &dummy);
        }
    }
    return root;
}

void inorderBST(bst_ptr root) {
    if (root == NULL) {
        return;
    }
    inorderBST(root->left);
    printf("%d ", root->key);
    inorderBST(root->right);
}

void printTreeShape(bst_ptr root, int space) {
    int i;
    if (root == NULL) {
        return;
    }
    space += 4;
    printTreeShape(root->right, space);
    for (i = 4; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->key);
    printTreeShape(root->left, space);
}

int heightBST(bst_ptr root) {
    int lh, rh;
    if (root == NULL) {
        return 0;
    }
    lh = heightBST(root->left);
    rh = heightBST(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int countBST(bst_ptr root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countBST(root->left) + countBST(root->right);
}

void freeBST(bst_ptr root) {
    if (root == NULL) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main(void) {
    bst_ptr root = NULL;
    int choice, key, n, i, caseType;

    printf("--- BST Dictionary Menu ---\n");
    printf("1. Insert key   2. Insert n keys   3. Search (rec & iter)\n");
    printf("4. Delete key   5. Inorder & Shape 6. Stats (min/max/h/n)\n");
    printf("7. Clear BST    8. Exit\n");

    while (1) {
        printf("\nEnter choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insertBST(&root, key);
                break;
            case 2:
                printf("Enter count and keys: ");
                scanf("%d", &n);
                for (i = 0; i < n; i++) {
                    scanf("%d", &key);
                    insertBST(&root, key);
                }
                break;
            case 3:
                printf("Enter key to search: ");
                scanf("%d", &key);
                printf("Recursive search: %s | Iterative search: %s\n",
                       searchRecursive(root, key) ? "FOUND" : "NOT FOUND",
                       searchIterative(root, key) ? "FOUND" : "NOT FOUND");
                break;
            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                caseType = 0;
                root = deleteBST(root, key, &caseType);
                if (caseType == 0) {
                    printf("Key %d not found.\n", key);
                } else if (caseType == 1) {
                    printf("Deleted %d (Case 1: Leaf node).\n", key);
                } else if (caseType == 2) {
                    printf("Deleted %d (Case 2: One child).\n", key);
                } else {
                    printf("Deleted %d (Case 3: Two children - replaced by max of left subtree).\n", key);
                }
                printf("Inorder: ");
                inorderBST(root);
                printf("\nTree shape (rotated 90 deg CCW):\n");
                printTreeShape(root, 0);
                break;
            case 5:
                printf("Inorder: ");
                if (root == NULL) {
                    printf("(empty)");
                } else {
                    inorderBST(root);
                }
                printf("\n");
                break;
            case 6:
                if (root == NULL) {
                    printf("BST is empty (height=0, nodes=0).\n");
                } else {
                    printf("Min=%d, Max=%d, Height=%d, Nodes=%d\n",
                           findMinNode(root)->key, findMaxNode(root)->key,
                           heightBST(root), countBST(root));
                }
                break;
            case 7:
                freeBST(root);
                root = NULL;
                printf("BST cleared.\n");
                break;
            case 8:
                freeBST(root);
                printf("Exiting BST Dictionary.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    freeBST(root);
    return 0;
}
