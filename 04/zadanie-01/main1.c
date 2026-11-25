#include <stdio.h>

#define N 10

void zamien(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int podziel(int tab[], int lewy, int prawy)
{
    int pivot = tab[prawy];
    int i = lewy - 1;
    for (int j = lewy; j < prawy; j++)
    {
        if (tab[j] <= pivot)
        {
            i++;
            zamien(&tab[i], &tab[j]);
        }
    }
    zamien(&tab[i + 1], &tab[prawy]);
    return i + 1;
}

void quick_sort(int tab[], int lewy, int prawy)
{
    if (lewy < prawy)
    {
        int p = podziel(tab, lewy, prawy);
        quick_sort(tab, lewy, p - 1);
        quick_sort(tab, p + 1, prawy);
    }
}

int main(void)
{
    int tab[N];

    printf("Podaj %d liczb calkowitych:\n", N);
    for (int i = 0; i < N; i++)
    {
        printf("tab[%d] = ", i);
        scanf("%d", &tab[i]);
    }

    quick_sort(tab, 0, N - 1);

    printf("Posortowana tablica:\n");
    for (int i = 0; i < N; i++)
        printf("%d ", tab[i]);
    printf("\n");

    return 0;
}