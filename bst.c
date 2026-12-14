
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct Node {
    int data;
    struct Node *left, *right;
};
struct Node* createNode(int data) {
    struct Node* newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}
struct Node* insert(struct Node* root, int data) {
    struct Node* newNode;

    if (root == NULL) {
        newNode = createNode(data);
        return newNode;
    }

    if (data < root->data)
        root->left = insert(root->left, data);

    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}
struct Node* search(struct Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}
struct Node* findMin(struct Node* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;

    return root;
}
struct Node* deleteNode(struct Node* root, int key) {
    struct Node* temp;

    if (root == NULL)
        return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {
        /* Case 1: No left child */
        if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }

        /* Case 2: No right child */
        else if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }

        /* Case 3: Two children */
        temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}
int height(struct Node* root) {
    int lh, rh;

    if (root == NULL)
        return -1;

    lh = height(root->left);
    rh = height(root->right);

    if (lh > rh)
        return 1 + lh;
    else
        return 1 + rh;
}
int countNodes(struct Node* root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}
void mirror(struct Node* root) {
    struct Node* temp;

    if (root == NULL)
        return;

    temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);
}
void display(struct Node* root, int space) {
    int i;

    if (root == NULL)
        return;

    space = space + 5;

    display(root->right, space);

    printf("\n");

    for (i = 5; i < space; i++)
        printf(" ");

    printf("%d\n", root->data);

    display(root->left, space);
}
void freeTree(struct Node* root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
int main() {
    struct Node* root = NULL;
    int choice, value;

    clrscr();

    do {
        printf("\n\n--- BINARY SEARCH TREE ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Find Height\n");
        printf("5. Count Nodes\n");
        printf("6. Inorder Traversal\n");
        printf("7. Preorder Traversal\n");
        printf("8. Postorder Traversal\n");
        printf("9. Mirror Tree\n");
        printf("10. Display Tree\n");
        printf("0. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);

                if (search(root, value) != NULL) {
                    root = deleteNode(root, value);
                    printf("Node deleted.\n");
                }
                else {
                    printf("Element not found.\n");
                }
                break;

            case 3:
                printf("Enter value to search: ");
                scanf("%d", &value);

                if (search(root, value) != NULL)
                    printf("Element found.\n");
                else
                    printf("Element not found.\n");
                break;

            case 4:
                printf("Height of tree: %d\n", height(root));
                break;

            case 5:
                printf("Total nodes: %d\n", countNodes(root));
                break;

            case 6:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 7:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;

            case 8:
                printf("Postorder: ");
                postorder(root);
                printf("\n");
                break;

            case 9:
                mirror(root);
                printf("Tree mirrored.\n");
                break;

            case 10:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                    display(root, 0);
                break;

            case 0:
                printf("Exiting program.\n");
                freeTree(root);
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
    getch();
    return 0;
}
