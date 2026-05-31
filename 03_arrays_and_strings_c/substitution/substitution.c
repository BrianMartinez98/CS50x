#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool has_repeated_letters(string text);
string encrypt_code(string key, string text);

int main(int argc, string argv[])
{
    string key = "";
    if (argc == 2)
    {
        if (strlen(argv[1]) == 26)
        {
            for (int i = 0; i < 26; i++)
            {
                if (!isalpha(argv[1][i]))
                {
                    printf("Not a valid lenght!\n");
                    return 1;
                }
            }
            key = argv[1];
        }
        else
        {
            printf("Not a valid lenght!\n");
            return 1;
        }
    }
    else
    {
        printf("Not a valid number of arguments!\n");
        return 1;
    }
    int n = strlen(key);
    string lower_key = (string) malloc(n + 1);
    for (int i = 0; i < n; i++)
    {
        if (isalpha(key[i]))
            lower_key[i] = tolower(key[i]);
    }
    lower_key[n + 1] = '\0';
    if (has_repeated_letters(lower_key) == false)
        printf("ciphertext: %s\n", encrypt_code(lower_key, get_string("plaintext: ")));
    else
    {
        printf("Not a valid number of arguments!\n");
        return 1;
    }
    return 0;
}

bool has_repeated_letters(string text)
{
    bool letters[26] = {false};

    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            char lowercase_letter = tolower(text[i]);
            int index = lowercase_letter - 'a';
            if (letters[index])
                return true;
            letters[index] = true;
        }
    }
    return false;
}

string encrypt_code(string key, string text)
{
    int n = strlen(text);
    string cipher = (string) malloc(n + 1);
    for (int i = 0; i < n; i++)
    {
        if (isalpha(text[i]))
        {
            if (isupper(text[i]))
                cipher[i] = toupper(key[tolower(text[i]) - 'a']);
            else
                cipher[i] = key[tolower(text[i]) - 'a'];
        }
        else
            cipher[i] = text[i];
    }
    return cipher;
}
