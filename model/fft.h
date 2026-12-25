#ifndef   __FFT_H__
#define   __FFT_H__

#include  <stdint.h>
#include  "memory.h"

void ReversePermute(int *x, complex_t *X);
void FFTButterfly(coefficients_t *C);
int CycleReuse(bank_t *B0, bank_t *B1);

#endif // __FFT_H__
