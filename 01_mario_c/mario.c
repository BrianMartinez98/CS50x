#include <cs50.h>
#include <stdio.h>

int main()
{
    int x;

    x = 0;
    while (x < 1 || x > 8)
        x = get_int("height: ");
    static int y = 1;
    for (int i = 1; i <= x; i++)
    {
        for (int j = 0; j < x - y; j++)
            printf("%c", ' ');
        for (int j = 0; j < i; j++)
            printf("%c", '#');
        printf("  ");
        for (int j = 0; j < i; j++)
            printf("%c", '#');
        printf("\n");
        y++;
    }

    return 0;
}
