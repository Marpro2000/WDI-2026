#include <stdio.h>

#define MAX 100

void zlicz(const char wyraz[], int licznik[])
{
    for (int i = 0; i < 26; i++)
        licznik[i] = 0;

    for (int i = 0; wyraz[i] != '\0'; i++)
    {
        char c = wyraz[i];
        if (c >= 'A' && c <= 'Z')
            c = c + 32;
        if (c >= 'a' && c <= 'z')
            licznik[c - 'a']++;
    }
}

int main(void)
{
    char wyraz1[MAX], wyraz2[MAX];
    int licznik1[26], licznik2[26];
    int anagram = 1;

    printf("Podaj pierwszy wyraz: ");
    scanf("%99s", wyraz1);
    printf("Podaj drugi wyraz: ");
    scanf("%99s", wyraz2);

    zlicz(wyraz1, licznik1);
    zlicz(wyraz2, licznik2);

    for (int i = 0; i < 26; i++)
    {
        if (licznik1[i] != licznik2[i])
        {
            anagram = 0;
            break;
        }
    }

    if (anagram)
        printf("Wyrazy sa anagramami.\n");
    else
        printf("Wyrazy nie sa anagramami.\n");

    return 0;
}