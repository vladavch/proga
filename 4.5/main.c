#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "45.h"

int main() {
    setlocale(LC_ALL,"Russian");
    setlocale(LC_NUMERIC, "C");

    FILE *finA,*finB,*finC, *fout;

    finA = fopen("finA45.txt", "r");
    finB = fopen("finB45.txt", "r");
    finC = fopen("finC45.txt", "r");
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

    int *A, *B, *C;
    VvodVector(&A, nA, finA);
    VvodVector(&B, nB, finB);
    VvodVector(&C, nC, finC);

    fclose(finA);
    fclose(finB);
    fclose(finC);

    fprintf(fout, "Введен вектор A\n");
    VivodVector(A, nA, fout);
    fprintf(fout, "Введен вектор B\n");
    VivodVector(B, nB, fout);
    fprintf(fout, "Введен вектор C\n");
    VivodVector(C, nC, fout);

    int flA,flB, flC;
    Kratno5(&flA, nA, A);
    Kratno5(&flB, nB, B);
    Kratno5(&flC, nC, C);

    if (flA==0 && flB==0 && flC==0){
        fprintf(fout, "Условие не выплнено, ни в олном из массивов нет подходящих элементов\n");
    }
    else {
        fprintf(fout, "Условие выполнено\n");
    }

    if (flA==1){
        int imaxA, iminA;
        IndexMax(&imaxA, nA, A);
        IndexMin(&iminA, nA, A);
        fprintf(fout, "Все элементы массива A кратны 5\n");
        fprintf(fout, "Индекс максимального элемента: %2i\n", imaxA+1);
        fprintf(fout, "Индекс минимального элемента: %2i\n", iminA+1);
        if (imaxA>iminA){
            fprintf(fout, "Индекс максимального элемента больше индекса минимального\n");
        }
        else{
            fprintf(fout, "Индекс максимального элемента не больше индекса минимального\n");
        }
    }
    else {
        fprintf(fout, "Не все элементы массива A кратны 5\n");
    }

    if (flB==1){
        int imaxB, iminB;
        IndexMax(&imaxB, nB, B);
        IndexMin(&iminB, nB, B);
        fprintf(fout, "Все элементы массива B кратны 5\n");
        fprintf(fout, "Индекс максимального элемента: %2i\n", imaxB+1);
        fprintf(fout, "Индекс минимального элемента: %2i\n", iminB+1);
        if (imaxB>iminB){
            fprintf(fout, "Индекс максимального элемента больше индекса минимального\n");
        }
        else{
            fprintf(fout, "Индекс максимального элемента не больше индекса минимального\n");
        }
    }
    else {
        fprintf(fout, "Не все элементы массива B кратны 5\n");
    }

    if (flC==1){
        int imaxC, iminC;
        IndexMax(&imaxC, nC, C);
        IndexMin(&iminC, nC, C);
        fprintf(fout, "Все элементы массива C кратны 5\n");
        fprintf(fout, "Индекс максимального элемента: %2i\n", imaxC+1);
        fprintf(fout, "Индекс минимального элемента: %2i\n", iminC+1);
        if (imaxC>iminC){
            fprintf(fout, "Индекс максимального элемента больше индекса минимального\n");
        }
        else{
            fprintf(fout, "Индекс максимального элемента не больше индекса минимального\n");
        }
    }
    else {
        fprintf(fout, "Не все элементы массива C кратны 5\n");
    }

    FreeVector(&A);
    FreeVector(&B);
    FreeVector(&C);
    fclose(fout);
}

//защита
    int k;
        do {
        printf("Введите значение k (k != 0): ");
        scanf("%i", &k);
    } while (k == 0);

    int found = 0;
    fprintf(fout, "\nЗащита: k = %i\n", k);

    int ilastA;
    LastEven(&ilastA, nA, A);
    if (ilastA == nA) {
        fprintf(fout, "Массив A: чётных элементов нет\n");
    }
    else if (ilastA == 0) {
        fprintf(fout, "Массив A: последний чётный элемент первый\n");
    }
    else {
        int imaxA;
        MaxKratnoBefore(&imaxA, nA, A, k, ilastA);
        if (imaxA == nA) {
            fprintf(fout, "Массив A: до последнего чётного элемента (индекс %i) нет элементов, кратных %i\n", ilastA+1, k);
        }
        else {
            fprintf(fout, "Массив A: максимальный элемент, кратный %i, до последнего чётного: %i (индекс %i)\n", k, A[imaxA], imaxA+1);
            found = 1;
        }
    }

    int ilastB;
    LastEven(&ilastB, nB, B);
    if (ilastB == nB) {
        fprintf(fout, "Массив B: чётных элементов нет\n");
    }
    else if (ilastB == 0) {
        fprintf(fout, "Массив B: последний чётный элемент первый, до него элементов нет\n");
    }
    else {
        int imaxB;
        MaxKratnoBefore(&imaxB, nB, B, k, ilastB);
        if (imaxB == nB) {
            fprintf(fout, "Массив B: до последнего чётного элемента (индекс %i) нет элементов, кратных %i\n", ilastB+1, k);
        }
        else {
            fprintf(fout, "Массив B: максимальный элемент, кратный %i, до последнего чётного: %i (индекс %i)\n", k, B[imaxB], imaxB+1);
            found = 1;
        }
    }

    int ilastC;
    LastEven(&ilastC, nC, C);
    if (ilastC == nC) {
        fprintf(fout, "Массив C: чётных элементов нет\n");
    }
    else if (ilastC == 0) {
        fprintf(fout, "Массив C: последний чётный элемент первый, до него элементов нет\n");
    }
    else {
        int imaxC;
        MaxKratnoBefore(&imaxC, nC, C, k, ilastC);
        if (imaxC == nC) {
            fprintf(fout, "Массив C: до последнего чётного элемента (индекс %i) нет элементов, кратных %i\n", ilastC+1, k);
        }
        else {
            fprintf(fout, "Массив C: максимальный элемент, кратный %i, до последнего чётного: %i (индекс %i)\n", k, C[imaxC], imaxC+1);
            found = 1;
        }
    }

    if (found == 0) {
        fprintf(fout, "Искомый элемент не найден ни в одном из массивов\n");
    }
