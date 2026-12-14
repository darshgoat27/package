#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
struct Node
{
    int data;
    struct Node *next;
};
struct Node *head = NULL;
struct Node* createNode(int val)
{
    struct Node *n;

    n = (struct Node*)malloc(sizeof(struct Node));

    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }

    n->data = val;
    n->next = NULL;

    return n;
}
void insertBeg(int val)
{
    struct Node *n = createNode(val);

    if (n == NULL)
        return;

    n->next = head;
    head = n;

    printf("Node inserted successfully\n");
}
void insertEnd(int val)
{
    struct Node *n = createNode(val);
    struct Node *t;

    if (n == NULL)
        return;

    if (head == NULL)
    {
        head = n;
        printf("Node inserted successfully\n");
        return;
    }

    t = head;

    while (t->next != NULL)
    {
        t = t->next;
    }

    t->next = n;

    printf("Node inserted successfully\n");
}
void insertPos(int val, int pos)
{
    struct Node *t, *n;
    int i;

    if (pos < 1)
    {
        printf("Invalid position\n");
        return;
    }

    if (pos == 1)
    {
        insertBeg(val);
        return;
    }

    t = head;
    i = 1;

    while (t != NULL && i < pos - 1)
    {
        t = t->next;
        i++;
    }

    if (t == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    n = createNode(val);

    if (n == NULL)
        return;

    n->next = t->next;
    t->next = n;

    printf("Node inserted successfully\n");
}
void deleteBeg()
{
    struct Node *t;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    t = head;
    head = head->next;

    free(t);

    printf("Node deleted successfully\n");
}
void deleteEnd()
{
    struct Node *t;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    if (head->next == NULL)
    {
        free(head);
        head = NULL;

        printf("Node deleted successfully\n");
        return;
    }

    t = head;

    while (t->next->next != NULL)
    {
        t = t->next;
    }

    free(t->next);
    t->next = NULL;

    printf("Node deleted successfully\n");
}
void deletePos(int pos)
{
    struct Node *t, *del;
    int i;

    if (pos < 1 || head == NULL)
    {
        printf("Invalid position or empty list\n");
        return;
    }

    if (pos == 1)
    {
        deleteBeg();
        return;
    }

    t = head;
    i = 1;

    while (t != NULL && t->next != NULL && i < pos - 1)
    {
        t = t->next;
        i++;
    }

    if (t == NULL || t->next == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    del = t->next;
    t->next = del->next;

    free(del);

    printf("Node deleted successfully\n");
}
void display()
{
    struct Node *t;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    t = head;

    printf("Linked List:\n");

    while (t != NULL)
    {
        printf("%d -> ", t->data);
        t = t->next;
    }

    printf("NULL\n");
}
void search(int key)
{
    struct Node *t;
    int pos = 1, found = 0;

    t = head;

    while (t != NULL)
    {
        if (t->data == key)
        {
            printf("Element found at position %d\n", pos);
            found = 1;
        }

        t = t->next;
        pos++;
    }

    if (found == 0)
    {
        printf("Element not found\n");
    }
}
int main()
{
    int ch, val, pos;

    clrscr();

    do
    {
        printf("\n----- LINKED LIST MENU -----\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete from Beginning\n");
        printf("5. Delete from End\n");
        printf("6. Delete from Position\n");
        printf("7. Display\n");
        printf("8. Search\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertBeg(val);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertEnd(val);
                break;

            case 3:
                printf("Enter position: ");
                scanf("%d", &pos);

                printf("Enter value: ");
                scanf("%d", &val);

                insertPos(val, pos);
                break;

            case 4:
                deleteBeg();
                break;

            case 5:
                deleteEnd();
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);

                deletePos(pos);
                break;

            case 7:
                display();
                break;

            case 8:
                printf("Enter element to search: ");
                scanf("%d", &val);

                search(val);
                break;

            case 9:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (ch != 9);
    while (head != NULL)
    {
        struct Node *t = head;
        head = head->next;
        free(t);
    }
    getch();
    return 0;
}
