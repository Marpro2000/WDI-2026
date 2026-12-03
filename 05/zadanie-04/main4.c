#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char slowo[21];
    int i, licznik = 0;

    printf("Podaj slowo: ");
    scanf("%20s", slowo);

    for (i = 0; slowo[i] != '\0'; i++)
    {
        char c = tolower(slowo[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y')
            licznik++;
    }

    printf("Liczba samoglosek: %d\n", licznik);

    return 0;
}