#include <stdio.h>

int main()
{
    int odw[4] = {1, 3, 9, 27};
    int m, a, b, c, d, i, lewa, prawa, uzyte;
    int ust[4], naj[4], najuzyte = 10;
    printf("Podaj mase: ");
    scanf("%d", &m);
    for (a = 0; a < 3; a++)
    for (b = 0; b < 3; b++)
    for (c = 0; c < 3; c++)
    for (d = 0; d < 3; d++)
    {
        ust[0] = a;
        ust[1] = b;
        ust[2] = c;
        ust[3] = d;
        lewa = m;
        prawa = 0;
        uzyte = 0;
        for (i = 0; i < 4; i++)
        {
            if (ust[i] == 1)
            {
                lewa += odw[i];
                uzyte++;
            }
            if (ust[i] == 2)
            {
                prawa += odw[i];
                uzyte++;
            }
        }
        if (lewa == prawa && uzyte < najuzyte)
        {
            najuzyte = uzyte;
            for (i = 0; i < 4; i++)
                naj[i] = ust[i];
        }
    }
    printf("Lewa:");
    uzyte = 0;
    for (i = 0; i < 4; i++)
        if (naj[i] == 1)
        {
            printf(" %d", odw[i]);
            uzyte++;
        }
    if (uzyte == 0)
        printf(" brak");
    printf("\nPrawa:");
    uzyte = 0;
    for (i = 0; i < 4; i++)
        if (naj[i] == 2)
        {
            printf(" %d", odw[i]);
            uzyte++;
        }
    if (uzyte == 0)
        printf(" brak");
    printf("\nLiczba odwaznikow: %d\n", najuzyte);
    return 0;
}
