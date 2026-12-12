#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define M 20
#define R 7

void full(int a[][M], int n, int m) {
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            a[i][j] = i + j;
}

void print_array(int a[][M], int n, int m) {
    int i, j;
    printf("     ");
    for (j = 0; j < m; j++)
        printf("%4d ", j);
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%4d ", i);
        for (j = 0; j < m; j++)
            printf("%4d ", a[i][j]);
        printf("\n");
    }
}

int min_in_row(int a[][M], int m, int k) {
    int j, jmin = 0;
    for (j = 1; j < m; j++)
        if (a[k][j] < a[k][jmin])
            jmin = j;
    return jmin;
}

int max_in_col(int a[][M], int n, int k) {
    int i, imax = 0;
    for (i = 1; i < n; i++)
        if (a[i][k] > a[imax][k])
            imax = i;
    return imax;
}

int find_diag(int a[][M], int n, int m, int v) {
    int i, d;
    d = n < m ? n : m;
    for (i = 0; i < d; i++)
        if (a[i][i] == v)
            return i;
    return -1;
}

void task1() {
    int a[M][M];
    int n, m, k, v, ind;

    printf("Введите количество строк ");
    scanf("%d", &n);
    printf("Введите количество столбцов ");
    scanf("%d", &m);

    full(a, n, m);
    printf("\nМассив:\n");
    print_array(a, n, m);

    printf("\nЛевый верхний угол:         %d\n", a[0][0]);
    printf("Правый верхний угол:        %d\n", a[0][m - 1]);
    printf("Правый нижний угол:         %d\n", a[n - 1][m - 1]);
    printf("Левый нижний угол:          %d\n", a[n - 1][0]);
    printf("Элемент первой строки:      %d\n", a[0][m / 2]);
    printf("Элемент последнего столбца: %d\n", a[n / 2][m - 1]);

    printf("\nВведите номер строки для поиска минимума ");
    scanf("%d", &k);
    ind = min_in_row(a, m, k);
    printf("Минимальный элемент в строке %d: %d\n", k, a[k][ind]);

    printf("Введите номер столбца для поиска максимума ");
    scanf("%d", &k);
    ind = max_in_col(a, n, k);
    printf("Максимальный элемент в столбце %d: %d\n", k, a[ind][k]);

    printf("Введите значение для поиска на диагонали ");
    scanf("%d", &v);
    ind = find_diag(a, n, m, v);
    if (ind == -1)
        printf("На диагонали такого элемента нет\n");
    else
        printf("Элемент найден: a[%d][%d]\n", ind, ind);
}

void full_rand(int a[][R]) {
    int i, j;
    for (i = 0; i < R; i++)
        for (j = 0; j < R; j++)
            a[i][j] = rand() % 21 - 10;
}

void print7(int a[][R]) {
    int i, j;
    for (i = 0; i < R; i++) {
        for (j = 0; j < R; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
}

void transpose(int a[][R], int t[][R]) {
    int i, j;
    for (i = 0; i < R; i++)
        for (j = 0; j < R; j++)
            t[i][j] = a[j][i];
}

void calc(int a[][R]) {
    int i, j, sum, count;
    double sr;

    sum = 0;
    for (i = 0; i < R; i++)
        if (a[i][1] > 10)
            sum += a[i][1];
    printf("1. Сумма элементов второго столбца, больших 10: %d\n", sum);

    count = 0;
    for (j = 0; j < R; j++)
        if (a[2][j] <= 25)
            count++;
    printf("2. Элементов третьей строки, не превышающих 25: %d\n", count);

    count = 0;
    for (j = 0; j < R; j++)
        if (a[0][j] != 0)
            count++;
    printf("3. Ненулевых элементов первой строки: %d\n", count);

    count = 0;
    for (j = 0; j < R; j++)
        if (a[1][j] < -5)
            count++;
    printf("4. Элементов второй строки, меньших -5: %d\n", count);

    sum = 0;
    count = 0;
    for (i = 0; i < R; i++)
        if (a[i][2] < 0) {
            sum += a[i][2];
            count++;
        }
    if (count > 0) {
        sr = (double)sum / count;
        printf("5. Среднее отрицательных элементов третьего столбца: %.2lf\n", sr);
    }
    else
        printf("5. Отрицательных элементов в третьем столбце нет\n");

    sum = 0;
    count = 0;
    for (j = 0; j < R; j++)
        if (a[3][j] % 3 == 0) {
            sum += a[3][j];
            count++;
        }
    if (count > 0) {
        sr = (double)sum / count;
        printf("6. Среднее элементов четвертой строки, кратных трем: %.2lf\n", sr);
    }
    else
        printf("6. Элементов, кратных трем, в четвертой строке нет\n");

    sum = 0;
    for (j = 0; j < R; j++)
        if (a[4][j] < 0)
            sum += a[4][j];
    printf("7. Сумма отрицательных элементов пятой строки: %d\n", sum);
}

void pairs(int a[][R]) {
    int i, j;

    printf("\nОдинаковые соседи в одной строке:\n");
    for (i = 0; i < R; i++)
        for (j = 0; j < R - 1; j++)
            if (a[i][j] == a[i][j + 1])
                printf("a[%d][%d] = a[%d][%d] = %d\n", i, j, i, j + 1, a[i][j]);

    printf("\nОдинаковые соседи в одном столбце:\n");
    for (i = 0; i < R - 1; i++)
        for (j = 0; j < R; j++)
            if (a[i][j] == a[i + 1][j])
                printf("a[%d][%d] = a[%d][%d] = %d\n", i, j, i + 1, j, a[i][j]);

    printf("\nОдинаковые соседи и в строке, и в столбце:\n");
    for (i = 0; i < R - 1; i++)
        for (j = 0; j < R - 1; j++)
            if (a[i][j] == a[i][j + 1] && a[i][j] == a[i + 1][j])
                printf("a[%d][%d] = %d, сосед справа и снизу такой же\n", i, j, a[i][j]);
}

void max_coord(int a[][R]) {
    int i, j, imax = 0, jmax = 0;
    for (i = 0; i < R; i++)
        for (j = 0; j < R; j++)
            if (a[i][j] >= a[imax][jmax]) {
                imax = i;
                jmax = j;
            }
    printf("\nМаксимальный элемент %d находится в a[%d][%d]\n", a[imax][jmax], imax, jmax);
}

void task2() {
    int a[R][R], t[R][R];

    full_rand(a);
    printf("\nИсходный массив:\n");
    print7(a);

    transpose(a, t);
    printf("\nТранспонированный массив:\n");
    print7(t);

    printf("\nВычисления:\n");
    calc(a);

    pairs(a);
    max_coord(a);
}

int main() {
    setlocale(LC_ALL, "rus");
    srand((unsigned)time(NULL));

    printf("Задание 1\n");
    task1();

    printf("\nЗадание 2\n");
    task2();

    return 0;
}
