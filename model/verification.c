#include <stdio.h>
#include <math.h>
#include "verification.h"
#include "types.h"

int Compare(complex_ref_t *DFT, complex_t *FFT){
  int errors = 0;
  double tolerance = 0.05;

  for (int i=0; i < DFT_WIDTH; i++){
    double reError = fabs(DFT[i].re - (FFT[i].re / 256.0));
    double imError = fabs(DFT[i].im - (FFT[i].im / 256.0));

    if (reError > tolerance || imError > tolerance){
      printf("Bin %d of FFT is incorrect.\n", i);
      errors++;
    }
  }

  if (errors){
    return 0;
  } else {
    printf("FFT is correct.\n");
    return 1;
  }
}

void PrintFFT(complex_t *X){
  const double roundCutoff = 0.005 * 256;
  double re, im;

  printf("X[k] = {");

  for (int k = 0; k < DFT_WIDTH; k++) {
    if (X[k].re < roundCutoff && X[k].re > -roundCutoff){
      re = 0;
    } else {
      re = X[k].re / 256.0;
    }

    if (X[k].im < roundCutoff && X[k].im > -roundCutoff){
      im = 0;
    } else {
      im = X[k].im / 256.0;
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

void PrintDFT(complex_ref_t *X){
  const double roundCutoff = 0.005;
  double re, im;

  printf("X[k] = {");

  for (int k = 0; k < DFT_WIDTH; k++) {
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