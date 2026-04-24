#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>

void unimplemented_instruction(CPUState_t *state)
{
    // Decrement the program counter
    state->program_ctr--;
    printf("Error: Unimplemented instruction\n");
    exit(1);
}

void emulate(CPUState_t *state)
{
    unsigned char *opcode = &state->memory[state->program_ctr];

    // Fetching the opcode increments the program counter
    state->program_ctr++;

    // clang-format off
    // TODO: Will be refactored into a dispatch table
    switch(*opcode)
    {
        case 0x00: break;        // NOP
        default: unimplemented_instruction(state);
    }
    // clang-format on
}
