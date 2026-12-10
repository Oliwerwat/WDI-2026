#include <stdio.h>
#include <stdlib.h>

struct Punkt {
    int x;
    int y;
};

static int wczytaj_wspolrzedna(const char *nazwa)
{
    char bufor[64];
    int v;
    char reszta;

    for (;;) {
        printf("%s = ", nazwa);
        if (!fgets(bufor, sizeof bufor, stdin))
            exit(0);
        if (sscanf(bufor, "%d %c", &v, &reszta) == 1 && v >= -1000 && v <= 1000)
            return v;
        printf("Podaj liczbe calkowita z zakresu -1000..1000.\n");
    }
}

static struct Punkt wczytaj_punkt(int numer)
{
    struct Punkt p;
    char nazwa[16];

    printf("Punkt %d:\n", numer);
    sprintf(nazwa, "  x%d", numer);
    p.x = wczytaj_wspolrzedna(nazwa);
    sprintf(nazwa, "  y%d", numer);
    p.y = wczytaj_wspolrzedna(nazwa);
    return p;
}

int odleglosc_miejska(struct Punkt a, struct Punkt b)
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main(void)
{
    struct Punkt p1 = wczytaj_punkt(1);
    struct Punkt p2 = wczytaj_punkt(2);

    printf("\nOdleglosc miejska miedzy (%d,%d) a (%d,%d) wynosi %d\n",
           p1.x, p1.y, p2.x, p2.y, odleglosc_miejska(p1, p2));

    return 0;
}