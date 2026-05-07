#include "branch.h"
#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool condition_is_true(uint8_t opcode, struct CPUState *state)
{
    uint8_t is_unconditional = opcode & 0x01;
        if (is_unconditional) {
            return true;
        }
    uint8_t ccc_code = (opcode >> 3) & 0x07;

    switch (ccc_code)
        {
        case 0: // Not Zero
            return state->flags.z == 0;
        case 1: // Zero
            return state->flags.z == 1;
        case 2: // No Carry
            return state->flags.c == 0;
        case 3: // Carry
            return state->flags.c == 1;
        case 4: // Parity Odd
            return state->flags.p == 0;
        case 5: // Parity Even
            return state->flags.p == 1;
        case 6: // Positive
            return state->flags.s == 0;
        case 7: // Minus/Negative
            return state->flags.s == 1;
        default:
            // Code should never get here, but makes the linter happy
            return false;
        }
}

// Return operations.  Analyses the ccc code and the conditional flag
// to determine proper routing
void op_return(struct CPUState *state)
{
    // Grab the opcode. Emulate has already incremented PC.
    uint8_t opcode = state->memory[state->pc - 1];

    if (condition_is_true(opcode, state))
    {
        uint16_t low = state->memory[state->sp];
        uint16_t high = state->memory[state->sp + 1];

        state->pc = (high << 8) | low;
        state->sp += 2;
    }
}

// void op_jump(struct CPUState *state)
// {
    
// }