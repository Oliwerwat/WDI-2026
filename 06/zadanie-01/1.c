#include <stdio.h>
#include <stdlib.h>

#define MAX 6

static int wczytaj_int(const char *komunikat, int min, int max)
{
    char bufor[64];
    int x;
    char reszta;

    for (;;) {
        printf("%s", komunikat);
        if (!fgets(bufor, sizeof bufor, stdin))
            exit(0);
        if (sscanf(bufor, "%d %c", &x, &reszta) == 1 && x >= min && x <= max)
            return x;
        printf("Podaj liczbe calkowita z zakresu %d..%d.\n", min, max);
    }
}

void wczytaj_macierz(int m[MAX][MAX], int *w, int *k)
{
    int i, j;
    char tekst[40];

    *w = wczytaj_int("Liczba wierszy (1-6): ", 1, MAX);
    *k = wczytaj_int("Liczba kolumn (1-6): ", 1, MAX);
    for (i = 0; i < *w; i++) {
        for (j = 0; j < *k; j++) {
            sprintf(tekst, "Element [%d][%d]: ", i + 1, j + 1);
            m[i][j] = wczytaj_int(tekst, -1000000, 1000000);
        }
    }
}

void wypisz_macierz(int m[MAX][MAX], int w, int k)
{
    int i, j;

    for (i = 0; i < w; i++) {
        for (j = 0; j < k; j++)
            printf("%8d", m[i][j]);
        printf("\n");
    }
}

int mnoz_macierze(int a[MAX][MAX], int wa, int ka,
                  int b[MAX][MAX], int wb, int kb,
                  int c[MAX][MAX], int *wc, int *kc)
{
    int i, j, l;

    if (ka != wb)
        return -1;

    *wc = wa;
    *kc = kb;
    for (i = 0; i < wa; i++) {
        for (j = 0; j < kb; j++) {
            c[i][j] = 0;
            for (l = 0; l < ka; l++)
                c[i][j] += a[i][l] * b[l][j];
        }
    }
    return 0;
}

int main(void)
{
    int a[MAX][MAX] = { 0 }, b[MAX][MAX] = { 0 }, c[MAX][MAX] = { 0 };
    int wa = 0, ka = 0, wb = 0, kb = 0, wc = 0, kc = 0;
    int mamA = 0, mamB = 0;
    int opcja;

    do {
        printf("\n=== KALKULATOR MACIERZY (max 6x6) ===\n");
        printf("1. Wczytaj macierz A\n");
        printf("2. Wczytaj macierz B\n");
        printf("3. Wypisz macierze A i B\n");
        printf("4. Oblicz A * B\n");
        printf("0. Wyjscie\n");
        opcja = wczytaj_int("Wybor: ", 0, 4);

        switch (opcja) {
        case 1:
            wczytaj_macierz(a, &wa, &ka);
            mamA = 1;
            break;
        case 2:
            wczytaj_macierz(b, &wb, &kb);
            mamB = 1;
            break;
        case 3:
            if (mamA) {
                printf("Macierz A (%dx%d):\n", wa, ka);
                wypisz_macierz(a, wa, ka);
            } else
                printf("Macierz A nie zostala wczytana.\n");
            if (mamB) {
                printf("Macierz B (%dx%d):\n", wb, kb);
                wypisz_macierz(b, wb, kb);
            } else
                printf("Macierz B nie zostala wczytana.\n");
            break;
        case 4:
            if (!mamA || !mamB) {
                printf("Najpierw wczytaj obie macierze.\n");
                break;
            }
            if (mnoz_macierze(a, wa, ka, b, wb, kb, c, &wc, &kc) == -1)
                printf("Mnozenie niemozliwe (liczba kolumn A != liczba wierszy B). Kod: -1\n");
            else {
                printf("Wynik A * B (%dx%d), kod: 0\n", wc, kc);
                wypisz_macierz(c, wc, kc);
            }
            break;
        }
    } while (opcja != 0);

    return 0;
}