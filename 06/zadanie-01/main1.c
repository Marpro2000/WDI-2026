#include <stdio.h>

#define MAX 6

void wczytaj_rozmiar(int *w, int *k)
{
    do
    {
        printf("Podaj liczbe wierszy i kolumn (1-6): ");
        scanf("%d %d", w, k);
    } while (*w < 1 || *w > MAX || *k < 1 || *k > MAX);
}

void wczytaj_macierz(int m[MAX][MAX], int w, int k)
{
    for (int i = 0; i < w; i++)
        for (int j = 0; j < k; j++)
        {
            printf("m[%d][%d] = ", i + 1, j + 1);
            scanf("%d", &m[i][j]);
        }
}

void wyswietl_macierz(int m[MAX][MAX], int w, int k)
{
    for (int i = 0; i < w; i++)
    {
        for (int j = 0; j < k; j++)
            printf("%6d", m[i][j]);
        printf("\n");
    }
}

int mnoz(int a[MAX][MAX], int wa, int ka, int b[MAX][MAX], int wb, int kb, int c[MAX][MAX])
{
    if (ka != wb)
        return -1;

    for (int i = 0; i < wa; i++)
        for (int j = 0; j < kb; j++)
        {
            c[i][j] = 0;
            for (int x = 0; x < ka; x++)
                c[i][j] += a[i][x] * b[x][j];
        }

    return 0;
}

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX];
    int wa, ka, wb, kb, dalej;

    do
    {
        printf("\nMacierz A\n");
        wczytaj_rozmiar(&wa, &ka);
        wczytaj_macierz(a, wa, ka);

        printf("\nMacierz B\n");
        wczytaj_rozmiar(&wb, &kb);
        wczytaj_macierz(b, wb, kb);

        printf("\nA:\n");
        wyswietl_macierz(a, wa, ka);
        printf("B:\n");
        wyswietl_macierz(b, wb, kb);

        if (mnoz(a, wa, ka, b, wb, kb, c) == -1)
            printf("Mnozenie niemozliwe: liczba kolumn A musi byc rowna liczbie wierszy B\n");
        else
        {
            printf("A * B:\n");
            wyswietl_macierz(c, wa, kb);
        }

        printf("\nCzy liczyc dalej? (1 - tak, 0 - nie): ");
        if (scanf("%d", &dalej) != 1)
            dalej = 0;
    } while (dalej == 1);

    return 0;
}