#include "logic.h"
#include "mem.h"
#include "cpu.h"

// NOLINTBEGIN(readability-magic-numbers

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
// The carry bit is cleared, aux carry is set to the OR'ing of bits 3 of acc and
// the other operand.
void op_ana(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t reg = opcode & 0x07; // get lowest 3 bits of opcode

    // capture the accumulator and the operand explicitly to enable AC behavior
    uint8_t acc = state->a;
    uint8_t operand;

    // Switch for the 8 cases of ANA:
    switch (reg)
    {
    case 0: // ANA B
        operand = state->b;
        break;
    case 1: // ANA C
        operand = state->c;
        break;
    case 2: // ANA D
        operand = state->d;
        break;
    case 3: // ANA E
        operand = state->e;
        break;
    case 4: // ANA H
        operand = state->h;
        break;
    case 5: // ANA L
        operand = state->l;
        break;
    case 6: // ANA M
    {
        operand = get_pseudoreg_m_val(state);
        break;
    }
    case 7: // ANA A
        operand = acc;
        break;
    default:
        unimplemented_instruction(state);
        return;
    }

    // perform the ANDing
    state->a = acc & operand;

    // Set flags (CY and AC will be adjusted later)
    set_flags(state, (uint16_t)state->a);

    // clear CY and compute AC
    state->flags.ac = ((acc | operand) & 0x08) != 0;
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
        uint8_t value = get_pseudoreg_m_val(state);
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
    set_flags(state, (uint16_t)state->a);
    state->flags.ac = 0;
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
        uint8_t value = get_pseudoreg_m_val(state);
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
    set_flags(state, (uint16_t)state->a);
    state->flags.ac = 0;
    state->flags.c = 0;
}

// CMP: Compare Reg or Mem with Accumulator.
// Perform internal subtraction `A - (reg or mem)`.
// Result is used to set appropriate flags, but
// is not stored.
void op_cmp(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t reg = opcode & 0x07; // get lowest 3 bits of opcode

    uint8_t operand;

    // Switch for the 8 cases of CMP:
    switch (reg)
    {
    case 0: // CMP B
        operand = state->b;
        break;
    case 1: // CMP C
        operand = state->c;
        break;
    case 2: // CMP D
        operand = state->d;
        break;
    case 3: // CMP E
        operand = state->e;
        break;
    case 4: // CMP H
        operand = state->h;
        break;
    case 5: // CMP L
        operand = state->l;
        break;
    case 6: // CMP M
    {
        operand = get_pseudoreg_m_val(state);
        break;
    }
    case 7: // CMP A
        operand = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Compute result
    uint16_t result = (uint16_t)state->a - (uint16_t)operand;

    // Set flags based on Result.
    // Carry may not be correct after this, and Aux Carry not currently computed
    // by set_flags function, so those are corrected after set_flags is run.
    // Revisit if/when set_flags changes.
    set_flags(state, result);

    // maybe temporarily - compute Carry here.
    // if A < operand, borrow needed (Carry is set)
    state->flags.c = (state->a < operand);

    // maybe temporarily - compute Aux Carry here.
    // isolate lower 4 bits of A and operand
    uint8_t low_a = state->a & 0x0F;
    uint8_t low_operand = operand & 0x0F;

    // set Aux Carry if low_a < low_operand
    // i.e. if borrow was needed in low part of byte
    state->flags.ac = (low_a < low_operand);
}

// ANI: AND Immediate With Accumulator
// Result is stored back in Accumulator
// Carry is cleared. AC is calculated by ORing
// bit 3 of the operands. Other flags based on
// new value in A.
void op_ani(struct CPUState *state)
{
    // Save original Acc for AC calculation
    uint8_t acc = state->a;

    // PC already incremented, so currently pointing
    // at our immediate value.
    uint8_t imm = mem_read(state, state->pc);
    state->a = state->a & imm;

    // Set flags (Carry and Aux Carry will be corrected
    // after)
    set_flags(state, (uint16_t)state->a);

    // Adjust Carry and Aux Carry
    state->flags.c = 0;
    state->flags.ac = ((acc | imm) & 0x08) != 0;

    // ANI is a two byte instruction, so increment
    // PC one more time.
    state->pc += 1;
}

// XRI: XOR Imm with Accumulator.
// Result stored back in A.
// Carry and Aux Carry cleared.
// Other flags based on new value in A.
void op_xri(struct CPUState *state)
{
    // PC already incremented, so currently pointing
    // at our immediate value.
    uint8_t imm = mem_read(state, state->pc);
    state->a = state->a ^ imm;

    // Set flags (Carry and Aux Carry will be corrected
    // after)
    set_flags(state, (uint16_t)state->a);

    // Adjust Carry and Aux Carry
    state->flags.c = 0;
    state->flags.ac = 0;

    // XRI is a two byte instruction, so increment
    // PC one more time.
    state->pc += 1;
}

// ORI: OR Imm With Accumulator
// Result stored back in A.
// Carry and Aux Carry cleared.
// Other flags based on new value in A.
void op_ori(struct CPUState *state)
{
    // PC already incremented, so currently pointing
    // at our immediate value.
    uint8_t imm = mem_read(state, state->pc);
    state->a = state->a | imm;

    // Set flags (Carry and Aux Carry will be corrected
    // after)
    set_flags(state, (uint16_t)state->a);

    // Adjust Carry and Aux Carry
    state->flags.c = 0;
    state->flags.ac = 0;

    // ORI is a two byte instruction, so increment
    // PC one more time.
    state->pc += 1;
}

// CPI: Compare Imm With Accumulator
// As with CMP: internal subtraction
// performed; result used to set flags,
// not stored anywhere.
void op_cpi(struct CPUState *state)
{
    // PC already incremented, so currently pointing
    // at our immediate value.
    uint8_t imm = mem_read(state, state->pc);
    uint16_t result = state->a - imm;

    // Set flags based on Result.
    // Carry may not be correct after this, and Aux Carry not currently computed
    // by set_flags function, so those are corrected after set_flags is run.
    // Revisit if/when set_flags changes.
    set_flags(state, result);

    // maybe temporarily - compute Carry here.
    // if A < operand, borrow needed (Carry is set)
    state->flags.c = (state->a < imm);

    // maybe temporarily - compute Aux Carry here.
    // isolate lower 4 bits of A and imm
    uint8_t low_a = state->a & 0x0F;
    uint8_t low_imm = imm & 0x0F;

    // set Aux Carry if low_a < low_imm
    // i.e. if borrow was needed in low part of byte
    state->flags.ac = (low_a < low_imm);

    // CPI is a two byte instruction, so increment
    // PC one more time.
    state->pc += 1;
}

// DAA: Decimal Adjust Accumulator
// The eight-bit number in the accumulator is adjusted
// to form two four-bit binary-coded-decimal digits via
// two-step process
// 1. if least significant 4 bits > 9 or AC flag is set, add 6 to
//  lower 4 bits of accumulator
// 2. if most significant 4 bits > 9 or if C flag is set,
//  add 6 to higher 4 bits of accumulator
// All flags affected.
void op_daa(struct CPUState *state)
{
    uint8_t orig_a = state->a;
    bool orig_carry = state->flags.c;

    // Adjustment of lowest 4 bits.
    // Boolean for tracking.
    uint8_t low_four = orig_a & 0x0F;
    bool ac_out = false;

    if (low_four > 9 || state->flags.ac)
    {
        uint8_t low_sum = low_four + 6; // do the adjustment
        ac_out = (low_sum > 0x0F);      // determine if AC will need to be set
        state->a += 0x06;               // Adjust A in prep for next step
    }

    // Adjustment of highest 4 bits.
    // Boolean for tracking.
    uint8_t high_four = (state->a >> 4) & 0x0F;
    bool cy_out = false;

    if (high_four > 9 || orig_carry)
    {
        uint16_t sum = (uint16_t)state->a + 0x60;
        cy_out = (sum > 0xFF); // carry out of bit 7 only if overflow occurs
        state->a = (uint8_t)sum;
    }

    // Set flags (Carry and Aux Carry will be adjusted after)
    set_flags(state, (uint16_t)state->a);

    // Adjust Aux Carry and Carry
    state->flags.ac = ac_out;
    state->flags.c = (cy_out || orig_carry);
}

// NOLINTEND(readability-magic-numbers)
