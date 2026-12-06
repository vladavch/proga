
#include <stdio.h>
#include <stdlib.h>
#include "54.h"

void VvodVector(float **x, int nx, FILE *finp54) {
    *x = (float*)malloc(nx * sizeof(float));
    for (int i = 0; i < nx; i++) {
        fscanf(finp54, "%f", &(*x)[i]);
    }
}

void VvodMatrix(float ***a, int n, FILE *fina54) {
    *a = (float**)malloc(n * sizeof(float*));
    for (int i = 0; i < n; i++) {
        (*a)[i] = (float*)malloc(n * sizeof(float));
        for (int j = 0; j < n; j++) {
            fscanf(fina54, "%f", &(*a)[i][j]);
        }
    }
}

void VivodVector(float *x, int nx, FILE *fout) {
    for (int i = 0; i < nx; i++) {
        fprintf(fout, "%5.2f ", x[i]);
    }
    fprintf(fout, "\n");
}

void VivodMatrixF(float **a, int n, FILE *fout) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(fout, "%5.2f ", a[i][j]);
        }
        fprintf(fout, "\n");
    }
}

float MinVector(float *x, int nx) {
    float min = x[0];

    for (int i = 1; i < nx; i++) {
        if (x[i] < min) {
            min = x[i];
        }
    }
    return min;
}

float MaxMatrix(float **a, int n) {
    float max = a[0][0];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] > max) {
                max = a[i][j];
            }
        }
    }
    return max;
}

float SumVector(float *x, int nx) {
    float s = 0;
    for (int i = 0; i < nx; i++) {
        s += x[i];
    }
    return s;
}

float SumPositiveMatrix(float **a, int n) {
    float s = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] > 0) {
                s += a[i][j];
            }
        }
    }
    return s;
}

//защита
int KolMaxMatrix(float **a, int n, float max) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] == max) {
                k++;
            }
        }
    }
    return k;
}

void ObmenChet(float **a, int n) {
    float temp;
    int polovina = n / 2;
    for (int i = 0; i < polovina; i++) {
        for (int j = 0; j < polovina; j++) {
            temp = a[i][j + polovina];
            a[i][j + polovina] = a[i + polovina][j];
            a[i + polovina][j] = temp;
        }
    }
    return;
}

void FreeVectorF(float **x) {
    free(*x);
}

void FreeMatrix(float ***a, int n) {
    for (int i = 0; i < n; i++) {
        free((*a)[i]);
    }
    free(*a);
}
