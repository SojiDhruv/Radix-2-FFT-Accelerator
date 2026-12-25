#include <stdint.h>
#include "helpers.h"
#include "types.h"

complex_t ComplexAdd(complex_t a, complex_t b){
  complex_t s;
  s.re = (int32_t)((int64_t)a.re + b.re);
  s.im = (int32_t)((int64_t)a.im + b.im);
  return s;
}

complex_t ComplexSub(complex_t a, complex_t b){
  complex_t d;
  d.re = (int32_t)((int64_t)a.re - b.re);
  d.im = (int32_t)((int64_t)a.im - b.im);
  return d;
}

complex_t ComplexMult(complex_t a, complex_t b){
  complex_t p;
  int64_t re, im;

  re = ((int64_t)a.re * b.re - (int64_t)a.im * b.im + Q15_ROUND) >> 15;
  im = ((int64_t)a.re * b.im + (int64_t)a.im * b.re + Q15_ROUND) >> 15;
  
  p.re = (int32_t)re;
  p.im = (int32_t)im;
  
  return p;
}
