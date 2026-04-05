#include <stdio.h>

#include "cpu.h"

// Compile time check
#ifndef CPU_H
#error "ERROR! cpu.h was not included!"
#endif

int main(void) {
  printf("cpu.h found and was included successfully! >ᴗ<\n");
  return 0;
}
