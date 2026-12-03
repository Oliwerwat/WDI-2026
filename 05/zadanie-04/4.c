#include <stdio.h>
#include <ctype.h>

int main() {
    char slowo[21];
    int licznik = 0;

    printf("Podaj slowo (max 20 znakow): ");
    scanf("%20s", slowo);

    for (int i = 0; slowo[i] != '\0'; i++) {
        char c = tolower((unsigned char)slowo[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y') {
            licznik++;
        }
    }

    printf("Liczba samoglosek: %d\n", licznik);
    return 0;
}