#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int tab[3][3][3][3][3];
    int a, b, c, d, e, opcja;

    srand(time(NULL));

    for (a = 0; a < 3; a++)
        for (b = 0; b < 3; b++)
            for (c = 0; c < 3; c++)
                for (d = 0; d < 3; d++)
                    for (e = 0; e < 3; e++)
                        tab[a][b][c][d][e] = rand() % 10;

    do
    {
        printf("\n1 - wyswietl kostke\n2 - edytuj wartosc\n0 - koniec\nWybor: ");
        if (scanf("%d", &opcja) != 1)
            break;

        if (opcja == 1)
        {
            printf("Podaj ZBIOR, ZESTAW i KOSTKE (1-3): ");
            scanf("%d %d %d", &a, &b, &c);
            for (d = 0; d < 3; d++)
            {
                printf("WARSTWA %d: |", d + 1);
                for (e = 0; e < 3; e++)
                    printf(" %d |", tab[a - 1][b - 1][c - 1][d][e]);
                printf("\n");
            }
        }
        else if (opcja == 2)
        {
            printf("Podaj ZBIOR, ZESTAW, KOSTKE, WARSTWE i WIERSZ (1-3): ");
            scanf("%d %d %d %d %d", &a, &b, &c, &d, &e);
            printf("Nowa wartosc: ");
            scanf("%d", &tab[a - 1][b - 1][c - 1][d - 1][e - 1]);
        }
    } while (opcja != 0);

    return 0;
}