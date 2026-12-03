#include <stdio.h>

int main() {
    int tab[4][4];

    printf("Podaj 16 liczb do tablicy 4x4:\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            scanf("%d", &tab[i][j]);
        }
    }

    printf("\nTablica 4x4:\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%4d ", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}