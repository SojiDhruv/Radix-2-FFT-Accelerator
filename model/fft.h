#ifndef   __FFT_H__
#define   __FFT_H__

#define   DFT_WIDTH   8

typedef struct {
  int re;
  int im;
} complex_t;

// Add two complex numbers
complex_t ComplexAdd(complex_t A, complex_t B);

// Sub two complex numbers
complex_t ComplexSub(complex_t A, complex_t B);

// Mult two complex numbers
complex_t ComplexMult(complex_t A, complex_t B);

// Rorder input values pre-computation
void ReversePermute(int *x);

// Recursively computes a the FFT
void FFTStage(complex_t *X, int N);

// Calls ReversePermute and FFTStage to allow for FFT computation
void ComputeFFT(int *x, complex_t *X);

// Computes the DFT of x
void ComputeDFT(int *x, complex_t *X);

#endif // __FFT_H__