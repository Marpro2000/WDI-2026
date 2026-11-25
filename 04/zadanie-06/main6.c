#include <stdio.h>
#include <string.h>

#define MAX 1000

void szyfruj(char tekst[], int klucz)
{
    klucz = ((klucz % 26) + 26) % 26;

    for (int i = 0; tekst[i] != '\0'; i++)
    {
        if (tekst[i] >= 'a' && tekst[i] <= 'z')
            tekst[i] = 'a' + (tekst[i] - 'a' + klucz) % 26;
        else if (tekst[i] >= 'A' && tekst[i] <= 'Z')
            tekst[i] = 'A' + (tekst[i] - 'A' + klucz) % 26;
    }
}

void deszyfruj(char tekst[], int klucz)
{
    szyfruj(tekst, -klucz);
}

void wyczysc_bufor(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void wczytaj_tekst(char tekst[])
{
    printf("Podaj tekst: ");
    fgets(tekst, MAX, stdin);
    tekst[strcspn(tekst, "\n")] = '\0';
}

int main(void)
{
    char tekst[MAX];
    int opcja;
    int klucz = 3;

    do
    {
        printf("\n--- SZYFR CEZARA (klucz: %d) ---\n", klucz);
        printf("1. Szyfruj\n");
        printf("2. Deszyfruj\n");
        printf("3. Zmien klucz\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");

        if (scanf("%d", &opcja) != 1)
        {
            wyczysc_bufor();
            opcja = -1;
            printf("Niepoprawny wybor.\n");
            continue;
        }
        wyczysc_bufor();

        switch (opcja)
        {
        case 1:
            wczytaj_tekst(tekst);
            szyfruj(tekst, klucz);
            printf("Zaszyfrowany: %s\n", tekst);
            break;
        case 2:
            wczytaj_tekst(tekst);
            deszyfruj(tekst, klucz);
            printf("Odszyfrowany: %s\n", tekst);
            break;
        case 3:
            printf("Podaj nowy klucz: ");
            if (scanf("%d", &klucz) != 1)
            {
                klucz = 3;
                printf("Niepoprawny klucz, ustawiono 3.\n");
            }
            wyczysc_bufor();
            break;
        case 0:
            printf("Koniec programu.\n");
            break;
        default:
            printf("Niepoprawny wybor.\n");
        }
    } while (opcja != 0);

    return 0;
}