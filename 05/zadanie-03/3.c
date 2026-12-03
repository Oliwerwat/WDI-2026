#include <stdio.h>

int main() {
    int n, temp, suma = 0, iloczyn = 1;
    printf("Podaj liczbe: ");
    scanf("%d", &n);

    temp = n < 0 ? -n : n;

    if (temp == 0) {
        suma = 0;
        iloczyn = 0;
    } else {
        while (temp > 0) {
            int cyfra = temp % 10;
            suma += cyfra;
            iloczyn *= cyfra;
            temp /= 10;
        }
    }

    int warunek1 = (suma == n);
    int warunek2 = (iloczyn == n);

    if (warunek1 && warunek2) {
        printf("Liczba spelnia oba warunki.\n");
    } else if (warunek1) {
        printf("Liczba spelnia tylko warunek I (suma cyfr).\n");
    } else if (warunek2) {
        printf("Liczba spelnia tylko warunek II (iloczyn cyfr).\n");
    } else {
        printf("Liczba nie spelnia zadnego warunku.\n");
    }

    return 0;
}