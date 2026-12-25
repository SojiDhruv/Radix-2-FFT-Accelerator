#include <stdbool.h>
#include "memory.h"
#include "types.h"

bool BankRead(bank_t *B, int addr, complex_t *out){
  if (B->Reads >= 1){
    B->Conflicts++;
    return false;
  }

  *out = B->Data[addr];
  B->Reads++;
  
  return true;
}

bool BankWrite(bank_t *B, int addr, complex_t in){
  if (B->Writes >= 1){
    B->Conflicts++;
    return false;
  }

  B->Data[addr] = in;
  B->Writes++;

  return true;
}

void BankTick(bank_t *B){
  B->Reads = 0;
  B->Writes = 0;
}

int Parity(int addr){
  int parity = 0;
  int mask = 1;

  for (int i = 0; i < WIDTH_LOG2; i++){
    parity ^= (addr & (mask << i)) >> i;
  }

  if (parity){
    return 1;
  } else {
    return 0;
  }
}

void BankInit(bank_t *B0, bank_t *B1, complex_t *X){
  B0->Conflicts = 0;
  B0->Reads = 0;
  B0->Writes = 0;

  B1->Conflicts = 0;
  B1->Reads = 0;
  B1->Writes = 0;

  for (int addr = 0; addr < DFT_WIDTH; addr++){
    if (!Parity(addr)){
      B0->Data[addr >> 1] = X[addr];
    } else {
      B1->Data[addr >> 1] = X[addr];
    }
  }
}

void LoadFFT(bank_t *B0, bank_t *B1, complex_t *X){
  for (int addr = 0; addr < DFT_WIDTH; addr++){
    if (!Parity(addr)){
      X[addr] = B0->Data[addr >> 1];
    } else {
      X[addr] = B1->Data[addr >> 1];
    }
  }
}
