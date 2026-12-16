#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "fft.h"

void PrintFT(complex_t *X);

int main(void){
  int x[DFT_WIDTH] = {1, 2, 3, 4, 1, 2, 3, 4};
  complex_t *DFT = malloc(DFT_WIDTH * sizeof(complex_t));
  complex_t *FFT = malloc(DFT_WIDTH * sizeof(complex_t));    

  printf("DFT Computation: \n");  // to verify correctness of following FFT computation
  ComputeDFT(x, DFT);
  PrintFT(DFT);

  printf("FFT Computation: \n");
  ComputeFFT(x, FFT);
  PrintFT(FFT);

  free(DFT);
  free(FFT);

  return 0;
}

void PrintFT(complex_t *X){
  const double roundCutoff = 0.005;
  double re, im;

  printf("X[k] = {");

  for (size_t k = 0; k < DFT_WIDTH; k++) {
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