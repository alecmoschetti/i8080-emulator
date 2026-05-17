#include "hardware.h"
#include "mem.h"

// This function is similar to the opcode handler `op_rst`
// except that it's not a CPU instruction to be called by a program
// but rather for the system bus to send the interrupt vector to the CPU.
// This function should be called at the screen refresh cycle times.
// This is based on Kevin's (emulator101 author) `GenerateInterrupt` function.
void send_interrupt(struct CPUState *state, enum RSTVector rst)
{
    if (state && state->enable_interrupt)
    {
        // The interrupt handler should not be interrupted,
        // The handler at rst location will re-enable interrupts via EI
        state->enable_interrupt = 0;

        // Push return address (current PC) onto the stack
        uint16_t ret_addr = state->pc;

        state->sp -= 1;
        mem_write(state, state->sp, (ret_addr >> BYTE_SHIFT) & BYTE_MASK);
        state->sp -= 1;
        mem_write(state, state->sp, ret_addr & BYTE_MASK);

        // Set PC to the correct interrupt handler pointed at by rst
        state->pc = (uint16_t)rst;
    }
}
