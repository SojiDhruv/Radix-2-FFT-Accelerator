#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "fft.h"

int Compare(complex_ref_t *DFT, complex_t *FFT);
void PrintFFT(complex_t *X);
void PrintDFT(complex_ref_t *X);
void CycleParallel(complex_t *X);
void CycleReuse(void);

int Stride = 1;
int N = DFT_WIDTH;

int Input[32] = {
  3, -1,  4,  1, -5,  9,  2, -6,
  5,  3, -5,  8,  9, -7,  9,  3,
 -2,  3,  8, -4,  6,  2, -6,  4,
  3, -3,  8,  3, -2,  7, -9,  5
};

int main(void){
  complex_t *FFT = malloc(DFT_WIDTH * sizeof(complex_t));
  complex_ref_t *DFT = malloc(DFT_WIDTH * sizeof(complex_ref_t));

  int cycles = 0;

  ReversePermute(Input, FFT);

  while (Stride <= DFT_WIDTH / 2){
    CycleParallel(FFT);
    cycles++;
  }
  
  ComputeDFT(Input, DFT);
  
  printf("FFT: \n");
  PrintFFT(FFT);
  printf("DFT: \n");

  PrintDFT(DFT);
  
  if (!Compare(DFT, FFT)){
    return 0;
  }

  int time_ns = cycles * 10; // 100 Mhz clock

  printf("Parallel Cycles: %d\n", cycles);
  printf("Time in ns: %d\n", time_ns);

  free(FFT);
  free(DFT);

  return 0;
}

// this structure has multiple butterflies in parallel
// N/2 butterflies at a time
// Each cycle is a 1 clock cycle -> log2(N) total cycles
//
void CycleParallel(complex_t *X){
  for (int i=0; i < N; i += 2){
    for (int k=0; k < Stride; k++){
      FFTButterfly(X + i * Stride, Stride, k);
    }
  }
 
  Stride *= 2;
  N /= 2;
}

// This architecture will reuse a single butterfly, repeating N/2 times per stage
// Each butterfly is 1 clock cycle -> N/2 * log2(N) total cycles
//
void CycleReuse(void){
   
}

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

  for (size_t k = 0; k < DFT_WIDTH; k++) {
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
