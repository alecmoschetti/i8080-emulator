#ifndef CTRL_H
#define CTRL_H

#include "types.h"

#define HLT_EXIT_CODE	0x76  // The opcode for HLT

void op_nop(struct CPUState *state);
void op_hlt(struct CPUState *state);

#endif
