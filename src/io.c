#include "io.h"
#include "mem.h"
#include "types.h"

#include <stdio.h>

// The content of register A is placed on the eight bit
// bi-directional data bus for transmission to the specified port.
void op_out(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);

    // Calls output handler function stored in CPU output_router table at the
    // port #
    if (state->io.write)
    {
        state->io.write(state->io.device, port, state->a);
    }
}

// The data placed on the eight bit bi-directional data bus
// by the specified port is moved to register A.
void op_in(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);

    // Calls input handler function stored in CPU input_router table at the port
    // number
    if (state->io.read)
    {
        state->a = state->io.read(state->io.device, port);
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
