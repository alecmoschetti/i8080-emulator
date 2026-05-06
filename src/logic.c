#include "logic.h"
#include "mem.h"

// STC: Set Carry
// Sets the carry bit to 1
void op_stc(struct CPUState *state)
{
    state->flags.c = 1;
}

// CMC: Complement Carry
// If carry bit = 1, reset to 0. If carry bit = 0,
// set to 1.
void op_cmc(struct CPUState *state)
{
    state->flags.c = !state->flags.c;
}

// CMA: Complement Accumulator
// Each bit of the accumulator is complemented
// (one's complement)
void op_cma(struct CPUState *state)
{
    state->a = ~state->a;
}

// RLC: Rotate Accumulator Left
// Rotates contents of accumulator
// one bit to the left; carry bit is set
// equal to the original highest bit.
void op_rlc(struct CPUState *state)
{
    if (state->a & 0x80)
    {
        state->flags.c = 1;
    }
    else
    {
        state->flags.c = 0;
    }

    state->a = (state->a << 1) | (state->a >> 7);
}

// RRC: Rotate Accumulator Right
// Rotates contents of accumulator
// one bit to the right; carry bit is set
// equal to the original lowest bit.
void op_rrc(struct CPUState *state)
{
    if (state->a & 1)
    {
        state->flags.c = 1;
    }
    else
    {
        state->flags.c = 0;
    }

    state->a = (state->a >> 1) | (state->a << 7);
}

// RAL: Rotate Accumulator Left Through Carry
// Contents of accumulator are rotated one bit
// to the left; high-order bit of A replaces
// Carry bit, while Carry bit replaces high-order
// bit of A. (Essentially 9-bit rotate with the Carry
// as the highest bit.)
void op_ral(struct CPUState *state)
{
    uint8_t old_carry = state->flags.c;
    uint8_t old_msb = (state->a >> 7) & 1;

    state->a = (state->a << 1) | old_carry;

    state->flags.c = old_msb;
}

// RAR: Rotate Accumulator Right Through Carry
// Contents of accumulator are rotated one bit
// to the right; low-order bit of A replaces
// Carry bit, while Carry bit replaces low-order
// bit of A. (Essentially 9-bit rotate with the Carry
// as the lowest bit.)
void op_rar(struct CPUState *state)
{
    uint8_t old_carry = state->flags.c;
    uint8_t old_lsb = state->a & 1;

    state->a = (state->a >> 1) | (old_carry << 7);

    state->flags.c = old_lsb;
}

// ANA: Logical AND Reg or Mem with Accumulator
// The result is stored in the Accumulator.
// The carry bit is cleared, aux carry is set.
void op_ana(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t reg = opcode & 0x07; // get lowest 3 bits of opcode

    // Switch for the 8 cases of ANA:
    switch (reg)
    {
    case 0: // ANA B
        state->a = state->b & state->a;
        break;
    case 1: // ANA C
        state->a = state->c & state->a;
        break;
    case 2: // ANA D
        state->a = state->d & state->a;
        break;
    case 3: // ANA E
        state->a = state->e & state->a;
        break;
    case 4: // ANA H
        state->a = state->h & state->a;
        break;
    case 5: // ANA L
        state->a = state->l & state->a;
        break;
    case 6: // ANA M
    {
        uint16_t addr =
            (state->h << 8) | state->l; // access combined HL register
        uint8_t value = mem_read(state, addr);
        state->a = value & state->a;
        break;
    }
    case 7: // ANA A: A & A = A; nothing changes.
        break;
    default:
        unimplemented_instruction(state);
    }

    // Set flags, then clear Carry.
    // Currently setting AC  *** MAY NOT NEED TO IF THE ORIGINAL FUNCTION
    // EVENTUALLY DOES SO ***
    set_flags_add(state, (uint16_t)state->a, 1);
    // state->flags.ac = 1;
    state->flags.c = 0;
}

// XRA: Logical Exclusive OR Reg or
// Mem with Accumulator.
// Result stored back in A. Carry and
// Aux Carry are both cleared.
void op_xra(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t reg = opcode & 0x07; // get lowest 3 bits of opcode

    // Switch for the 8 cases of XRA:
    switch (reg)
    {
    case 0: // XRA B
        state->a = state->b ^ state->a;
        break;
    case 1: // XRA C
        state->a = state->c ^ state->a;
        break;
    case 2: // XRA D
        state->a = state->d ^ state->a;
        break;
    case 3: // XRA E
        state->a = state->e ^ state->a;
        break;
    case 4: // XRA H
        state->a = state->h ^ state->a;
        break;
    case 5: // XRA L
        state->a = state->l ^ state->a;
        break;
    case 6: // XRA M
    {
        uint16_t addr =
            (state->h << 8) | state->l; // access combined HL register
        uint8_t value = mem_read(state, addr);
        state->a = value ^ state->a;
        break;
    }
    case 7: // XRA A: A^A = 0.
        state->a = 0x00;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Set flags, then clear Carry.
    // Currently clearing AC  *** MAY NOT NEED TO DEPENDING ON ORIGINAL
    // FUNCTION***
    set_flags_add(state, (uint16_t)state->a, 0);
    // state->flags.ac = 0;
    state->flags.c = 0;
}

// ORA: Logical OR Reg or Mem with Accumulator.
// Standard OR, not XOR. Result stored in accumulator.
// Carry and Aux Carry both cleared.
void op_ora(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t reg = opcode & 0x07; // get lowest 3 bits of opcode

    // Switch for the 8 cases of ORA:
    switch (reg)
    {
    case 0: // ORA B
        state->a = state->b | state->a;
        break;
    case 1: // ORA C
        state->a = state->c | state->a;
        break;
    case 2: // ORA D
        state->a = state->d | state->a;
        break;
    case 3: // ORA E
        state->a = state->e | state->a;
        break;
    case 4: // ORA H
        state->a = state->h | state->a;
        break;
    case 5: // ORA L
        state->a = state->l | state->a;
        break;
    case 6: // ORA M
    {
        uint16_t addr =
            (state->h << 8) | state->l; // access combined HL register
        uint8_t value = mem_read(state, addr);
        state->a = value | state->a;
        break;
    }
    case 7: // ORA A: A|A = A; no change.
        break;
    default:
        unimplemented_instruction(state);
    }

    // Set flags, then clear Carry.
    // Currently clearing AC  *** MAY NOT NEED TO DEPENDING ON ORIGINAL
    // FUNCTION***
    set_flags_add(state, (uint16_t)state->a, 0);
    // state->flags.ac = 0;
    state->flags.c = 0;
}

// Scaffold for instructions that will be added for the next PR

void op_cmp(struct CPUState *state)
{
    unimplemented_instruction(state);
}
void op_ani(struct CPUState *state)
{
    unimplemented_instruction(state);
}
void op_xri(struct CPUState *state)
{
    unimplemented_instruction(state);
}
void op_ori(struct CPUState *state)
{
    unimplemented_instruction(state);
}
void op_cpi(struct CPUState *state)
{
    unimplemented_instruction(state);
}
void op_daa(struct CPUState *state)
{
    unimplemented_instruction(state);
}
