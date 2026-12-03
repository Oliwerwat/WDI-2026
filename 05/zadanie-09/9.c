#include <stdio.h>

#define MAX 6

void wczytaj_macierz(int macierz[MAX][MAX], int *wiersze, int *kolumny) {
    do {
        printf("Podaj liczbe wierszy (1-%d): ", MAX);
        scanf("%d", wiersze);
    } while (*wiersze < 1 || *wiersze > MAX);

    do {
        printf("Podaj liczbe kolumn (1-%d): ", MAX);
        scanf("%d", kolumny);
    } while (*kolumny < 1 || *kolumny > MAX);

    printf("Podaj elementy macierzy:\n");
    for (int i = 0; i < *wiersze; i++) {
        for (int j = 0; j < *kolumny; j++) {
            scanf("%d", &macierz[i][j]);
        }
    }
}

void wyswietl_macierz(int macierz[MAX][MAX], int wiersze, int kolumny) {
    printf("\nMacierz %dx%d:\n", wiersze, kolumny);
    for (int i = 0; i < wiersze; i++) {
        for (int j = 0; j < kolumny; j++) {
            printf("%4d ", macierz[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int macierz[MAX][MAX];
    int w, k;

    wczytaj_macierz(macierz, &w, &k);
    wyswietl_macierz(macierz, w, k);

    return 0;
}