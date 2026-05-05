#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include "cpu.h"

void op_add(struct CPUState *state);
void op_adc(struct CPUState *state);
void op_sub(struct CPUState *state);

#endif
