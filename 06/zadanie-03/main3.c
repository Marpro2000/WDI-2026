#include <stdio.h>
#include <stdlib.h>

struct punkt
{
    int x;
    int y;
};

struct punkt wczytaj_punkt(void)
{
    struct punkt p;
    do
    {
        printf("Podaj x i y (od -1000 do 1000): ");
        scanf("%d %d", &p.x, &p.y);
    } while (p.x < -1000 || p.x > 1000 || p.y < -1000 || p.y > 1000);
    return p;
}

int odleglosc(struct punkt a, struct punkt b)
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main(void)
{
    struct punkt p1, p2;

    printf("Punkt 1\n");
    p1 = wczytaj_punkt();
    printf("Punkt 2\n");
    p2 = wczytaj_punkt();

    printf("Odleglosc miejska: %d\n", odleglosc(p1, p2));

    return 0;
}