#include <string.h>
#include <math.h>
#include "fft.h"

#define PI 3.14159265358979323846

void ComputeDFT(double *x, complex_t *X, int N){
  int n, k;
  memset(X, 0, N * sizeof(*X));

  for (int k=0; k < N; k++){
    for (int n=0; n < N; n++){
      X[k].re = X[k].re + (x[n] * cos(2 * PI * n * k / N));  // real twiddle component
      X[k].im = X[k].im - (x[n] * sin(2 * PI * n * k / N));  // complex twiddle component
    }
  }
}