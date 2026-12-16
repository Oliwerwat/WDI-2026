#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned)time(NULL));
    int kod_liczba = rand() % 10000;
    int kod[4];
    for (int i = 3; i >= 0; i--) {
        kod[i] = kod_liczba % 10;
        kod_liczba /= 10;
    }

    int proby = 0;
    printf("Odgadnij czterocyfrowy kod sejfu (np. 0037).\n");

    for (;;) {
        char buf[64];
        printf("Proba: ");
        if (scanf("%63s", buf) != 1)
            return 1;

        int proba[4];
        for (int i = 0; i < 4; i++)
            proba[i] = buf[i] - '0';

        proby++;

        int x = 0, y = 0;
        int zostalo_kod[10] = {0}, zostalo_proba[10] = {0};

        for (int i = 0; i < 4; i++) {
            if (proba[i] == kod[i])
                x++;
            else {
                zostalo_kod[kod[i]]++;
                zostalo_proba[proba[i]]++;
            }
        }
        for (int d = 0; d < 10; d++)
            y += (zostalo_kod[d] < zostalo_proba[d]) ? zostalo_kod[d] : zostalo_proba[d];

        printf("%d | %d\n", x, y);
        if (x == 4) {
            printf("Sejf otwarty! Liczba prob: %d\n", proby);
            break;
        }
    }
    return 0;
}
