#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned)time(NULL));
    int sekret = rand() % 100 + 1;
    int proby = 0;

    printf("Zgadnij liczbe od 1 do 100.\n");

    for (;;) {
        int x;
        printf("Podaj liczbe: ");
        int r = scanf("%d", &x);
        if (r == EOF)
            return 1;
        if (r != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            if (c == EOF)
                return 1;
            printf("To nie jest liczba. Podaj liczbe calkowita z zakresu 1-100.\n");
            continue;
        }
        if (x < 1 || x > 100) {
            printf("Liczba poza zakresem. Podaj liczbe z przedzialu 1-100.\n");
            continue;
        }

        proby++;
        if (x < sekret) {
            printf("wieksza\n");
        } else if (x > sekret) {
            printf("mniejsza\n");
        } else {
            printf("trafiono; liczba prob: %d\n", proby);
            break;
        }
    }
    return 0;
}
