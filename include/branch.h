#ifndef BRANCH_H
#define BRANCH_H

#include "cpu.h"

void op_return(struct CPUState *state);
void op_jump(struct CPUState *state);
void op_call(struct CPUState *state);
void op_pchl(struct CPUState *state);
void op_rst(struct CPUState *state);

#endif // BRANCH_H