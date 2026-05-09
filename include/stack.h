#ifndef STACK_H
#define STACK_H

#include "types.h"

// STACK OPCODE CONSTANTS
#define PUSHB   0xC5
#define PUSHD   0xD5
#define PUSHH   0xE5
#define PUSHPSW 0xF5

#define POPC    0xC1;
#define POPD    0xD1;
#define POPH    0xE1;
#define POPPSW  0xF1;

void op_pop(struct CPUState *state);
void op_push(struct CPUState *state);
void op_xthl(struct CPUState *state);
void op_sphl(struct CPUState *state);

#endif
