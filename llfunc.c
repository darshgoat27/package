#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
struct Node
{
    int data;
    struct Node *link;
};
struct Node* CreateNode(int value)
{
    struct Node *temp;

    temp = (struct Node*)malloc(sizeof(struct Node));

    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }

    temp->data = value;
    temp->link = NULL;

    return temp;
}
struct Node* InsertAtEnd(struct Node *head, int value)
{
    struct Node *newNode, *ptr;

    newNode = CreateNode(value);

    if (newNode == NULL)
        return head;

    if (head == NULL)
        return newNode;

    ptr = head;

    while (ptr->link != NULL)
    {
        ptr = ptr->link;
    }

    ptr->link = newNode;

    return head;
}
void Display(struct Node *head)
{
    struct Node *ptr;

    if (head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    ptr = head;

    while (ptr != NULL)
    {
        printf("%d", ptr->data);

        if (ptr->link != NULL)
            printf(" -> ");

        ptr = ptr->link;
    }

    printf(" -> NULL\n");
}
struct Node* ReverseLL(struct Node *Head)
{
    struct Node *Current, *prev, *next;

    Current = Head;
    prev = NULL;

    while (Current != NULL)
    {
        next = Current->link;
        Current->link = prev;
        prev = Current;
        Current = next;
    }

    Head = prev;

    return Head;
}
struct Node* Merge_Sort_LL(struct Node *Head1,struct Node *Head2)
{
    struct Node *Temp1, *Temp2;
    struct Node *dummyNode, *Temp, *Ptr;

    Temp1 = Head1;
    Temp2 = Head2;

    dummyNode = CreateNode(-1);

    if (dummyNode == NULL)
        return Head1;

    Temp = dummyNode;

    while (Temp1 != NULL && Temp2 != NULL)
    {
        if (Temp1->data < Temp2->data)
        {
            Temp->link = Temp1;
            Temp = Temp1;
            Temp1 = Temp1->link;
        }
        else
        {
            Temp->link = Temp2;
            Temp = Temp2;
            Temp2 = Temp2->link;
        }
    }

    if (Temp1 != NULL)
        Temp->link = Temp1;
    else
        Temp->link = Temp2;

    Ptr = dummyNode->link;

    free(dummyNode);

    return Ptr;
}
int FindingLoop(struct Node *Head)
{
    struct Node *Slow, *Fast;

    Slow = Head;
    Fast = Head;

    while (Fast != NULL && Fast->link != NULL)
    {
        Slow = Slow->link;
        Fast = Fast->link->link;

        if (Slow == Fast)
            return 1;
    }

    return 0;
}
struct Node* ConcatenateLL(struct Node *Head1,struct Node *Head2)
{
    struct Node *Ptr;

    if (Head1 == NULL)
        return Head2;

    Ptr = Head1;

    while (Ptr->link != NULL)
    {
        Ptr = Ptr->link;
    }

    Ptr->link = Head2;

    return Head1;
}
void SplitLL(struct Node *Head,
             struct Node **HeadA,
             struct Node **HeadB)
{
    struct Node *ptr;
    int index = 0;

    ptr = Head;

    *HeadA = NULL;
    *HeadB = NULL;

    while (ptr != NULL)
    {
        if (index % 2 == 0)
            *HeadA = InsertAtEnd(*HeadA, ptr->data);
        else
            *HeadB = InsertAtEnd(*HeadB, ptr->data);

        ptr = ptr->link;
        index++;
    }
}
struct Node* ReadList(int n)
{
    struct Node *head;
    int val, i;

    head = NULL;

    for (i = 0; i < n; i++)
    {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &val);

        head = InsertAtEnd(head, val);
    }

    return head;
}
void FreeList(struct Node *head)
{
    struct Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->link;
        free(temp);
    }
}
int main()
{
    struct Node *list1, *list2, *result;
    struct Node *headA, *headB;

    int choice, n1, n2, hasLoop;

    list1 = NULL;
    list2 = NULL;
    result = NULL;

    clrscr();

    do
    {
        printf("\n===== LINKED LIST OPERATIONS =====\n");

        printf("\n1. Create List 1");
        printf("\n2. Create List 2");
        printf("\n3. Display List 1");
        printf("\n4. Display List 2");
        printf("\n5. Concatenate Lists");
        printf("\n6. Split List 1");
        printf("\n7. Reverse List 1");
        printf("\n8. Merge Sorted Lists");
        printf("\n9. Find Loop");
        printf("\n0. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("How many elements in List 1? ");
                scanf("%d", &n1);

                if (n1 < 0)
                {
                    printf("Invalid size\n");
                    break;
                }

                FreeList(list1);
                list1 = NULL;

                list1 = ReadList(n1);

                printf("List 1 created: ");
                Display(list1);
                break;

            case 2:
                printf("How many elements in List 2? ");
                scanf("%d", &n2);

                if (n2 < 0)
                {
                    printf("Invalid size\n");
                    break;
                }

                FreeList(list2);
                list2 = NULL;

                list2 = ReadList(n2);

                printf("List 2 created: ");
                Display(list2);
                break;

            case 3:
                printf("List 1: ");
                Display(list1);
                break;

            case 4:
                printf("List 2: ");
                Display(list2);
                break;

            case 5:
                if (list1 == NULL)
                {
                    printf("List 1 is empty.\n");
                    break;
                }

                list1 = ConcatenateLL(list1, list2);
                list2 = NULL;

                printf("Concatenated List: ");
                Display(list1);
                break;

            case 6:
                if (list1 == NULL)
                {
                    printf("List 1 is empty.\n");
                    break;
                }

                headA = NULL;
                headB = NULL;

                SplitLL(list1, &headA, &headB);

                printf("Split Part A: ");
                Display(headA);

                printf("Split Part B: ");
                Display(headB);

                FreeList(headA);
                FreeList(headB);
                break;

            case 7:
                if (list1 == NULL)
                {
                    printf("List 1 is empty.\n");
                    break;
                }

                list1 = ReverseLL(list1);

                printf("Reversed List 1: ");
                Display(list1);
                break;

            case 8:
                if (list1 == NULL || list2 == NULL)
                {
                    printf("Both lists must be created first.\n");
                    break;
                }

                printf("Note: Both lists must be sorted.\n");

                result = Merge_Sort_LL(list1, list2);

                list1 = result;
                list2 = NULL;

                printf("Merged Sorted List: ");
                Display(list1);
                break;

            case 9:
                if (list1 == NULL)
                {
                    printf("List 1 is empty.\n");
                    break;
                }

                hasLoop = FindingLoop(list1);

                if (hasLoop)
                    printf("Loop detected in List 1.\n");
                else
                    printf("No loop found in List 1.\n");

                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);
    FreeList(list1);
    FreeList(list2);
    getch();
    return 0;
}
