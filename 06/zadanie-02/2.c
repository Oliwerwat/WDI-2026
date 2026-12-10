#include <stdio.h>

int main(void)
{
    int tablica[3][3];
    int i, j;

    printf("Podaj 9 liczb calkowitych:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("tablica[%d][%d] = ", i, j);
            while (scanf("%d", &tablica[i][j]) != 1) {
                printf("To nie jest liczba calkowita, sprobuj ponownie: ");
                while (getchar() != '\n')
                    ;
            }
        }
    }

    printf("\nTranspozycja:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            printf("%6d", tablica[j][i]);
        printf("\n");
    }

    return 0;
}