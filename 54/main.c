#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "54.h"
int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    FILE *finp54, *fina54, *fout;
    finp54 = fopen("finp54.txt", "r");
    fina54 = fopen("fina54.txt", "r");
    fout = fopen("fout.txt", "w");

    int n;
    do {
        printf("Введите количество элементов n: ");
        scanf("%i", &n);
    } while (n < 1 || n > 20);

    float *P;
    float **A;

    VvodVector(&P, n, finp54);
    VvodMatrix(&A, n, fina54);
    fclose(finp54);

    fprintf(fout, "Вектор P:\n");
    VivodVector(P, n, fout);

    fprintf(fout, "Матрица A:\n");
    VivodMatrixF(A, n, fout);

    float minP, maxA, S;
    minP = MinVector(P, n);
    maxA = MaxMatrix(A, n);
    fprintf(fout, "Минимальный элемент P: %.2f\n", minP);
    fprintf(fout, "Максимальный элемент A: %.2f\n", maxA);

    if (minP > maxA) {
        S = SumVector(P, n);
        fprintf(fout, "Минимальный элемент P больше максимального элемента A.\n");
        fprintf(fout, "Сумма элементов вектора P: %.2f\n", S);
    }
    else {
        S = SumPositiveMatrix(A, n);
        fprintf(fout, "Минимальный элемент P не больше максимального элемента A.\n");
        fprintf(fout, "Сумма положительных элементов матрицы A: %.2f\n", S);
    }

    //защита
    int kol = KolMaxMatrix(A, n, maxA);
    fprintf(fout, "колво максимумов в A: %i\n", kol);
    if (kol > 2) {
        ObmenChet(A, n);
        fprintf(fout, "левая нижняя и правая верхняя четверти поменяны\n");
        fprintf(fout, "Матрица A после обмена:\n");
        VivodMatrixF(A, n, fout);
    }
    else {
        fprintf(fout, "обмен четвертей не выполняется\n");
    }

    FreeVectorF(&P);
    FreeMatrix(&A, n);
    fclose(fout);
}
