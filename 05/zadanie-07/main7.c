#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int tab[10][10][10], w, i, j;

    srand(time(NULL));

    for (w = 0; w < 10; w++)
        for (i = 0; i < 10; i++)
            for (j = 0; j < 10; j++)
                tab[w][i][j] = rand() % 10;

    for (w = 0; w < 10; w++)
    {
        printf("Warstwa %d:\n", w + 1);
        for (i = 0; i < 10; i++)
        {
            printf("|");
            for (j = 0; j < 10; j++)
                printf(" %d |", tab[w][i][j]);
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}