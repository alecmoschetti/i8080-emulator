#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include "cpu.h"

// Addition and subtraction
void op_add(struct CPUState *state);
void op_adc(struct CPUState *state);
void op_sub(struct CPUState *state);
void op_sbb(struct CPUState *state);

// Increment/decrement reg
void op_inx(struct CPUState *state);
void op_dcx(struct CPUState *state);
void op_inr(struct CPUState *state);
void op_dcr(struct CPUState *state);

// Double add
void op_dad(struct CPUState *state);

// Add/subtract immediates
void op_adi(struct CPUState *state);
void op_aci(struct CPUState *state);
void op_sui(struct CPUState *state);
void op_sbi(struct CPUState *state);

#endif
