#include <stdio.h>

int main(void)
{
    int tab[4][4], i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
        {
            printf("tab[%d][%d] = ", i, j);
            scanf("%d", &tab[i][j]);
        }

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
            printf("%5d", tab[i][j]);
        printf("\n");
    }

    return 0;
}