#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "53.h"
int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    FILE *fin, *fout;
    fin = fopen("fin53.txt", "r");
    fout = fopen("fout.txt", "w");
    int n;
    do{
        printf("Введите количество строк и столбцов n: ");
        scanf("%i", &n);
    }while (n < 1 || n > 20);

    float **A;
    VvodMatrix(&A, n, fin);
    fclose(fin);
    fprintf(fout, "Исходная матрица A:\n");
    VivodMatrixF(A, n, fout);

    float S1, S2, dS;
    S1 = Summa(A, n);

    if (ProverkaDiag(A, n)) {
        fprintf(fout, "Главная диагональ упорядочена по убыванию.\n");
        Obrabotka(A, n);
        fprintf(fout, "Матрица после обработки:\n");
        VivodMatrixF(A, n, fout);
    }
    else
    {
        fprintf(fout, "Главная диагональ не упорядочена по убыванию.\n");
        fprintf(fout, "Матрица не изменена.\n");
    }

    S2 = Summa(A, n);
    dS = S2 - S1;
    fprintf(fout, "Изменение суммы элементов: %5.2f\n", dS);

// ЗАЩ
float *S;

SredRows(A, n, n, &S);

fprintf(fout, "\nСредние арифметические положительных элементов строк до сортировки:\n");

for (int i = 0; i < n; i++) { //for должен быть в функциях а не в главном коде
    fprintf(fout, "%5.2f ", S[i]);
}

SortRows(A, n, n, S);

fprintf(fout, "\n\nМатрица после сортировки строк:\n");
VivodMatrixF(A, n, fout);

fprintf(fout, "\nСредние арифметические после сортировки:\n");

for (int i = 0; i < n; i++) {
    fprintf(fout, "%5.2f ", S[i]);
}

free(S);


    FreeMatrix(&A, n);
    fclose(fout);
}

