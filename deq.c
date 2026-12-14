
#include <stdio.h>
#include <conio.h>

#define MAX 100
int deque[MAX];
int front = -1, rear = -1;
int size;
void InsertFront(int x)
{
    if (front == 0)
    {
        printf("Deque Overflow\n");
    }
    else
    {
        if (front == -1)
            front = rear = 0;
        else
            front--;

        deque[front] = x;

        printf("%d inserted at Front\n", x);
    }
}
void InsertRear(int x)
{
    if (rear == size - 1)
    {
        printf("Deque Overflow\n");
    }
    else
    {
        if (front == -1)
            front = rear = 0;
        else
            rear++;

        deque[rear] = x;

        printf("%d inserted at Rear\n", x);
    }
}
void DeleteFront()
{
    if (front == -1)
    {
        printf("Deque Underflow\n");
    }
    else
    {
        printf("Deleted element = %d\n", deque[front]);

        if (front == rear)
            front = rear = -1;
        else
            front++;
    }
}
void DeleteRear()
{
    if (front == -1)
    {
        printf("Deque Underflow\n");
    }
    else
    {
        printf("Deleted element = %d\n", deque[rear]);

        if (front == rear)
            front = rear = -1;
        else
            rear--;
    }
}
void Display()
{
    int i;

    if (front == -1)
    {
        printf("Deque is Empty\n");
    }
    else
    {
        printf("Deque elements:\n");

        for (i = front; i <= rear; i++)
        {
            printf("%d ", deque[i]);
        }

        printf("\n");
    }
}
int main()
{
    int ch, x;

    clrscr();

    printf("Enter Deque Size: ");
    scanf("%d", &size);

    if (size <= 0 || size > MAX)
    {
        printf("Invalid Size\n");
        getch();
        return 0;
    }

    do
    {
        printf("\n----- DEQUE MENU -----\n");
        printf("1. Insert Front\n");
        printf("2. Insert Rear\n");
        printf("3. Delete Front\n");
        printf("4. Delete Rear\n");
        printf("5. Display\n");
        printf("6. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter Element: ");
                scanf("%d", &x);
                InsertFront(x);
                break;

            case 2:
                printf("Enter Element: ");
                scanf("%d", &x);
                InsertRear(x);
                break;

            case 3:
                DeleteFront();
                break;

            case 4:
                DeleteRear();
                break;

            case 5:
                Display();
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (ch != 6);
    getch();
    return 0;
}
