#include <stdio.h>
#include <stdlib.h>
#include "53.h"

void VvodMatrix(float ***a, int n, FILE *fin) {
    *a = (float**)malloc(n * sizeof(float*));
    for (int i = 0; i < n; i++) {
    (*a)[i] = (float*)malloc(n * sizeof(float));
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fscanf(fin, "%f", &(*a)[i][j]) != 1) {
                printf("Ошибка чтения матрицы.\n");
                for (int k = 0; k <= i; k++) {
                    free((*a)[k]);
                }
        }
    }
}
}

void VivodMatrixF(float **a, int n, FILE *fout) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(fout, "%5.2f ", a[i][j]);
        }
        fprintf(fout, "\n");
    }
}

int ProverkaDiag(float **a, int n) {
    int fl = 1;
    for (int i = 0; i < n - 1 && fl; i++) {
        if (a[i][i] <= a[i + 1][i + 1]) {
            fl = 0;
        }
    }
    return fl;
}

void Obrabotka(float **a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i][j] < 0) {
                a[i][j] = 0;
            }
        }
    }
}

float Summa(float **a, int n) {
    float s = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            s += a[i][j];
        }
    }
    return s;
}

//защита
void SredRows(float **X, int m, int n, float **S) {
    *S = (float*)malloc(m * sizeof(float));

    for (int i = 0; i < m; i++) {
        (*S)[i] = 0.0;
        int k = 0;

        for (int j = 0; j < n; j++) {
            if (X[i][j] > 0.0) {
                (*S)[i] += X[i][j];
                k++;
            }
        }

        if (k > 0) {
            (*S)[i] /= k;
        }
    }
}

void ObmenRows(float **X, int n, int i) {
    float *buf;
    buf = X[i];
    X[i] = X[i + 1];
    X[i + 1] = buf;
}

void SortRows(float **X, int m, int n, float *S) { //тут должен быть for внутри while а не второй while
    int fl = 1;
    int k = 1;
    int i;
    float *buf;
    float temp;
    while (fl && k < m) {
        fl = 0;
        i = 0;
        while (i < m - k) {
            if (S[i] > S[i + 1]) {
                fl = 1;
                buf = X[i];
                X[i] = X[i + 1];
                X[i + 1] = buf;
                temp = S[i];
                S[i] = S[i + 1];
                S[i + 1] = temp;
            }
            i++;
        }
        k++;
    }
}

void FreeMatrix(float ***a, int n) {
    for (int i = 0; i < n; i++) {
        free((*a)[i]);
    }
    free(*a);
}

