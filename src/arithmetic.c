#include "arithmetic.h"
#include "mem.h"

// NOLINTBEGIN(readability-magic-numbers)
// ADD REG
// Adds REG to accumulator A
void op_add(struct CPUState *state)
{
    // Uses 16 bits to capture any carry
    uint16_t result = 0;
    uint16_t addend = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    // Extract lower 4 bits
    // TODO: Implement function that takes in the state and the lower 4 bytes
    // of op, and returns a pointer to the corresponding register inside of
    // CPUState
    switch (op & 0x0F)
    {
    case 0: // ADD B
        addend = state->b;
        break;
    case 1: // ADD C
        addend = state->c;
        break;
    case 2: // ADD D
        addend = state->d;
        break;
    case 3: // ADD E
        addend = state->e;
        break;
    case 4: // ADD H
        addend = state->h;
        break;
    case 5: // ADD L
        addend = state->l;
        break;
    case 6: // ADD M
    {
        addend = get_pseudoreg_m_val(state);
        break;
    }
    case 7: // ADD A (double the accum)
        addend = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    result = (uint16_t)state->a + addend;
    set_flags(state, result);
    state->a = result & 0xFF;
}
// NOLINTEND(readability-magic-numbers)
