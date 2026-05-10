#include "control.h"

void op_nop(struct CPUState *state)
{
    (void)state;
}

void op_hlt(struct CPUState *state)
{
    state->halted = true;
}
