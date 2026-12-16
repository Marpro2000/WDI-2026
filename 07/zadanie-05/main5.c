#include <stdio.h>

int main()
{
    int n, i, maska, ile, suma, cala = 0;
    int t[13];
    printf("Podaj n: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &t[i]);
        cala += t[i];
    }
    int najlepsza = -1;
    for (maska = 0; maska < (1 << n); maska++)
    {
        if (!(maska & 1))
            continue;
        ile = 0;
        suma = 0;
        for (i = 0; i < n; i++)
            if (maska & (1 << i))
            {
                ile++;
                suma += t[i];
            }
        if (ile != n / 2 || 2 * suma != cala)
            continue;
        if (najlepsza == -1)
            najlepsza = maska;
        else
        {
            for (i = 0; i < n; i++)
            {
                int a = (maska >> i) & 1, b = (najlepsza >> i) & 1;
                if (a != b)
                {
                    if (a)
                        najlepsza = maska;
                    break;
                }
            }
        }
    }
    if (najlepsza == -1)
        printf("brak\n");
    else
    {
        for (i = 0; i < n; i++)
            if (najlepsza & (1 << i))
                printf("%d ", i + 1);
        printf("\n");
    }
    return 0;
}
