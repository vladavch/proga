#include <stdio.h>
#include <malloc.h>
#include <locale.h>
#include "lab42.h"

int main() {
    float **A;
    float *B;
    int n;
    FILE *fin, *fout;

    setlocale(LC_ALL,"Russian");

    do{
        printf("Количество строк и столбцов n: ");
        scanf("%i", &n);
    }while (n<=0 || n>4);

    fin = fopen("finA.txt", "r");
    VvodMatrix(fin, &A, n);
    fclose(fin);

    B2(A, &B, n);
//защита
    fout = fopen("fout.txt", "w");
    VivodMassiv(B, n, fout);
    if (NalichiePlus(A, n)) {
        int first = PervStolbec(A, n);
        int col = MinKolvo(A, n, first);
        fprintf(fout, "Столбец с минимальным количеством положительных: %3i\n", col + 1);
    }
    else {
        fprintf(fout, "Подходящего столбца нет\n");
    }
    fclose(fout);

    FreeMatrix(A, n);
    FreeMassiv(B);
}


