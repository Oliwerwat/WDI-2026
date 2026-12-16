#include <stdio.h>

#define MAXN 30

static int symuluj(int n, int k, int odpadli[])
{
    int zywy[MAXN];
    for (int i = 0; i < n; i++)
        zywy[i] = 1;

    int pozostalo = n, liczba_odp = 0;
    int start = 0;

    while (pozostalo > 1) {
        int idx = start;
        for (int c = 1; c < k; c++) {
            do {
                idx = (idx + 1) % n;
            } while (!zywy[idx]);
        }
        zywy[idx] = 0;
        pozostalo--;
        odpadli[liczba_odp++] = idx + 1;

        start = idx;
        do {
            start = (start + 1) % n;
        } while (!zywy[start]);
    }

    for (int i = 0; i < n; i++)
        if (zywy[i])
            return i + 1;
    return -1;
}

int main(void)
{
    int n, cel;
    if (scanf("%d %d", &n, &cel) != 2 || n < 2 || n > MAXN || cel < 1 || cel > n) {
        printf("Niepoprawne dane (2 <= n <= 30, 1 <= cel <= n).\n");
        return 1;
    }

    int odpadli[MAXN];
    for (int k = 1; k <= n; k++) {
        int zwyciezca = symuluj(n, k, odpadli);
        if (zwyciezca == cel) {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (int i = 0; i < n - 1; i++)
                printf(" %d", odpadli[i]);
            printf("\nPozostaje: %d\n", cel);
            return 0;
        }
    }
    printf("brak\n");
    return 0;
}
