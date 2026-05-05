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

// ADC REG
// Adds REG to accumulator A with carry
// A + REG + Carry
// Note: Decided not to call op_add to compute A + REG to prevent flags register
// from being updated before finalizing this operation
void op_adc(struct CPUState *state)
{
    uint16_t result = 0;
    uint16_t addend = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    // Get current value of the carry flag
    uint8_t carry = state->flags.c;
    // Extract lower 4 bits
    switch (op & 0x0F)
    {
    case 8: // ADC B
        addend = state->b;
        break;
    case 9: // ADC C
        addend = state->c;
        break;
    case 0xA: // ADC D
        addend = state->d;
        break;
    case 0xB: // ADC E
        addend = state->e;
        break;
    case 0xC: // ADC H
        addend = state->h;
        break;
    case 0xD: // ADC L
        addend = state->l;
        break;
    case 0xE: // ADC M
    {
        addend = get_pseudoreg_m_val(state);
        break;
    }
    case 0xF: // ADC A
        addend = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    result = (uint16_t)state->a + addend + carry;
    set_flags(state, result);
    state->a = result & 0xFF;
}
// NOLINTEND(readability-magic-numbers)
