#include <stdio.h>

int main(void)
{
    int liczba, x, suma = 0, iloczyn = 1;

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    x = liczba;
    do
    {
        suma = suma + x % 10;
        iloczyn = iloczyn * (x % 10);
        x = x / 10;
    } while (x > 0);

    if (suma == liczba && iloczyn == liczba)
        printf("Spelnia oba warunki\n");
    else if (suma == liczba)
        printf("Spelnia warunek I\n");
    else if (iloczyn == liczba)
        printf("Spelnia warunek II\n");
    else
        printf("Nie spelnia zadnego warunku\n");

    return 0;
}