#ifndef   __FFT_H__
#define   __FFT_H__

#include  <stdint.h>

#define   DFT_WIDTH   512
#define   PI          3.14159265358979323846
#define   Q15_ROUND   (1 << 14)

typedef struct {
  int32_t re;
  int32_t im;
} complex_t;

typedef struct {
  double re;
  double im;
} complex_ref_t;

// Add two complex numbers
complex_t ComplexAdd(complex_t A, complex_t B);

// Sub two complex numbers
complex_t ComplexSub(complex_t A, complex_t B);

// Mult two complex numbers
complex_t ComplexMult(complex_t A, complex_t B);

// Rorder input values pre-computation
void ReversePermute(int *x, complex_t *X);

// Computes a single butterfly
void FFTButterfly(complex_t *X, int stride, int k);

// Calls ReversePermute and FFTStage to allow for FFT computation
void ComputeFFT(int *x, complex_t *X);

/*********** FUNCTION ARCHIVE ***********/
/*The following functions were developed for convenience but are left unused*/

// Used to compute the DFT of an input signal
// Used to verify correctness of recursive and iterative FFTs
//
void ComputeDFT(int *x, complex_ref_t *X);

// Used to compute the FFT of an input signal recursively
// Used to develop FFTButterflyGroup() and ComputeFFT()
//
void RecursiveFFT(complex_t *X, int N);

#endif // __FFT_H__
