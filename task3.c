#include <stdio.h>
#include <stdlib.h>

// Function to add a number to the dynamic list
int addNumber(int **list, size_t *size, size_t *capacity, int number)
{
    if (*size == *capacity)
    {
        size_t newCapacity = (*capacity == 0) ? 2 : *capacity * 2;

        // Check for memory size overflow
        if (newCapacity < *capacity ||
            newCapacity > (size_t)-1 / sizeof(int))
        {
            printf("List size limit reached!\n");
            return 0;
        }

        int *temp;

        if (*capacity == 0)
        {
            temp = malloc(newCapacity * sizeof(int));
        }
        else
        {
            temp = realloc(*list, newCapacity * sizeof(int));
        }

        if (temp == NULL)
        {
            printf("Memory allocation failed!\n");
            return 0;
        }

        *list = temp;
        *capacity = newCapacity;

        printf("Memory increased to %zu numbers.\n", *capacity);
    }

    (*list)[*size] = number;
    (*size)++;

    return 1;
}

// Function to display the list
void displayList(int *list, size_t size)
{
    if (size == 0)
    {
        printf("\nThe list is empty!\n");
        return;
    }

    printf("\nNumbers in the list:\n");

    for (size_t i = 0; i < size; i++)
    {
        printf("%d ", list[i]);
    }

    printf("\nTotal numbers: %zu\n", size);
}

// Main function
int main()
{
    int *list = NULL;
    size_t size = 0;
    size_t capacity = 0;
    int choice, number;

    while (1)
    {
        printf("\n===== DYNAMIC NUMBER LIST =====\n");
        printf("1. Add number\n");
        printf("2. Display numbers\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("Enter a number: ");

                if (scanf("%d", &number) != 1)
                {
                    printf("Invalid number!\n");
                    goto cleanup;
                }

                if (addNumber(&list, &size, &capacity, number))
                {
                    printf("Number added successfully!\n");
                }
                break;

            case 2:
                displayList(list, size);
                break;

            case 3:
                printf("Exiting program...\n");
                goto cleanup;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

cleanup:
    free(list);
    list = NULL;

    printf("Memory released successfully.\n");

    return 0;
}