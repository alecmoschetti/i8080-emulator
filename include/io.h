#ifndef IO_H
#define IO_H

#include "types.h"

#define OUT 0xD3
#define IN  0xDB
#define DI  0xF3
#define EI  0xFB

void op_out(struct CPUState *state);
void op_in(struct CPUState *state);
void op_di(struct CPUState *state);
void op_ei(struct CPUState *state);

#endif
