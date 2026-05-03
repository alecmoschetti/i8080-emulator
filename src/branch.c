#include "branch.h"
#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Return operations.  Analyses the ccc code and the conditional flag
// to determine proper routing
void op_return(struct CPUState *state)
{
    // Grab the opcode. Emulate has already incremented PC.
    uint8_t opcode = state->memory[state->pc - 1];
    // Extract CCC to figure out which return instruction is needed
    uint8_t ccc_code = (opcode >> 3) & 0x07;
    uint8_t is_unconditional = opcode & 0x01;

    bool should_return = false;

    if (is_unconditional)
    {
        should_return = true;
    } else
    {
        switch (ccc_code)
        {
        case 0: // RNZ op code
            should_return = (state->flags.z == 0);
            break;
        case 1: // RZ op code
            should_return = (state->flags.z == 1);
            break;
        case 2: // RNZ op code
            should_return = (state->flags.c == 0);
            break;
        case 3: // RC op code
            should_return = (state->flags.c == 1);
            break;
        case 4: // RPO op code
            should_return = (state->flags.p == 0);
            break;
        case 5: // RPE op code
            should_return = (state->flags.p == 1);
            break;
        case 6: // RP op code
            should_return = (state->flags.s == 0);
            break;
        case 7: // RM op code
            should_return = (state->flags.s == 1);
            break;
        default:
            // Code should never gets here, but makes the linter happy
            should_return = false;
            break;
        }
    }

    if (should_return)
    {
        uint16_t low = state->memory[state->sp];
        uint16_t high = state->memory[state->sp + 1];

        state->pc = (high << 8) | low;
        state->sp += 2;
    }
}