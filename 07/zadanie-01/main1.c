#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int sekret, x, proby = 0;
    srand((unsigned)time(NULL));
    sekret = rand() % 100 + 1;
    while (1)
    {
        printf("Podaj liczbe: ");
        scanf("%d", &x);
        if (x < 1 || x > 100)
        {
            printf("liczba poza zakresem\n");
            continue;
        }
        proby++;
        if (x < sekret)
            printf("wieksza\n");
        else if (x > sekret)
            printf("mniejsza\n");
        else
        {
            printf("trafiono; liczba prob: %d\n", proby);
            break;
        }
    }
    return 0;
}
