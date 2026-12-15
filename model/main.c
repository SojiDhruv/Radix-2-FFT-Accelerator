#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "fft.h"

void PrintDFT(complex_t *X_k, int N);

int main(void){
  double x[DFT_WIDTH] = {1, 2, 3, 4, 1, 2, 3, 4};

  complex_t *X = malloc(DFT_WIDTH * sizeof(complex_t));

  ComputeDFT(x, X, DFT_WIDTH);
  PrintDFT(X, DFT_WIDTH);

  free(X);

  return 0;
}

void PrintDFT(complex_t *X, int N){
  const double roundCutoff = 0.005;
  double re, im;

  printf("X[k] = {");

  for (size_t k = 0; k < N; k++) {
    if (X[k].re < roundCutoff && X[k].re > -roundCutoff){
      re = 0;
    } else {
      re = X[k].re;
    }

    if (X[k].im < roundCutoff && X[k].im > -roundCutoff){
      im = 0;
    } else {
      im = X[k].im;
    }

    if (k > 0){
        printf(", ");
    }

    if (re && im){
      printf("%.2lf %c j%.2lf", re, im < 0 ? '-':'+', fabs(im));
    } else if (im){
      printf("j%.2lf", im);
    } else {
      printf("%.2lf", re);
    }
  }

  printf("}\n");
}