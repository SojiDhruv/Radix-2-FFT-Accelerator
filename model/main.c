#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "fft.h"

int Compare(complex_ref_t *DFT, complex_t *FFT);
void PrintFFT(complex_t *X);
void PrintDFT(complex_ref_t *X);
void CycleParallel(complex_t *X);
void CycleReuse(complex_t *X);

int Stride = 1;
int Offset = 1;
int N = DFT_WIDTH;

complex_t Register_U0, Register_U1;
int Cycles_Reuse;

int Input[512] = {
  3, -1,  4,  1, -5,  9,  2, -6,
  5,  3, -5,  8,  9, -7,  9,  3,
 -2,  3,  8, -4,  6,  2, -6,  4,
  3, -3,  8,  3, -2,  7, -9,  5,
  7, -4,  2, -8,  6,  1, -3,  9,
 -6,  5,  0, -2,  8, -7,  4,  1,
 -9,  6,  3, -5,  2,  8, -1,  7,
  4, -6,  9,  0, -3,  5, -8,  2,
 -4,  7,  1, -9,  3,  6, -2,  5,
  8, -3,  4,  0, -7,  2,  9, -1,
  6, -8,  5,  2, -4,  7,  0, -6,
  1,  9, -3,  4, -5,  8,  2, -7,
  5,  0, -9,  6,  3, -1,  7, -4,
 -2,  8,  1, -6,  9,  4, -5,  3,
  0, -7,  6,  5, -8,  2,  4, -3,
  9,  1, -4,  7, -2, -5,  8,  6,
 -5,  2,  7, -1,  4, -8,  6,  0,
  9, -6,  3,  5, -2,  1, -7,  8,
  2, -9,  0,  6, -4,  8,  5, -3,
  7,  1, -6,  9, -5,  4, -2,  3,
 -8,  5,  2, -7,  1,  6, -3,  9,
  4, -2,  8,  0, -6,  7,  3, -5,
  1, -4,  9,  2, -8,  5,  6, -7,
  3,  8, -1,  4, -9,  0,  7, -2,
  6, -3,  5, -8,  2,  9, -4,  1,
 -7,  4,  0,  8, -1,  3, -6,  5,
  9,  2, -5,  7, -3,  6,  1, -8,
  0, -6,  4, -2,  8, -9,  5,  3,
 -1,  7, -4,  6,  0, -5,  9,  2,
  8, -7,  3,  1, -6,  4, -2,  5,
 -3,  9,  6, -5,  7, -1,  2, -4,
  5,  0, -8,  3, -7,  6,  4,  1,
  2, -6,  8, -3,  5,  0, -9,  7,
 -4,  1,  6, -8,  3,  9, -2,  5,
  7, -5,  0,  4, -1,  8, -6,  2,
 -9,  3,  5, -2,  7, -4,  1,  6,
  0,  8, -7,  2, -5,  4,  9, -3,
  6, -1,  3, -9,  5,  7, -4,  0,
 -2,  9,  4, -6,  8,  1, -3,  5,
  7,  0, -5,  6, -8,  2,  4, -1,
 -6,  3,  9, -4,  0,  5, -7,  8,
  1, -8,  6,  2, -3,  7,  5, -9,
  4,  0, -2,  8, -6,  3,  1, -5,
  9, -7,  5, -1,  6, -4,  2,  8,
 -3,  6,  0, -5,  9,  4, -8,  1,
  5, -2,  7,  3, -9,  8,  0, -6,
  2,  4, -1,  9, -7,  5, -3,  6,
 -8,  7,  1, -4,  3, -6,  9,  0,
  8, -5,  2,  6, -1,  0, -4,  7,
  3, -9,  5, -6,  4,  8, -2,  1,
 -7,  6,  9,  0, -3,  2,  5, -8,
  4,  1, -6,  7, -5,  9,  3, -2,
  0, -4,  8,  5, -9,  6, -1,  2,
  7, -3,  1, -8,  9,  4, -6,  5,
 -2,  8,  3, -7,  0,  1,  6, -4,
  5, -9,  7,  2, -6,  3,  8, -1,
  9,  0, -5,  4, -2,  7, -8,  6,
 -1,  5,  2, -4,  8, -3,  0,  9,
  6, -7,  4,  1, -9,  5,  3, -2,
  8,  2, -6,  0,  7, -5,  9, -4,
 -3,  4,  7, -1,  5, -8,  2,  6,
  1, -6,  9,  3, -4,  0,  8, -7,
  5,  7, -2,  6, -8,  1, -3,  4,
 -9,  8,  0, -5,  2,  9, -1,  3
};

//int Input[8] = {1, 2, 3, 4, 1, 2, 3, 4};

int main(void){
  complex_t *FFT_Reuse = malloc(DFT_WIDTH * sizeof (complex_t));
  complex_ref_t *DFT = malloc(DFT_WIDTH * sizeof(complex_ref_t));

  int cycles_par = 0;

  ReversePermute(Input, FFT_Reuse);

  // while (Stride <= DFT_WIDTH / 2){
  //   CycleParallel(FFT_Parallel);
  //   cycles_par++;
  // }

  Stride = 1;
  Cycles_Reuse = 0;

  CycleReuse(FFT_Reuse);
  
  ComputeDFT(Input, DFT);
  
  printf("DFT: \n");
  PrintDFT(DFT);
  printf("FFT: \n");
  PrintFFT(FFT_Reuse);

  if (!Compare(DFT, FFT_Reuse)){
    return 0;
  }

  int time_ns = Cycles_Reuse * 10; // 100 Mhz clock
  double time_us = Cycles_Reuse * 0.010;

  printf("Parallel Cycles: %d\n", Cycles_Reuse);
  printf("Time in ns: %d at 100 MHz\n", time_ns);
  printf("Time in us: %2lf at 100 MHz\n", time_us);

  free(FFT_Reuse);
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

// This structure will have two butterflies in parallel, repeating N/2/2 = N/4 times per stage
// Two butterflies in 1 clock cycle -> N/4 * log2(N) total cycles (without pipeline)
//
void CycleReuse(complex_t *X){
  for (int stage = 1; stage <= log2(DFT_WIDTH); stage++){
    for (int cycle = 0; cycle < N/4; cycle++){
      int b0 = 2 * cycle;
      int b1 = 2 * cycle + 1;

      int d = 1 << (stage - 1);

      int A0 = (2 * d) * (b0 / d) + (b0 % d);
      
      int A1 = (2 * d) * (b1 / d) + (b1 % d);

      int k0 = (b0 % d);
      int k1 = (b1 % d);

      FFTButterfly(X + A0 - k0, Stride, k0);
      FFTButterfly(X + A1 - k1, Stride, k1);

      Cycles_Reuse++;
    }
    Stride *= 2;
  }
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
