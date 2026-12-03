#include <stdio.h>

int main() {
    int a, b, odwrocona = 0;
    printf("Podaj dwie liczby: ");
    scanf("%d %d", &a, &b);

    if ((a < 0 && b >= 0) || (a >= 0 && b < 0)) {
        printf("Liczby nie sa lustrzane.\n");
        return 0;
    }

    int temp = a < 0 ? -a : a;
    int cel = b < 0 ? -b : b;

    while (temp > 0) {
        odwrocona = odwrocona * 10 + (temp % 10);
        temp /= 10;
    }

    if (odwrocona == cel) {
        printf("Liczby sa lustrzane.\n");
    } else {
        printf("Liczby nie sa lustrzane.\n");
    }

    return 0;
}