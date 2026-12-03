#include <stdio.h>

int main(void)
{
    int liczba, i = 0, j = 0;
    char tmp[12], napis[12];

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    if (liczba < 0)
    {
        napis[j++] = '-';
        liczba = -liczba;
    }

    do
    {
        tmp[i++] = '0' + liczba % 10;
        liczba = liczba / 10;
    } while (liczba > 0);

    while (i > 0)
        napis[j++] = tmp[--i];
    napis[j] = '\0';

    printf("Napis: %s\n", napis);

    return 0;
}