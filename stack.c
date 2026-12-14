#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
int IsEmpty(int top)
{
    if (top == -1)
        return 1;
    else
        return 0;
}
int IsFull(int top, int n)
{
    if (top == n - 1)
        return 1;
    else
        return 0;
}
int push(int stack[], int top, int item, int n)
{
    if (IsFull(top, n))
    {
        printf("Stack is Full\n");
    }
    else
    {
        top = top + 1;
        stack[top] = item;
        printf("%d pushed successfully\n", item);
    }

    return top;
}
int pop(int stack[], int top)
{
    if (IsEmpty(top))
    {
        printf("Stack is Empty\n");
    }
    else
    {
        printf("Deleted element = %d\n", stack[top]);
        top = top - 1;
    }

    return top;
}
void Top(int stack[], int top)
{
    if (IsEmpty(top))
        printf("Stack is Empty\n");
    else
        printf("Top element = %d\n", stack[top]);
}
void Display(int stack[], int top)
{
    int i;

    if (IsEmpty(top))
    {
        printf("Stack is Empty\n");
    }
    else
    {
        printf("Stack elements are:\n");

        for (i = top; i >= 0; i--)
        {
            printf("%d\n", stack[i]);
        }
    }
}
int main()
{
    int *stack;
    int n, top = -1;
    int ch, item;

    clrscr();

    printf("Enter size of stack: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid stack size\n");
        getch();
        return 0;
    }
    stack = (int *)malloc(n * sizeof(int));

    if (stack == NULL)
    {
        printf("Memory allocation failed\n");
        getch();
        return 0;
    }
    do
    {
        printf("\n------ STACK MENU ------");
        printf("\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Top");
        printf("\n4. IsEmpty");
        printf("\n5. IsFull");
        printf("\n6. Display");
        printf("\n7. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &ch);
        switch (ch)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &item);

                top = push(stack, top, item, n);
                break;

            case 2:
                top = pop(stack, top);
                break;

            case 3:
                Top(stack, top);
                break;

            case 4:
                if (IsEmpty(top))
                    printf("Stack is Empty\n");
                else
                    printf("Stack is Not Empty\n");
                break;

            case 5:
                if (IsFull(top, n))
                    printf("Stack is Full\n");
                else
                    printf("Stack is Not Full\n");
                break;

            case 6:
                Display(stack, top);
                break;

            case 7:
                printf("Exiting...");
                break;

            default:
                printf("Invalid Choice\n");
        }
    } while (ch != 7);
    free(stack);
    getch();
    return 0;
}
