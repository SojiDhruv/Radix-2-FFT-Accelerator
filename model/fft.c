#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fft.h"
#include "lut.h"

#define   PI          3.14159265358979323846
#define   Q15_ROUND   (1 << 14)

void PrintFT(complex_t *X);

complex_t ComplexAdd(complex_t A, complex_t B){
  complex_t S;
  S.re = A.re + B.re;
  S.im = A.im + B.im;
  return S;
}

complex_t ComplexSub(complex_t A, complex_t B){
  complex_t D;
  D.re = A.re - B.re;
  D.im = A.im - B.im;
  return D;
}

complex_t ComplexMult(complex_t A, complex_t B){
  complex_t P;
  P.re = ((int32_t)A.re * B.re - (int32_t)A.im * B.im + Q15_ROUND) >> 15;
  P.im = ((int32_t)A.re * B.im + (int32_t)A.im * B.re + Q15_ROUND) >> 15;
  return P;
}

void ReversePermute(int *x, complex_t *X){
  if (X == NULL){
    return;
  }

  for (int i=0; i < DFT_WIDTH; i++){
    X[i].re = x[i] * 256;  // 8 fractional fixed point bits
    X[i].im = 0;
  }

  int indexRange = (int) log2(DFT_WIDTH);
  int rev = 0;

  for (int i=0; i < DFT_WIDTH; i++){
    int idx = i;
    for (int j=0; j < indexRange; j++){
      rev = (rev << 1) | (idx & 1);
      idx = idx >> 1;
    }
    if (i < rev){
      complex_t swap = X[rev];
      X[rev] = X[i];
      X[i] = swap;
    }
    rev = 0;
  }
}

void FFTButterfly(complex_t *X, int stride, int k){
  complex_t A, B, T;
  int index = (3142LL * k + stride / 2) / stride;

  complex_t W;

  if (index <= 1571){   // first quadrant
    W.re = Sine[1571 - index];
    W.im = -Sine[index];
  } else {              // second quadrant
    W.re = -Sine[index - 1571];
    W.im = -Sine[3142 - index];
  }

  A = X[k];
  B = X[k + stride];

  T = ComplexMult(B, W);

  X[k] = ComplexAdd(A, T);
  X[k + stride] = ComplexSub(A, T);
}

void ComputeFFT(int *x, complex_t *X){
  ReversePermute(x, X);
  int stride = 1;
  int N = DFT_WIDTH;

  while (stride <= DFT_WIDTH / 2){
    for (int i = 0; i < N; i += 2){
      for (int k=0; k < stride; k++){
        FFTButterfly(X + i * stride, stride, k);
      }
    }
    
    stride = stride * 2;
    N = N / 2;
  }
}

/*********** FUNCTION ARCHIVE ***********/
/*The following functions were developed for convenience but are left unused*/

// Used to compute the DFT of an input signal
// Used to verify correctness of recursive and iterative FFTs
//
void ComputeDFT(int *x, complex_ref_t *X){
  if (x == NULL || X == NULL){
    return;
  }

  int n, k;
  memset(X, 0, DFT_WIDTH * sizeof(*X));

  for (int k=0; k < DFT_WIDTH; k++){
    for (int n=0; n < DFT_WIDTH; n++){
      complex_ref_t W = {cos(2 * PI * n * k / DFT_WIDTH), -sin(2 * PI * n * k / DFT_WIDTH)};

      X[k].re = X[k].re + (x[n] * W.re);  // real twiddle component
      X[k].im = X[k].im + (x[n] * W.im);  // complex twiddle component
    }
  }
}

// Used to compute the FFT of an input signal recursively
// Used to develop FFTButterflyGroup() and ComputeFFT()
//
void RecursiveFFT(complex_t *X, int N){
  if (N == 1){
    return;
  }

  complex_t A, B, T;
  int stride = N/2;

  RecursiveFFT(X, N/2);
  RecursiveFFT(X + stride, N/2);

  for (int k=0; k < stride; k++){
    complex_t W = {cos(2 * PI * k / N), -sin(2 * PI * k / N)};

    A = X[k];
    B = X[k + stride];

    T = ComplexMult(B, W);

    X[k] = ComplexAdd(A, T);
    X[k + stride] = ComplexSub(A, T);
  }
}
