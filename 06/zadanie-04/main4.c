#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_W_DRUZYNIE 5
#define MAX_MECZOW 6

enum kategoria { TRAMPKARZ, JUNIOR, SENIOR };
enum stan_meczu { ZAPLANOWANY, ROZEGRANY, ODWOLANY };
enum rezultat { WYGRANA, PRZEGRANA, REMIS };

struct pilkarz
{
    char imie[30];
    char nazwisko[30];
    int wiek;
    enum kategoria kat;
    int druzyna;
    int zajety;
};

struct druzyna
{
    char nazwa[30];
    enum kategoria kat;
    int gracze[MAX_W_DRUZYNIE];
    int liczba;
};

struct wynik
{
    int gole1;
    int gole2;
};

union dane_meczu
{
    struct wynik wynik;
    char powod[50];
};

struct mecz
{
    int d1;
    int d2;
    enum stan_meczu stan;
    union dane_meczu dane;
};

struct liga
{
    int utworzona;
    enum kategoria kat;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    struct mecz mecze[MAX_MECZOW];
    int liczba_meczow;
};

struct pilkarz pilkarze[MAX_PILKARZY];
struct druzyna druzyny[MAX_DRUZYN];
int liczba_druzyn = 0;
struct liga liga;

const char *nazwa_kat(enum kategoria k)
{
    if (k == TRAMPKARZ)
        return "TRAMPKARZ";
    if (k == JUNIOR)
        return "JUNIOR";
    return "SENIOR";
}

const char *nazwa_stanu(enum stan_meczu s)
{
    if (s == ZAPLANOWANY)
        return "ZAPLANOWANY";
    if (s == ROZEGRANY)
        return "ROZEGRANY";
    return "ODWOLANY";
}

enum kategoria kat_z_wieku(int wiek)
{
    if (wiek <= 14)
        return TRAMPKARZ;
    if (wiek <= 18)
        return JUNIOR;
    return SENIOR;
}

void czysc_bufor(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int wczytaj_int(const char *tekst, int min, int max)
{
    int x, r;
    while (1)
    {
        printf("%s (%d-%d): ", tekst, min, max);
        r = scanf("%d", &x);
        if (r == EOF)
            exit(0);
        czysc_bufor();
        if (r == 1 && x >= min && x <= max)
            return x;
        printf("Niepoprawna wartosc.\n");
    }
}

void wczytaj_tekst(const char *tekst, char *cel, int rozmiar)
{
    printf("%s: ", tekst);
    if (fgets(cel, rozmiar, stdin) == NULL)
        exit(0);
    cel[strcspn(cel, "\n")] = '\0';
}

enum rezultat rezultat_pierwszej(struct mecz m)
{
    if (m.dane.wynik.gole1 > m.dane.wynik.gole2)
        return WYGRANA;
    if (m.dane.wynik.gole1 < m.dane.wynik.gole2)
        return PRZEGRANA;
    return REMIS;
}

void wypisz_pilkarza(int i)
{
    printf("%2d. %s %s, %d lat, %s", i + 1, pilkarze[i].imie, pilkarze[i].nazwisko,
           pilkarze[i].wiek, nazwa_kat(pilkarze[i].kat));
    if (pilkarze[i].druzyna != -1)
        printf(", druzyna: %s", druzyny[pilkarze[i].druzyna].nazwa);
    printf("\n");
}

void wypisz_druzyne(int i)
{
    printf("%d. %s (%s), pilkarzy: %d\n", i + 1, druzyny[i].nazwa, nazwa_kat(druzyny[i].kat), druzyny[i].liczba);
    for (int j = 0; j < druzyny[i].liczba; j++)
    {
        int p = druzyny[i].gracze[j];
        printf("   - %s %s\n", pilkarze[p].imie, pilkarze[p].nazwisko);
    }
}

void wypisz_mecz(int nr, struct mecz m)
{
    printf("%d. %s - %s: %s", nr, druzyny[m.d1].nazwa, druzyny[m.d2].nazwa, nazwa_stanu(m.stan));
    if (m.stan == ROZEGRANY)
    {
        enum rezultat r = rezultat_pierwszej(m);
        printf(", wynik %d:%d (%s: %s)", m.dane.wynik.gole1, m.dane.wynik.gole2, druzyny[m.d1].nazwa,
               r == WYGRANA ? "WYGRANA" : r == PRZEGRANA ? "PRZEGRANA" : "REMIS");
    }
    else if (m.stan == ODWOLANY)
        printf(", powod: %s", m.dane.powod);
    printf("\n");
}

void przyklad(void)
{
    struct pilkarz p = {"Jan", "Kowalski", 16, JUNIOR, 0, 1};
    struct druzyna d1 = {"Orly", JUNIOR, {0}, 1};
    struct druzyna d2 = {"Sokoly", JUNIOR, {0}, 0};
    struct mecz m1, m2;

    p.kat = kat_z_wieku(p.wiek);
    printf("\nPilkarz: %s %s, %d lat, %s\n", p.imie, p.nazwisko, p.wiek, nazwa_kat(p.kat));
    printf("Druzyna: %s (%s), pilkarzy: %d\n", d1.nazwa, nazwa_kat(d1.kat), d1.liczba);

    m1.stan = ROZEGRANY;
    m1.dane.wynik.gole1 = 3;
    m1.dane.wynik.gole2 = 1;
    m2.stan = ODWOLANY;
    strcpy(m2.dane.powod, "zla pogoda");

    printf("Mecz %s - %s: %s, wynik %d:%d\n", d1.nazwa, d2.nazwa, nazwa_stanu(m1.stan),
           m1.dane.wynik.gole1, m1.dane.wynik.gole2);
    printf("Mecz %s - %s: %s, powod: %s\n", d2.nazwa, d1.nazwa, nazwa_stanu(m2.stan), m2.dane.powod);
}

int wybierz_pilkarza(void)
{
    int jest = 0;
    for (int i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].zajety)
        {
            wypisz_pilkarza(i);
            jest = 1;
        }
    if (!jest)
    {
        printf("Brak pilkarzy.\n");
        return -1;
    }
    int nr = wczytaj_int("Numer pilkarza", 1, MAX_PILKARZY) - 1;
    if (!pilkarze[nr].zajety)
    {
        printf("Nie ma takiego pilkarza.\n");
        return -1;
    }
    return nr;
}

int wybierz_druzyne(void)
{
    if (liczba_druzyn == 0)
    {
        printf("Brak druzyn.\n");
        return -1;
    }
    for (int i = 0; i < liczba_druzyn; i++)
        printf("%d. %s (%s)\n", i + 1, druzyny[i].nazwa, nazwa_kat(druzyny[i].kat));
    return wczytaj_int("Numer druzyny", 1, liczba_druzyn) - 1;
}

void dodaj_pilkarza(void)
{
    int i = 0;
    while (i < MAX_PILKARZY && pilkarze[i].zajety)
        i++;
    if (i == MAX_PILKARZY)
    {
        printf("Osiagnieto limit %d pilkarzy.\n", MAX_PILKARZY);
        return;
    }
    wczytaj_tekst("Imie", pilkarze[i].imie, 30);
    wczytaj_tekst("Nazwisko", pilkarze[i].nazwisko, 30);
    pilkarze[i].wiek = wczytaj_int("Wiek", 10, 60);
    pilkarze[i].kat = kat_z_wieku(pilkarze[i].wiek);
    pilkarze[i].druzyna = -1;
    pilkarze[i].zajety = 1;
    printf("Dodano: ");
    wypisz_pilkarza(i);
}

void edytuj_pilkarza(void)
{
    int i = wybierz_pilkarza();
    if (i == -1)
        return;
    wczytaj_tekst("Nowe imie", pilkarze[i].imie, 30);
    wczytaj_tekst("Nowe nazwisko", pilkarze[i].nazwisko, 30);
    int wiek = wczytaj_int("Nowy wiek", 10, 60);
    if (pilkarze[i].druzyna != -1 && kat_z_wieku(wiek) != pilkarze[i].kat)
    {
        printf("Nowy wiek zmienia kategorie, a pilkarz jest w druzynie. Wiek bez zmian.\n");
        return;
    }
    pilkarze[i].wiek = wiek;
    pilkarze[i].kat = kat_z_wieku(wiek);
    printf("Zapisano.\n");
}

void usun_pilkarza(void)
{
    int i = wybierz_pilkarza();
    if (i == -1)
        return;
    if (pilkarze[i].druzyna != -1)
    {
        printf("Najpierw usun pilkarza z druzyny.\n");
        return;
    }
    pilkarze[i].zajety = 0;
    printf("Usunieto.\n");
}

void lista_pilkarzy(void)
{
    int jest = 0;
    for (int i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].zajety)
        {
            wypisz_pilkarza(i);
            jest = 1;
        }
    if (!jest)
        printf("Brak pilkarzy.\n");
}

void utworz_druzyne(void)
{
    if (liczba_druzyn == MAX_DRUZYN)
    {
        printf("Osiagnieto limit %d druzyn.\n", MAX_DRUZYN);
        return;
    }
    struct druzyna *d = &druzyny[liczba_druzyn];
    wczytaj_tekst("Nazwa druzyny", d->nazwa, 30);
    d->kat = wczytaj_int("Kategoria: 0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR", 0, 2);
    d->liczba = 0;
    liczba_druzyn++;
    printf("Utworzono druzyne %s.\n", d->nazwa);
}

void dodaj_do_druzyny(void)
{
    int d = wybierz_druzyne();
    if (d == -1)
        return;
    if (druzyny[d].liczba == MAX_W_DRUZYNIE)
    {
        printf("Druzyna ma juz %d pilkarzy.\n", MAX_W_DRUZYNIE);
        return;
    }
    int p = wybierz_pilkarza();
    if (p == -1)
        return;
    if (pilkarze[p].druzyna != -1)
    {
        printf("Pilkarz juz nalezy do druzyny.\n");
        return;
    }
    if (pilkarze[p].kat != druzyny[d].kat)
    {
        printf("Inna kategoria wiekowa: pilkarz %s, druzyna %s.\n", nazwa_kat(pilkarze[p].kat), nazwa_kat(druzyny[d].kat));
        return;
    }
    druzyny[d].gracze[druzyny[d].liczba++] = p;
    pilkarze[p].druzyna = d;
    printf("Dodano do druzyny.\n");
}

void usun_z_druzyny(void)
{
    int d = wybierz_druzyne();
    if (d == -1)
        return;
    if (druzyny[d].liczba == 0)
    {
        printf("Druzyna nie ma pilkarzy.\n");
        return;
    }
    for (int j = 0; j < druzyny[d].liczba; j++)
    {
        int p = druzyny[d].gracze[j];
        printf("%d. %s %s\n", j + 1, pilkarze[p].imie, pilkarze[p].nazwisko);
    }
    int j = wczytaj_int("Ktory pilkarz", 1, druzyny[d].liczba) - 1;
    pilkarze[druzyny[d].gracze[j]].druzyna = -1;
    for (; j < druzyny[d].liczba - 1; j++)
        druzyny[d].gracze[j] = druzyny[d].gracze[j + 1];
    druzyny[d].liczba--;
    printf("Usunieto z druzyny.\n");
}

void lista_druzyn(void)
{
    if (liczba_druzyn == 0)
        printf("Brak druzyn.\n");
    for (int i = 0; i < liczba_druzyn; i++)
        wypisz_druzyne(i);
}

void utworz_mecz(void)
{
    if (liga.liczba_meczow == MAX_MECZOW)
    {
        printf("Osiagnieto limit %d meczow.\n", MAX_MECZOW);
        return;
    }
    if (liczba_druzyn < 2)
    {
        printf("Potrzebne sa co najmniej 2 druzyny.\n");
        return;
    }
    printf("Gospodarz:\n");
    int d1 = wybierz_druzyne();
    printf("Gosc:\n");
    int d2 = wybierz_druzyne();
    if (d1 == d2)
    {
        printf("Druzyna nie moze grac sama ze soba.\n");
        return;
    }
    struct mecz *m = &liga.mecze[liga.liczba_meczow++];
    m->d1 = d1;
    m->d2 = d2;
    m->stan = ZAPLANOWANY;
    printf("Utworzono mecz.\n");
}

int wybierz_mecz(void)
{
    if (liga.liczba_meczow == 0)
    {
        printf("Brak meczow.\n");
        return -1;
    }
    for (int i = 0; i < liga.liczba_meczow; i++)
        wypisz_mecz(i + 1, liga.mecze[i]);
    int nr = wczytaj_int("Numer meczu", 1, liga.liczba_meczow) - 1;
    if (liga.mecze[nr].stan != ZAPLANOWANY)
    {
        printf("Ten mecz ma juz ustalony stan: %s.\n", nazwa_stanu(liga.mecze[nr].stan));
        return -1;
    }
    return nr;
}

void wpisz_wynik(void)
{
    int nr = wybierz_mecz();
    if (nr == -1)
        return;
    struct mecz *m = &liga.mecze[nr];
    m->dane.wynik.gole1 = wczytaj_int("Gole gospodarza", 0, 99);
    m->dane.wynik.gole2 = wczytaj_int("Gole goscia", 0, 99);
    m->stan = ROZEGRANY;
    wypisz_mecz(nr + 1, *m);
}

void odwolaj_mecz(void)
{
    int nr = wybierz_mecz();
    if (nr == -1)
        return;
    struct mecz *m = &liga.mecze[nr];
    wczytaj_tekst("Powod odwolania", m->dane.powod, 50);
    m->stan = ODWOLANY;
    wypisz_mecz(nr + 1, *m);
}

void utworz_lige(void)
{
    liga.kat = wczytaj_int("Kategoria ligi: 0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR", 0, 2);
    liga.liczba_druzyn = 0;
    for (int i = 0; i < liczba_druzyn; i++)
        if (druzyny[i].kat == liga.kat)
            liga.druzyny[liga.liczba_druzyn++] = i;
    if (liga.liczba_druzyn < 2)
    {
        printf("W tej kategorii sa mniej niz 2 druzyny. Liga nie zostala utworzona.\n");
        liga.utworzona = 0;
        return;
    }
    liga.utworzona = 1;
    printf("Utworzono lige %s, druzyn: %d.\n", nazwa_kat(liga.kat), liga.liczba_druzyn);
}

void generuj_mecze(void)
{
    if (!liga.utworzona)
    {
        printf("Najpierw utworz lige.\n");
        return;
    }
    liga.liczba_meczow = 0;
    for (int i = 0; i < liga.liczba_druzyn; i++)
        for (int j = i + 1; j < liga.liczba_druzyn; j++)
        {
            struct mecz *m = &liga.mecze[liga.liczba_meczow++];
            m->d1 = liga.druzyny[i];
            m->d2 = liga.druzyny[j];
            m->stan = ZAPLANOWANY;
        }
    for (int i = liga.liczba_meczow - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        struct mecz tmp = liga.mecze[i];
        liga.mecze[i] = liga.mecze[j];
        liga.mecze[j] = tmp;
    }
    printf("Wygenerowano %d meczow.\n", liga.liczba_meczow);
}

void terminarz(void)
{
    if (liga.utworzona)
        printf("Liga: %s\n", nazwa_kat(liga.kat));
    if (liga.liczba_meczow == 0)
        printf("Brak meczow.\n");
    for (int i = 0; i < liga.liczba_meczow; i++)
        wypisz_mecz(i + 1, liga.mecze[i]);
}

int main(void)
{
    int opcja;
    srand(time(NULL));

    do
    {
        printf("\n===== LIGA PILKARSKA =====\n");
        printf(" 1. Dodaj pilkarza\n 2. Edytuj pilkarza\n 3. Usun pilkarza\n 4. Lista pilkarzy\n");
        printf(" 5. Utworz druzyne\n 6. Dodaj pilkarza do druzyny\n 7. Usun pilkarza z druzyny\n 8. Lista druzyn\n");
        printf(" 9. Utworz mecz\n10. Wpisz wynik meczu\n11. Odwolaj mecz\n");
        printf("12. Utworz lige\n13. Generuj mecze ligi\n14. Terminarz i wyniki\n");
        printf("15. Przyklad (etapy 1-2)\n 0. Koniec\n");
        opcja = wczytaj_int("Wybor", 0, 15);

        switch (opcja)
        {
        case 1: dodaj_pilkarza(); break;
        case 2: edytuj_pilkarza(); break;
        case 3: usun_pilkarza(); break;
        case 4: lista_pilkarzy(); break;
        case 5: utworz_druzyne(); break;
        case 6: dodaj_do_druzyny(); break;
        case 7: usun_z_druzyny(); break;
        case 8: lista_druzyn(); break;
        case 9: utworz_mecz(); break;
        case 10: wpisz_wynik(); break;
        case 11: odwolaj_mecz(); break;
        case 12: utworz_lige(); break;
        case 13: generuj_mecze(); break;
        case 14: terminarz(); break;
        case 15: przyklad(); break;
        }
    } while (opcja != 0);

    return 0;
}