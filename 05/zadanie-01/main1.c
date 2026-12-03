#include <stdio.h>

int odwroc(int x)
{
    int wynik = 0;
    while (x > 0)
    {
        wynik = wynik * 10 + x % 10;
        x = x / 10;
    }
    return wynik;
}

int main(void)
{
    int a, b;

    printf("Podaj dwie liczby: ");
    scanf("%d %d", &a, &b);

    if (odwroc(a) == b)
        printf("Liczby sa lustrzane.\n");
    else
        printf("Liczby nie sa lustrzane.\n");

    return 0;
}