#include <cs50.h>
#include <stdio.h>

int main()
{
    long x = 0;
    long y = 0;

    while (true)
    {
        x = get_long("Number: ");
        if (x != 0)
            break;
    }
    int i = 0;
    long z = 0;
    long x1 = x;
    while (x1 > 0)
    {
        if (i == 0)
        {
            x1 = x1 / 10;
            y = x1 % 10;
            if (y * 2 >= 10)
            {
                z += y * 2 / 10;
                z += y * 2 % 10;
            }
            else
                z += y * 2;
            i++;
        }
        else
        {
            x1 = x1 / 100;
            y = x1 % 10;
            if (y * 2 >= 10)
            {
                z += y * 2 / 10;
                z += y * 2 % 10;
            }
            else
                z += y * 2;
        }
    }
    long x2 = x;
    i = 0;
    while (x2 > 0)
    {
        if (i == 0)
        {
            y = x2 % 10;
            x2 = x2 / 100;
            z += y;
            i++;
        }
        else
        {
            y = x2 % 10;
            x2 = x2 / 100;
            z += y;
        }
    }
    if (z % 10 == 0)
    {
        if (x / 10000000000000 == 34 || x / 10000000000000 == 37)
            printf("AMEX\n");
        else if (x / 100000000000000 <= 55 && x / 100000000000000 >= 51)
            printf("MASTERCARD\n");
        else if (x / 1000000000000000 == 4 || x / 1000000000000 == 4)
            printf("VISA\n");
        else
            printf("INVALID\n");
    }
    else
        printf("INVALID\n");
    return 0;
}
