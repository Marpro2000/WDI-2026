#include <stdio.h>

int main()
{
    int n, cel, k, i, poz, licz, zostalo;
    int jest[31], kolej[31];
    printf("Podaj n i cel: ");
    scanf("%d %d", &n, &cel);
    for (k = 1; k <= n; k++)
    {
        for (i = 1; i <= n; i++)
            jest[i] = 1;
        zostalo = n;
        poz = 1;
        while (zostalo > 1)
        {
            licz = 1;
            while (licz < k)
            {
                poz++;
                if (poz > n)
                    poz = 1;
                if (jest[poz])
                    licz++;
            }
            jest[poz] = 0;
            kolej[n - zostalo] = poz;
            zostalo--;
            while (!jest[poz])
            {
                poz++;
                if (poz > n)
                    poz = 1;
            }
        }
        if (poz == cel)
        {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (i = 0; i < n - 1; i++)
                printf(" %d", kolej[i]);
            printf("\nPozostaje: %d\n", cel);
            return 0;
        }
    }
    printf("brak\n");
    return 0;
}
