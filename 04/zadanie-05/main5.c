#include <stdio.h>

#define MAX 100

int czy_liczba(const char s[])
{
    int i = 0;

    if (s[0] == '-' || s[0] == '+')
        i = 1;

    if (s[i] == '\0')
        return 0;

    for (; s[i] != '\0'; i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return 0;
    }

    return 1;
}

int na_int(const char s[])
{
    int i = 0;
    int znak = 1;
    int wynik = 0;

    if (s[0] == '-')
    {
        znak = -1;
        i = 1;
    }
    else if (s[0] == '+')
    {
        i = 1;
    }

    for (; s[i] != '\0'; i++)
        wynik = wynik * 10 + (s[i] - '0');

    return znak * wynik;
}

int main(void)
{
    char s[MAX];

    printf("Podaj ciag znakow: ");
    scanf("%99s", s);

    if (czy_liczba(s))
    {
        int liczba = na_int(s);
        printf("To jest liczba calkowita: %d\n", liczba);
    }
    else
    {
        printf("To nie jest liczba calkowita.\n");
    }

    return 0;
}