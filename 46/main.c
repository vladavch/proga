#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "46.h"

int main() {
    setlocale(LC_ALL,"Russian");
    setlocale(LC_NUMERIC, "C");
    FILE *finA,*finB,*finC, *fout;
    finA = fopen("finA46.txt", "r");
    finB = fopen("finB46.txt", "r");
    finC = fopen("finC46.txt", "r");
    fout = fopen("fout.txt", "w");

    int nA, nB, nC;

    do{
        printf("Введите количество элементов nA: ");
        scanf("%i", &nA);
    }while (nA<1 || nA>20);

    do{
        printf("Введите количество элементов nB: ");
        scanf("%i", &nB);
    }while (nB<1 || nB>20);

    do{
        printf("Введите количество элементов nC: ");
        scanf("%i", &nC);
    }while (nC<1 || nC>20);

    float l, h;
    printf("Введите нижнюю границу диапазона: ");
    scanf("%f", &l);
    do {
        printf("Введите верхнюю границу диапазона: ");
        scanf("%f", &h);
    } while (h < l);

    float *A, *B, *C;
    VvodVector(&A, nA, finA);
    VvodVector(&B, nB, finB);
    VvodVector(&C, nC, finC);

    fclose(finA);
    fclose(finB);
    fclose(finC);

    fprintf(fout, "Диапазон: [%5.2f; %5.2f]\n", l, h);

    int *nomA, *nomB, *nomC;
    int kA = 0, kB = 0, kC = 0;
    int pos;

    fprintf(fout, "Диапазон: [%5.2f; %5.2f]\n", l, h);


    pos = PervyjVne(A, nA, l, h);
    if (pos > 0) {
        SozdatNomera(&nomA, &kA, pos);
        DopolnitVne(A, nA, l, h, &nomA, &kA);
    }
    fprintf(fout, "Введен вектор A\n");
    VivodVector(A, nA, fout);
    if (kA == 0) {
        fprintf(fout, "Все элементы массива A попадают в диапазон [%5.2f; %5.2f], новый массив пуст\n\n", l, h);
    } else {
        fprintf(fout, "Номера элементов массива A вне диапазона [%5.2f; %5.2f] (всего %i):\n", l, h, kA);
        VivodNomera(nomA, kA, fout);
        fprintf(fout, "\n");
        FreeVectorI(&nomA);
    }


    pos = PervyjVne(B, nB, l, h);
    if (pos > 0) {
        SozdatNomera(&nomB, &kB, pos);
        DopolnitVne(B, nB, l, h, &nomB, &kB);
    }
    fprintf(fout, "Введен вектор B\n");
    VivodVector(B, nB, fout);
    if (kB == 0) {
        fprintf(fout, "Все элементы массива B попадают в диапазон [%5.2f; %5.2f], новый массив пуст\n\n", l, h);
    } else {
        fprintf(fout, "Номера элементов массива B вне диапазона [%5.2f; %5.2f] (всего %i):\n", l, h, kB);
        VivodNomera(nomB, kB, fout);
        fprintf(fout, "\n");
        FreeVectorI(&nomB);
    }



    pos = PervyjVne(C, nC, l, h);
    if (pos > 0) {
        SozdatNomera(&nomC, &kC, pos);
        DopolnitVne(C, nC, l, h, &nomC, &kC);
    }
    fprintf(fout, "Введен вектор C\n");
    VivodVector(C, nC, fout);
    if (kC == 0) {
        fprintf(fout, "Все элементы массива C попадают в диапазон [%5.2f; %5.2f], новый массив пуст\n\n", l, h);
    }
    else {
        fprintf(fout, "Номера элементов массива C вне диапазона [%5.2f; %5.2f] (всего %i):\n", l, h, kC);
        VivodNomera(nomC, kC, fout);
        fprintf(fout, "\n");
        FreeVectorI(&nomC);
    }

//защита
    float *yA;
    int nyA = 0;
    int posA = PervyjVne(A, nA, l, h);
    if (posA > 0) {
        SozdatPamyat(&yA, A[posA - 1]);
        nyA = 1;
        DobavitOstalnye(&yA, &nyA, nA, A, l, h, posA);
    }
    fprintf(fout, "Новый массив A:\n");
    if (nyA == 0) {
        fprintf(fout, "Массив пуст\n\n");
    }
    else {
        VivodVector(yA, nyA, fout);
        fprintf(fout, "\n");
    }

    float *yB;
    int nyB = 0;
    int posB = PervyjVne(B, nB, l, h);
    if (posB > 0) {
        SozdatPamyat(&yB, B[posB - 1]);
        nyB = 1;
        DobavitOstalnye(&yB, &nyB, nB, B, l, h, posB);
    }
    fprintf(fout, "Новый массив B:\n");
    if (nyB == 0) {
        fprintf(fout, "Массив пуст\n\n");
    }
    else {
        VivodVector(yB, nyB, fout);
        fprintf(fout, "\n");
    }

    float *yC;
    int nyC = 0;
    int posC = PervyjVne(C, nC, l, h);
    if (posC > 0) {
        SozdatPamyat(&yC, C[posC - 1]);
        nyC = 1;
        DobavitOstalnye(&yC, &nyC, nC, C, l, h, posC);
    }
    fprintf(fout, "Новый массив C:\n");
    if (nyC == 0) {
        fprintf(fout, "Массив пуст\n\n");
    }
    else {
        VivodVector(yC, nyC, fout);
        fprintf(fout, "\n");
    }

    FreeVectorF(&A);
    FreeVectorF(&B);
    FreeVectorF(&C);
    fclose(fout);
}

