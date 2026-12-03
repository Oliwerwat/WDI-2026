#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int tab[3][3][3][3][3];
    srand((unsigned int)time(NULL));

    for (int zb = 0; zb < 3; zb++) {
        for (int ze = 0; ze < 3; ze++) {
            for (int ko = 0; ko < 3; ko++) {
                for (int wa = 0; wa < 3; wa++) {
                    for (int wi = 0; wi < 3; wi++) {
                        tab[zb][ze][ko][wa][wi] = rand() % 100;
                    }
                }
            }
        }
    }

    int opcja;
    do {
        printf("\n1. Wyswietl warstwe\n2. Edytuj wartosc na poziomie warstwy\n0. Wyjscie\nWybor: ");
        scanf("%d", &opcja);

        if (opcja == 1 || opcja == 2) {
            int zb, ze, ko, wa;
            printf("Podaj indeksy (0-2) dla ZBIOR, ZESTAW, KOSTKA, WARSTWA: ");
            scanf("%d %d %d %d", &zb, &ze, &ko, &wa);

            if (zb < 0 || zb > 2 || ze < 0 || ze > 2 || ko < 0 || ko > 2 || wa < 0 || wa > 2) {
                printf("Niepoprawne indeksy.\n");
                continue;
            }

            if (opcja == 1) {
                printf("Wartosci (WIERSZ 0-2): ");
                for (int wi = 0; wi < 3; wi++) {
                    printf("%d ", tab[zb][ze][ko][wa][wi]);
                }
                printf("\n");
            } else {
                int wi, nowa_wartosc;
                printf("Podaj indeks WIERSZ (0-2) oraz nowa wartosc: ");
                scanf("%d %d", &wi, &nowa_wartosc);
                if (wi >= 0 && wi <= 2) {
                    tab[zb][ze][ko][wa][wi] = nowa_wartosc;
                    printf("Zaktualizowano.\n");
                } else {
                    printf("Niepoprawny indeks wiersza.\n");
                }
            }
        }
    } while (opcja != 0);

    return 0;
}