#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define ROWS 25
#define COLS 36

void full(int b[][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            b[i][j] = rand() % 2;
}

int sold_in_row(int b[][COLS], int k) {
    int j, count = 0;
    for (j = 0; j < COLS; j++)
        if (b[k][j] == 1)
            count++;
    return count;
}

int main() {
    int b[ROWS][COLS];
    int i, j;

    setlocale(LC_ALL, "rus");
    srand((unsigned)time(NULL));

    full(b);

    printf("Зал (1 - продан, 0 - свободно):\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++)
            printf("%d", b[i][j]);
        printf("\n");
    }

    printf("\nПроданных билетов в 12-м ряду: %d\n", sold_in_row(b, 11));

    return 0;
}
