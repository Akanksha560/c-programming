
#include <stdio.h>

// Function to print multiplication table
void printTable(int n)
{
    if (n <= 0)
    {
        printf("Please enter a positive number for the table.\n");
        return;
    }

    printf("\nMultiplication Table of %d\n", n);

    for (int i = 1; i <= 10; i++)
    {
        printf("%d x %d = %d\n", n, i, n * i);
    }
}

// Function to print star pattern
void printStarPattern(int n)
{
    if (n <= 0)
    {
        printf("Please enter a positive size for the star pattern.\n");
        return;
    }

    printf("\nStar Pattern:\n");

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            printf("* ");
        }
        printf("\n");
    }
}

// Main function
int main()
{
    int size;

    printf("Enter a positive number: ");
    scanf("%d", &size);

    if (size <= 0)
    {
        printf("Invalid input! Zero and negative numbers are not allowed.\n");
    }
    else
    {
        printTable(size);
        printStarPattern(size);
    }

    return 0;
}
