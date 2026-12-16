#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char kod[6], p[6];
    int liczba, i, j, x, y, proby = 0;
    int uk[4], up[4];
    srand((unsigned)time(NULL));
    liczba = rand() % 10000;
    sprintf(kod, "%04d", liczba);
    while (1)
    {
        printf("Podaj kod: ");
        scanf("%4s", p);
        proby++;
        x = 0;
        y = 0;
        for (i = 0; i < 4; i++)
        {
            uk[i] = 0;
            up[i] = 0;
        }
        for (i = 0; i < 4; i++)
        {
            if (p[i] == kod[i])
            {
                x++;
                uk[i] = 1;
                up[i] = 1;
            }
        }
        for (i = 0; i < 4; i++)
        {
            if (up[i])
                continue;
            for (j = 0; j < 4; j++)
            {
                if (!uk[j] && p[i] == kod[j])
                {
                    y++;
                    uk[j] = 1;
                    break;
                }
            }
        }
        printf("%d | %d\n", x, y);
        if (x == 4)
        {
            printf("Wygrana w %d probach\n", proby);
            break;
        }
    }
    return 0;
}
