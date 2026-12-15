#ifndef   __FFT_H__
#define   __FFT_H__

#define   DFT_WIDTH   8

typedef struct {
  double re;
  double im;
} complex_t;

// Computes the DFT of x
void ComputeDFT(double *x, complex_t *X, int N);

#endif // __FFT_H__