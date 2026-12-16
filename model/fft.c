#include <string.h>
#include <math.h>
#include "fft.h"

#define PI 3.14159265358979323846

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
  P.re = A.re * B.re + A.im * B.im;
  P.im = A.re * B.im + A.im * B.re;
  return P;
}

void ReversePermute(int *x){
  if (x == NULL){
    return;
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
      int swap = x[rev];
      x[rev] = x[i];
      x[i] = swap;
    }
    rev = 0;
  }
}

void FFTStage(complex_t *X, int N){
  if (N == 1){
    return;
  }

  complex_t A, B, T;
  int stride = N/2;

  FFTStage(X, N/2);
  FFTStage(X + stride, N/2);

  for (int k=0; k < stride; k++){
    complex_t W = {cos(2 * PI * k / N), -sin(2 * PI * k / N)};

    A = X[k];
    B = X[k + stride];

    T = ComplexMult(B, W);

    X[k] = ComplexAdd(A, T);
    X[k + stride] = ComplexSub(A, T);
  }
}

void ComputeFFT(int *x, complex_t *X){
  if (x == NULL || X == NULL){
    return;
  }

  ReversePermute(x);

  for (int i=0; i < DFT_WIDTH; i++){
    X[i].re = x[i];
    X[i].im = 0;
  }

  FFTStage(X, DFT_WIDTH);
}

void ComputeDFT(int *x, complex_t *X){
  if (x == NULL || X == NULL){
    return;
  }

  int n, k;
  memset(X, 0, DFT_WIDTH * sizeof(*X));

  for (int k=0; k < DFT_WIDTH; k++){
    for (int n=0; n < DFT_WIDTH; n++){
      complex_t W = {cos(2 * PI * n * k / DFT_WIDTH), -sin(2 * PI * n * k / DFT_WIDTH)};

      X[k].re = X[k].re + (x[n] * W.re);  // real twiddle component
      X[k].im = X[k].im + (x[n] * W.im);  // complex twiddle component
    }
  }
}