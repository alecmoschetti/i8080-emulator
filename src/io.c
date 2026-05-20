#include "io.h"
#include "mem.h"
#include "types.h"

#include <stdio.h>

// The content of register A is placed on the eight bit
// bi-directional data bys for transmission to the specified port.
void op_out(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);

    // Calls output handler function stored in CPU output_router table at the
    // port #
    output_router rtr = state->output_table[port];
    if (rtr)
    {
        rtr(state->hardware, state->a);
    }
    else
    {
        fprintf(stderr,
                "op_out: Attempted to output to unimplemented port # %02x\n",
                port);
    }
}

// The data placed on the eight bit bi-directional data bus
// by the specified port is moved to register A.
void op_in(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);

    // Calls input handler function stored in CPU input_router table at the port
    // number
    input_router rtr = state->input_table[port];
    if (rtr)
    {
        state->a = state->input_table[port](state->hardware);
    }
    else
    {
        fprintf(stderr,
                "op_in: Attempted to input from unimplemented port # %02x\n",
                port);
    }
}

void op_di(struct CPUState *state)
{
    state->enable_interrupt = 0; // 0 for DI
}

void op_ei(struct CPUState *state)
{
    state->enable_interrupt = 1; // 1 for EI
}
