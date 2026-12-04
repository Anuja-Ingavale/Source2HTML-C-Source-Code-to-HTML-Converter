#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int main()
{
    int a = 10, b = 20;
    float result = 15.5;
    char ch = 'A';

    // Single line comment
    /* Multi-line
       comment */

    printf("Hello World\n");
    printf("Name:\tAnuja");
    printf("He said: \"Welcome!\"");
    printf("Path: C:\\Program Files");

    if (a < b && b > 0)
    {
        printf("A is smaller\n");
    }
    else
    {
        printf("A is greater\n");
    }

    for (int i = 0; i < 5; i++)
    {
        printf("Value = %d\n", i);
    }

    while (a > 0)
    {
        a--;
    }

    switch (ch)
    {
        case 'A':
            printf("Character A\n");
            break;

        default:
            printf("Other character\n");
    }

    result = (float)a / b;

    printf("Result = %.2f\n", result);

    return 0;
}