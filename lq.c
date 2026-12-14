#include <stdio.h>
#include <conio.h>

#define MAX 100

int queue[MAX];
int front = -1, rear = -1;
int size;
void Enqueue(int x)
{
    if (rear == size - 1)
    {
        printf("Queue Overflow\n");
    }
    else
    {
        if (front == -1)
            front = 0;

        rear++;
        queue[rear] = x;

        printf("%d inserted successfully\n", x);
    }
}
void Dequeue()
{
    if (front == -1)
    {
        printf("Queue Underflow\n");
    }
    else
    {
        printf("Deleted element = %d\n", queue[front]);

        if (front == rear)
            front = rear = -1;
        else
            front++;
    }
}
void Display()
{
    int i;

    if (front == -1)
    {
        printf("Queue is Empty\n");
    }
    else
    {
        printf("Queue elements:\n");

        for (i = front; i <= rear; i++)
        {
            printf("%d ", queue[i]);
        }

        printf("\n");
    }
}
int main()
{
    int ch, x;

    clrscr();

    printf("Enter Queue Size: ");
    scanf("%d", &size);

    if (size <= 0 || size > MAX)
    {
        printf("Invalid Size\n");
        getch();
        return 0;
    }

    do
    {
        printf("\n----- LINEAR QUEUE MENU -----\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter Element: ");
                scanf("%d", &x);
                Enqueue(x);
                break;

            case 2:
                Dequeue();
                break;

            case 3:
                Display();
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }
    } while (ch != 4);
    getch();
    return 0;
}
