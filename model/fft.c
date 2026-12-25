#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fft.h"
#include "types.h"
#include "helpers.h"
#include "memory.h"
#include "lut.h"

void ReversePermute(int *x, complex_t *X){
  if (X == NULL){
    return;
  }

  if (x != NULL){
    for (int i=0; i < DFT_WIDTH; i++){
      X[i].re = x[i] * 256;
      X[i].im = 0;
    }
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
      complex_t swap = X[rev];
      X[rev] = X[i];
      X[i] = swap;
    }
    rev = 0;
  }
}

void FFTButterfly(coefficients_t *C){
  int index = C->k * (TWIDDLE_LUT_SIZE / (2 * C->stride));
  complex_t T;
  
  if (index == 0){
    T = C->B;
  } else {
    T = ComplexMult(C->B, Twiddle[index]);
  }

  C->B = ComplexSub(C->A, T);
  C->A = ComplexAdd(C->A, T);
}

// This structure will have one butterfly, repeating N/2 times per stage
// One butterfly in 1 clock cycle -> N/2 * log2(N) total cycles (without pipeline)
//
int CycleReuse(bank_t *B0, bank_t *B1){
  coefficients_t C;
  int cycles = 0;

  C.stride = 1;

  for (int stage = 1; stage <= log2(DFT_WIDTH); stage++){
    for (int cycle = 0; cycle < DFT_WIDTH / 2; cycle++){
      BankTick(B0);
      BankTick(B1);

      int d = 1 << (stage - 1);
      C.k = (cycle % d);

      int addr_A = ((2 * d) * (cycle / d) + (cycle % d));
      int addr_B = (addr_A + d); 

      int ParityA = Parity(addr_A);

      if (!ParityA){
        if (!BankRead(B0, addr_A >> 1, &C.A)){
          printf("Bank 0 read failed.\n");
          return 0;
        }
        if (!BankRead(B1, addr_B >> 1, &C.B)){
          printf("Bank 1 read failed.\n");
          return 0;
        }
      } else {
        if (!BankRead(B1, addr_A >> 1, &C.A)){
          printf("Bank 1 read failed.\n");
          return 0;
        }
        if (!BankRead(B0, addr_B >> 1, &C.B)){
          printf("Bank 0 read failed.\n");
          return 0;
        }        
      }

      FFTButterfly(&C);

      if (!ParityA){
        if (!BankWrite(B0, addr_A >> 1, C.A)){
          printf("Bank 0 read failed.\n");
          return 0;
        }
        if (!BankWrite(B1, addr_B >> 1, C.B)){
          printf("Bank 1 read failed.\n");
          return 0;
        }
      } else {
        if (!BankWrite(B1, addr_A >> 1, C.A)){
          printf("Bank 1 read failed.\n");
          return 0;
        }
        if (!BankWrite(B0, addr_B >> 1, C.B)){
          printf("Bank 0 read failed.\n");
          return 0;
        }        
      }

      cycles++;
    }
    C.stride *= 2;
  }

  return cycles;
}
