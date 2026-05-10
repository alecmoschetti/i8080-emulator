#ifndef CTRL_H
#define CTRL_H

#include "types.h"

void op_nop(struct CPUState *state);
void op_hlt(struct CPUState *state);

#endif
