#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>

void unimplemented_instruction(struct CPUState *state)
{
    // Decrement the program counter
    state->pc--;
    printf("Error: Unimplemented instruction\n");
    exit(1);
}

void emulate(struct CPUState *state)
{
    unsigned char *opcode = &state->memory[state->pc];
    printf("Fetched opcode: %02x\n", opcode[0]);

    // Fetching the opcode increments the program counter
    state->pc++;

    // clang-format off
    // TODO: Will be refactored into a dispatch table
    switch(*opcode)
    {
        case 0x00: break;        // NOP
        default: unimplemented_instruction(state);
    }
    // clang-format on
}
