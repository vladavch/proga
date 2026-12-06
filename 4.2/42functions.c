#include <stdio.h>>
#include <malloc.h>
#include "lab42.h"

 void VvodMatrix(FILE *fin, float ***A, int n) {
    *A = (float**)malloc(n * sizeof(float*));
    for (int i = 0; i < n; i++) {
        (*A)[i] = (float*)malloc(n * sizeof(float));
         for (int j = 0; j < n; j++) {
            fscanf(fin, "%f", &(*A)[i][j]);
        }
    }
    return;
}

void VivodMassiv(float *B, int n, FILE *fout) {
    fprintf(fout, "B: ");
    for (int i = 0; i < n; i++) {
        fprintf(fout, "%.1f ", B[i]);
    }
    fprintf(fout, "\n");
}


int maxinrow(float *row, int n, float diagonal) {
    int result=0;
    for (int j = 0; j < n; j++) {
        if (row[j]>diagonal){
            result = 1;
        }
        j++;
    }
    return result;
}


void B2(float **A, float **B, int n) {
    *B = (float*)malloc(n * sizeof(float));
    for (int i = 0; i < n; i++) {
        (*B)[i]=(float)maxinrow(A[i], n, A[i][i]);
        }
        return;
    }

void FreeMatrix(float **A, int n) {
    for (int i = 0; i < n; i++) {
        free(A[i]);
    }
    free(A);
}
void FreeMassiv(float *B){
    free(B);
}

//защита
int KolvoPlus(float **A, int n, int col) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (A[i][col] > 0) {
            count++;
        }
    }
    return count;
}

int NalichiePlus(float **A, int n) {
    int fl = 0;
    int j = 0;
    while (j < n && !fl) {
        if (KolvoPlus(A, n, j) > 0) {
            fl = 1;
        }
        j++;
    }
    return fl;
}

int PervStolbec(float **A, int n) {
    int i = 0;
    int fl = 0;
    while (i < n && !fl) {
        if (KolvoPlus(A, n, i) > 0) {
            fl = 1;
        } else {
            i++;
        }
    }
    return i;
}

int MinKolvo(float **A, int n, int start) {
    int res = start;
    int minCount = KolvoPlus(A, n, start);
    for (int j = n - 1; j >= start; j--) {
        int c = KolvoPlus(A, n, j);
        if (c > 0 && c <= minCount) {
            minCount = c;
            res = j;
        }
    }
    return res;
}



