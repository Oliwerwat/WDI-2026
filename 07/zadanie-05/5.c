#include <stdio.h>

#define MAXN 12

static int n, polowa, cel;
static int v[MAXN + 1];
static int wybrane[MAXN];

static int szukaj(int nastepny, int ile, int suma)
{
    if (ile == polowa)
        return suma == cel;

    for (int i = nastepny; i <= n; i++) {
        if (n - i + 1 < polowa - ile)
            break;
        wybrane[ile] = i;
        if (szukaj(i + 1, ile + 1, suma + v[i]))
            return 1;
    }
    return 0;
}

int main(void)
{
    if (scanf("%d", &n) != 1 || n < 2 || n > MAXN || n % 2 != 0) {
        printf("Niepoprawne n (parzyste, od 2 do 12).\n");
        return 1;
    }

    int razem = 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &v[i]) != 1) {
            printf("Brak danych.\n");
            return 1;
        }
        razem += v[i];
    }

    if (razem % 2 != 0) {
        printf("brak\n");
        return 0;
    }

    polowa = n / 2;
    cel = razem / 2;

    wybrane[0] = 1;
    if (!szukaj(2, 1, v[1])) {
        printf("brak\n");
        return 0;
    }

    for (int i = 0; i < polowa; i++)
        printf(i ? " %d" : "%d", wybrane[i]);
    printf("\n");
    return 0;
}
