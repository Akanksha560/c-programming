
#include <stdio.h>

#define MAX 200

// Custom function to calculate string length
int myLength(char str[])
{
    int i = 0;

    while (str[i] != '\0')
    {
        i++;
    }

    return i;
}

// Function to count words
int countWords(char str[])
{
    int i = 0;
    int words = 0;
    int inWord = 0;

    while (str[i] != '\0')
    {
        if (str[i] != ' ' && str[i] != '\t' &&
            str[i] != '\n')
        {
            if (inWord == 0)
            {
                words++;
                inWord = 1;
            }
        }
        else
        {
            inWord = 0;
        }

        i++;
    }

    return words;
}

// Function to print reverse
void reverseString(char str[], int length)
{
    printf("Reversed sentence: ");

    for (int i = length - 1; i >= 0; i--)
    {
        printf("%c", str[i]);
    }

    printf("\n");
}

int main()
{
    char sentence[MAX];
    int length;

    printf("Enter a sentence: ");

    if (fgets(sentence, MAX, stdin) == NULL)
    {
        printf("Input error!\n");
        return 1;
    }

    length = myLength(sentence);

    // Remove newline if present
    if (length > 0 && sentence[length - 1] == '\n')
    {
        sentence[length - 1] = '\0';
        length--;
    }

    printf("\nSentence length: %d\n", length);
    printf("Word count: %d\n", countWords(sentence));

    reverseString(sentence, length);

    return 0;
}
