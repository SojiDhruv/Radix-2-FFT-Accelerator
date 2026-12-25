#include <math.h>
#include <string.h>
#include "reference.h"
#include "types.h"
#include "fft.h"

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

// This structure has multiple butterflies in parallel
// N/2 butterflies at a time
// Each cycle is a 1 clock cycle -> log2(N) total cycles
// Returns the total number of cycles at the end
//
int CycleParallel(complex_t *X){
  coefficients_t C;
  int N = DFT_WIDTH;
  int cycles = 0;

  C.stride = 1;
  C.k = 0;

  while (C.stride <= DFT_WIDTH / 2){
    for (int i=0; i < N; i += 2){
      while (C.k < C.stride){
        C.A = X[C.k + i * C.stride];
        C.B = X[C.k + (i + 1) * C.stride];

        FFTButterfly(&C);
        
        X[C.k + i * C.stride] = C.A;
        X[C.k + (i + 1) * C.stride] = C.B;
        
        C.k++;
      }
      C.k = 0;
    }
    C.stride *= 2;
    N = DFT_WIDTH / C.stride;
    cycles++;
  }

  return cycles;
}
