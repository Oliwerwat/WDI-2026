#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int tab[10][10][10];
    srand((unsigned int)time(NULL));

    for (int w = 0; w < 10; w++) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                tab[w][i][j] = rand() % 10;
            }
        }
    }

    for (int w = 0; w < 10; w++) {
        printf("Warstwa %d:\n\n", w + 1);
        for (int i = 0; i < 10; i++) {
            printf("|");
            for (int j = 0; j < 10; j++) {
                printf("%d|", tab[w][i][j]);
            }
            printf("\n\n");
        }
    }

    return 0;
}