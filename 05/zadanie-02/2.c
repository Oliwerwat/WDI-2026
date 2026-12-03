#include <stdio.h>

int main() {
    int liczba;
    char napis[20];
    int i = 0, ujemna = 0;

    printf("Podaj liczbe calkowita: ");
    scanf("%d", &liczba);

    if (liczba == 0) {
        napis[i++] = '0';
    } else {
        if (liczba < 0) {
            ujemna = 1;
            liczba = -liczba;
        }
        while (liczba > 0) {
            napis[i++] = (liczba % 10) + 48;
            liczba /= 10;
        }
        if (ujemna) {
            napis[i++] = '-';
        }
    }
    napis[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = napis[j];
        napis[j] = napis[i - 1 - j];
        napis[i - 1 - j] = temp;
    }

    printf("Lancuch znakow: %s\n", napis);
    return 0;
}