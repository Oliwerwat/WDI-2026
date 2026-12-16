#include <stdio.h>

static void wypisz(const char *nazwa, const int st[4], const int w[4], int strona)
{
    int puste = 1;
    printf("%s:", nazwa);
    for (int i = 0; i < 4; i++) {
        if (st[i] == strona) {
            printf(" %d", w[i]);
            puste = 0;
        }
    }
    if (puste)
        printf(" brak");
    printf("\n");
}

int main(void)
{
    const int w[4] = {1, 3, 9, 27};
    int m;

    if (scanf("%d", &m) != 1 || m < 1 || m > 40) {
        printf("Podaj liczbe calkowita od 1 do 40.\n");
        return 1;
    }

    int najlepsze[4] = {0, 0, 0, 0};
    int min_liczba = 5;
    int znaleziono = 0;

    for (int a = 0; a < 81; a++) {
        int st[4], t = a, liczba = 0, lewa = m, prawa = 0;
        for (int i = 0; i < 4; i++) {
            st[i] = t % 3 - 1;
            t /= 3;
            if (st[i] == -1) { lewa += w[i]; liczba++; }
            else if (st[i] == 1) { prawa += w[i]; liczba++; }
        }
        if (lewa == prawa && liczba < min_liczba) {
            min_liczba = liczba;
            znaleziono = 1;
            for (int i = 0; i < 4; i++)
                najlepsze[i] = st[i];
        }
    }

    if (!znaleziono) {
        printf("brak\n");
        return 0;
    }

    wypisz("Lewa", najlepsze, w, -1);
    wypisz("Prawa", najlepsze, w, 1);
    printf("Liczba odwaznikow: %d\n", min_liczba);
    return 0;
}
