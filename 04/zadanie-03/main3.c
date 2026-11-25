#include <stdio.h>

#define MAX 1000

int main(void)
{
    char tekst[MAX];
    int licznik[26] = {0};

    printf("Podaj tekst: ");
    fgets(tekst, MAX, stdin);

    for (int i = 0; tekst[i] != '\0'; i++)
    {
        char c = tekst[i];
        if (c >= 'A' && c <= 'Z')
            c = c + 32;
        if (c >= 'a' && c <= 'z')
            licznik[c - 'a']++;
    }

    for (int i = 0; i < 26; i++)
    {
        if (licznik[i] > 0)
            printf("%c: %d\n", 'a' + i, licznik[i]);
    }

    return 0;
}