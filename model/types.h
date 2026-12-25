#ifndef   __TYPES_H__
#define   __TYPES_H__

#include <stdint.h>

#define   DFT_WIDTH   512
#define   WIDTH_LOG2  9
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

typedef struct {
  complex_t A;
  complex_t B;
  int stride;
  int k;
} coefficients_t;

#endif // __TYPES_H__
