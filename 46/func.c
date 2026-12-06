#include <stdio.h>
#include <stdlib.h>
#include "46.h"

void VvodVector(float **x, int nx, FILE *fin){
    *x = (float*)malloc(nx * sizeof(float));
    for (int i = 0; i < nx; i++) {
        fscanf(fin, "%f", &(*x)[i]);
    }
}

void VivodVector(float *x, int nx, FILE *fout){
    for (int i = 0; i < nx; i++) {
        fprintf(fout, "%5.2f ", x[i]);
    }
    fprintf(fout, "\n");
}

void VivodNomera(int *x, int nx, FILE *fout){
    for (int i = 0; i < nx; i++) {
        fprintf(fout, "%i ", x[i]);
    }
    fprintf(fout, "\n");
}

int PervyjVne(float *x, int nx, float l, float h){
    int i = 0;
    int nom = 0;
    while (i < nx && nom == 0) {
        if (x[i] < l || x[i] > h) {
            nom = i + 1;
        }
        i++;
    }
    return nom;
}

void SozdatNomera(int **result, int *nresult, int pos){
    *result = (int*)malloc(sizeof(int));
    (*result)[0] = pos;
    *nresult = 1;
}

void DopolnitVne(float *x, int nx, float l, float h, int **result, int *nresult){
        for (int i = (*result)[0]; i < nx; i++) {
            if (x[i] < l || x[i] > h) {
                *result = (int*)realloc(*result, (*nresult + 1) * sizeof(int));
                (*result)[*nresult] = i + 1;
                (*nresult)++;
            }
        }
}

//защита
void SozdatPamyat(float **y, float val) {
    *y = (float*)malloc(1 * sizeof(float));
    (*y)[0] = val;
    return;
}

void DobavitOstalnye(float **y, int *ny, int nx, float *x, float l, float h, int i0) {
    for (int i = i0; i < nx; i++) {
        if (i % 2 == 1 && (x[i] < l || x[i] > h)) {
            *y = (float*)realloc(*y, (*ny + 1) * sizeof(float));
            (*y)[*ny] = x[i];
            (*ny)++;
        }
    }
    return;
}

void FreeVectorF(float **x) {
    free(*x);
}

void FreeVectorI(int **x) {
    free(*x);
}
