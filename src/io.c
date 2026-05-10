#include "io.h"
#include "mem.h"

// The content of register A is placed on the eight bit
// bi-directional data bys for transmission to the specified port.
void op_out(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);
    // TODO:		After I/O WRITE API function in place,
    // 				call function passing in reg a to specified port.
    (void)port; // temporarily placate linter
}

// The data placed on the eight bit bi-directional data bus
// by the specified port is moved to register A.
void op_in(struct CPUState *state)
{
    uint8_t port = mem_read(state, state->pc++);
    // TODO: 		After I/O READ/WRITE API functiosn in place,
    // 				assign reg a to result of api call to read from port.
    (void)port; // temporarily placate linter
}

void op_di(struct CPUState *state)
{
    state->enable_interrupt = 0; // 0 for DI
}

void op_ei(struct CPUState *state)
{
    state->enable_interrupt = 1; // 1 for EI
}
