#ifndef   __VERIFICATION_H__
#define   __VERIFICATION_H__

#include "types.h"

int Compare(complex_ref_t *DFT, complex_t *FFT);
void PrintFFT(complex_t *X);
void PrintDFT(complex_ref_t *X);

#endif  // __VERIFICATION_H__