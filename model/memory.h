#ifndef   __MEMORY_H__
#define   __MEMORY_H__

#include <stdbool.h>
#include "types.h"

// dual port memory
typedef struct{
  complex_t Data[DFT_WIDTH / 2];
  int Conflicts;
  int Reads;
  int Writes;
} bank_t;

bool BankRead(bank_t *B, int addr, complex_t *out);
bool BankWrite(bank_t *B, int addr, complex_t in);
void BankTick(bank_t *B);
int Parity(int addr);
void BankInit(bank_t *B0, bank_t *B1, complex_t *X);
void LoadFFT(bank_t *B0, bank_t *B1, complex_t *X);

#endif    //__MEMORY_H__
