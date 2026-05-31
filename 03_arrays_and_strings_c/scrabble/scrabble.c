#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int get_value(string s)
{
    int m = 0;
    int c = 0;
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (!isalpha(s[i]))
            ;
        else
        {
            c = toupper(s[i]);
            if (c == 'A' || c == 'E' || c == 'I' || c == 'L' || c == 'N' || c == 'O' || c == 'R' ||
                c == 'S' || c == 'T' || c == 'U')
                m += 1;
            else if (c == 'D' || c == 'G')
                m += 2;
            else if (c == 'B' || c == 'C' || c == 'M' || c == 'P')
                m += 3;
            else if (c == 'F' || c == 'H' || c == 'V' || c == 'W' || c == 'Y')
                m += 4;
            else if (c == 'K')
                m += 5;
            else if (c == 'J' || c == 'X')
                m += 8;
            else
                m += 10;
        }
    }
    return m;
}

int main(void)
{
    string p1 = get_string("Player 1: ");
    string p2 = get_string("Player 2: ");

    int n = get_value(p1);
    int m = get_value(p2);

    if (n > m)
        printf("Player 1 wins!\n");
    else if (n < m)
        printf("Player 2 wins!\n");
    else
        printf("Tie!\n");
}
