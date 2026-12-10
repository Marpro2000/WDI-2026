#include <stdio.h>

int main(void)
{
    int t[3][3], i, j;

    printf("Podaj 9 liczb:\n");
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            scanf("%d", &t[i][j]);

    printf("\nTranspozycja:\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
            printf("%5d", t[j][i]);
        printf("\n");
    }

    return 0;
}