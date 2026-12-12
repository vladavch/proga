#include <stdio.h>
#include <malloc.h>
#include "dynamic_m.h"

int main() {
    FILE *in = fopen("input.txt", "r");
    int n, m;
    do{
        printf("Input n:");
        scanf("%i",&n);
    }while(n < 3  n > 20);
    do{
        printf("Input m:");
        scanf("%i",&m);
    }while(m < 3  m > 20);
    float **A;
    Vvod2(in, &A, n, m);
    int *B;
    create_B(&A, n, m, &B);
    FILE *out = fopen("output.txt", "w");
    Vivod2(out,&A,n,m);

    if (zero(&B,n)) {
        fprintf(out, "Net nulevih elementov\n");
    } else {
        Vivod1(out, &B, n);
    }

    int no_neg = count_no_negative(&A, n, m);
    fprintf(out, "Strok bez otrizatelnih elementov: %i\n", no_neg);
}
