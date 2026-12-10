#include <stdio.h>
#include <stdlib.h>

typedef struct node *list_pointer;
typedef struct node {
    int data;
    list_pointer link;
} list_node;

list_pointer createNode(int data) {
    list_pointer temp = (list_pointer)malloc(sizeof(list_node));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->data = data;
    temp->link = NULL;
    return temp;
}

void insertFront(list_pointer *ptr, int data) {
    list_pointer temp = createNode(data);
    temp->link = *ptr;
    *ptr = temp;
}

void insertEnd(list_pointer *ptr, int data) {
    list_pointer temp = createNode(data);
    if (*ptr == NULL) {
        *ptr = temp;
        return;
    }
    list_pointer curr = *ptr;
    while (curr->link != NULL) {
        curr = curr->link;
    }
    curr->link = temp;
}

void insertAfterKey(list_pointer ptr, int key, int data) {
    list_pointer curr = ptr;
    while (curr != NULL && curr->data != key) {
        curr = curr->link;
    }
    if (curr == NULL) {
        printf("Key %d not found in chain.\n", key);
        return;
    }
    list_pointer temp = createNode(data);
    temp->link = curr->link;
    curr->link = temp;
    printf("Inserted %d after %d.\n", data, key);
}

void deleteByKey(list_pointer *ptr, int key) {
    list_pointer curr = *ptr;
    list_pointer trail = NULL;

    if (*ptr == NULL) {
        printf("Chain is empty.\n");
        return;
    }
    if (curr->data == key) {
        *ptr = curr->link;
        free(curr);
        printf("Deleted first node with key %d.\n", key);
        return;
    }
    while (curr != NULL && curr->data != key) {
        trail = curr;
        curr = curr->link;
    }
    if (curr == NULL) {
        printf("Key %d not found.\n", key);
        return;
    }
    trail->link = curr->link;
    free(curr);
    printf("Deleted node with key %d.\n", key);
}

void searchChain(list_pointer ptr, int key) {
    int pos = 1;
    list_pointer curr = ptr;
    while (curr != NULL) {
        if (curr->data == key) {
            printf("Key %d found at position %d.\n", key, pos);
            return;
        }
        curr = curr->link;
        pos++;
    }
    printf("Key %d not found in chain.\n", key);
}

void displayChain(list_pointer ptr) {
    list_pointer curr = ptr;
    if (curr == NULL) {
        printf("Chain is empty (NULL).\n");
        return;
    }
    printf("Chain: ");
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->link;
    }
    printf("NULL\n");
}

int lengthChain(list_pointer ptr) {
    int len = 0;
    list_pointer curr = ptr;
    while (curr != NULL) {
        len++;
        curr = curr->link;
    }
    return len;
}

list_pointer invertChain(list_pointer lead) {
    list_pointer middle = NULL;
    list_pointer trail;
    while (lead != NULL) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    return middle;
}

list_pointer concatenateChains(list_pointer ptr1, list_pointer ptr2) {
    list_pointer temp;
    if (ptr1 == NULL) {
        return ptr2;
    }
    if (ptr2 == NULL) {
        return ptr1;
    }
    for (temp = ptr1; temp->link != NULL; temp = temp->link) {
    }
    temp->link = ptr2;
    return ptr1;
}

void freeChain(list_pointer *ptr) {
    list_pointer curr = *ptr;
    list_pointer next;
    while (curr != NULL) {
        next = curr->link;
        free(curr);
        curr = next;
    }
    *ptr = NULL;
}

int main(void) {
    list_pointer chain1 = NULL;
    list_pointer chain2 = NULL;
    int choice, val, key, n2, i;

    printf("--- Chain Operations Menu ---\n");
    printf("1. Insert at front\n");
    printf("2. Insert at end\n");
    printf("3. Insert after a key\n");
    printf("4. Delete by key\n");
    printf("5. Search\n");
    printf("6. Display\n");
    printf("7. Length\n");
    printf("8. Invert (lead/middle/trail)\n");
    printf("9. Concatenate second chain\n");
    printf("10. Exit\n");

    while (1) {
        printf("\nEnter choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFront(&chain1, val);
                displayChain(chain1);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertEnd(&chain1, val);
                displayChain(chain1);
                break;
            case 3:
                printf("Enter key and value to insert: ");
                scanf("%d %d", &key, &val);
                insertAfterKey(chain1, key, val);
                displayChain(chain1);
                break;
            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteByKey(&chain1, key);
                displayChain(chain1);
                break;
            case 5:
                printf("Enter key to search: ");
                scanf("%d", &key);
                searchChain(chain1, key);
                break;
            case 6:
                displayChain(chain1);
                break;
            case 7:
                printf("Length of chain: %d\n", lengthChain(chain1));
                break;
            case 8:
                chain1 = invertChain(chain1);
                printf("Chain inverted.\n");
                displayChain(chain1);
                break;
            case 9:
                chain2 = NULL;
                printf("Enter number of elements in second chain: ");
                scanf("%d", &n2);
                printf("Enter %d elements: ", n2);
                for (i = 0; i < n2; i++) {
                    scanf("%d", &val);
                    insertEnd(&chain2, val);
                }
                printf("Second ");
                displayChain(chain2);
                chain1 = concatenateChains(chain1, chain2);
                chain2 = NULL;
                printf("After concatenation:\n");
                displayChain(chain1);
                break;
            case 10:
                freeChain(&chain1);
                freeChain(&chain2);
                printf("Freed memory and exiting.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    freeChain(&chain1);
    freeChain(&chain2);
    return 0;
}
