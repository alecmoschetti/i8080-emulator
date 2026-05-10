#include "arithmetic.h"
#include "mem.h"
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers)
// ADD REG
// Adds REG to accumulator A
void op_add(struct CPUState *state)
{
    // Uses 16 bits to capture any carry
    uint16_t sum = 0;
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

    // Check if there will be an aux carry
    bool aux_carry = aux_carry_add(state->a, addend);
    sum = (uint16_t)state->a + addend;
    set_flags_add(state, sum, aux_carry);
    state->a = sum & 0xFF;
}

// ADC REG
// Adds REG to accumulator A with carry
// A + REG + Carry
// Note: Decided not to call op_add to compute A + REG to prevent flags register
// from being updated before finalizing this operation
void op_adc(struct CPUState *state)
{
    uint16_t sum = 0;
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

    // Check if there will be an aux carry
    bool aux_carry = aux_carry_adc(state->a, addend, carry);
    sum = (uint16_t)state->a + addend + carry;
    set_flags_add(state, sum, aux_carry);
    state->a = sum & 0xFF;
}

// SUB REG
// Subtract REG from accumulator A
// Note about the carry flag:
// If there is NO carry out of the high-order bit, a borrow occured and the
// carry bit must be SET
// Can be used to reset the carry bit and zero the accumulator
void op_sub(struct CPUState *state)
{
    // Uses 16 bits to capture any carry
    uint16_t difference = 0;
    uint16_t subtrahend = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    // Extract lower 4 bits
    switch (op & 0x0F)
    {
    case 0: // SUB B
        subtrahend = state->b;
        break;
    case 1: // SUB C
        subtrahend = state->c;
        break;
    case 2: // SUB D
        subtrahend = state->d;
        break;
    case 3: // SUB E
        subtrahend = state->e;
        break;
    case 4: // SUB H
        subtrahend = state->h;
        break;
    case 5: // SUB L
        subtrahend = state->l;
        break;
    case 6: // SUB M
    {
        subtrahend = get_pseudoreg_m_val(state);
        break;
    }
    case 7: // SUB A (zero the accum)
        subtrahend = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Use two's complement arithmetic to compute the difference
    // Bit-wise negate the subtrahend and add 1
    uint8_t twos_complement = ~subtrahend;
    twos_complement++;

    // Check if there will be an aux carry
    // Can use same helper function since we are adding the two's complement
    bool aux_carry = aux_carry_add(state->a, twos_complement);

    difference = (uint16_t)state->a + twos_complement;
    set_flags_sub(state, difference, aux_carry);
    state->a = difference & 0xFF;
}

// SBB REG
// Subtract REG from accumulator A with borrow
// The carry bit is internally added to REG which is then subtracted from A
// Steps:
// Compute REG + borrow (carry flag)
// Compute two's complement of the resulting value
// Add the two's complement to the accumulator A
// Carry and aux carry flags are set the same as for SUB REG
void op_sbb(struct CPUState *state)
{
    // Uses 16 bits to capture any carry
    uint16_t difference = 0;
    uint16_t subtrahend = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    // Get current value of the carry flag (considered a borrow here)
    uint8_t borrow = state->flags.c;
    // Extract lower 4 bits
    switch (op & 0x0F)
    {
    case 8: // SBB B
        subtrahend = state->b;
        break;
    case 9: // SBB C
        subtrahend = state->c;
        break;
    case 0xA: // SBB D
        subtrahend = state->d;
        break;
    case 0xB: // SBB E
        subtrahend = state->e;
        break;
    case 0xC: // SBB H
        subtrahend = state->h;
        break;
    case 0xD: // SBB L
        subtrahend = state->l;
        break;
    case 0xE: // SBB M
    {
        subtrahend = get_pseudoreg_m_val(state);
        break;
    }
    case 0xF: // SBB A
        subtrahend = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Add borrow to subtrahend
    subtrahend = subtrahend + borrow;

    // Use two's complement arithmetic to compute the difference
    // Bit-wise negate the subtrahend and add 1
    uint8_t twos_complement = ~subtrahend;
    twos_complement++;

    // Check if there will be an aux carry
    // Can use same helper function since we are adding the two's complement
    bool aux_carry = aux_carry_add(state->a, twos_complement);

    difference = (uint16_t)state->a + twos_complement;
    set_flags_sub(state, difference, aux_carry);
    state->a = difference & 0xFF;
}

// INX REG
// Increment Register Pair
// Increments the 16-bit number held in the specified register pair by 1
// Possible register pair operands are: B(C), D(E), H(L), and SP
// Does not affect condition flags
void op_inx(struct CPUState *state)
{
    // Get opcode to determine the register pair
    uint8_t op = mem_read(state, state->pc - 1);
    // Extract upper 4 bits
    switch (op & 0xF0)
    {
    case 0x00: // INX B(C)
    {
        // Combine registers into one register pair
        uint16_t bc_reg_pair = (uint16_t)state->b << 8 | (uint16_t)state->c;
        // Increment the value
        bc_reg_pair++;
        // Store results back in the original registers
        state->b = (bc_reg_pair & 0xFF00) >> 8;
        state->c = bc_reg_pair & 0x00FF;
        break;
    }
    case 0x10: // INX D(E)
    {
        uint16_t de_reg_pair = (uint16_t)state->d << 8 | (uint16_t)state->e;
        de_reg_pair++;
        state->d = (de_reg_pair & 0xFF00) >> 8;
        state->e = de_reg_pair & 0x00FF;
        break;
    }
    case 0x20: // INX H(L)
    {
        uint16_t hl_reg_pair = (uint16_t)state->h << 8 | (uint16_t)state->l;
        hl_reg_pair++;
        state->h = (hl_reg_pair & 0xFF00) >> 8;
        state->l = hl_reg_pair & 0x00FF;
        break;
    }
    case 0x30: // INX SP
        state->sp++;
        break;
    default:
        unimplemented_instruction(state);
    }
}

// DCX REG
// Decrement Register Pair
// Decrements the 16-bit number held in the specified register pair by 1
// Possible register pair operands are: B(C), D(E), H(L), and SP
// Does not affect condition flags
void op_dcx(struct CPUState *state)
{
    // Get opcode to determine the register pair
    uint8_t op = mem_read(state, state->pc - 1);
    // Extract upper 4 bits
    switch (op & 0xF0)
    {
    case 0x00: // DCX B(C)
    {
        // Combine registers into one register pair
        uint16_t bc_reg_pair = (uint16_t)state->b << 8 | (uint16_t)state->c;
        // Decrement the value
        bc_reg_pair--;
        // Store results back in the original registers
        state->b = (bc_reg_pair & 0xFF00) >> 8;
        state->c = bc_reg_pair & 0x00FF;
        break;
    }
    case 0x10: // DCX D(E)
    {
        uint16_t de_reg_pair = (uint16_t)state->d << 8 | (uint16_t)state->e;
        de_reg_pair--;
        state->d = (de_reg_pair & 0xFF00) >> 8;
        state->e = de_reg_pair & 0x00FF;
        break;
    }
    case 0x20: // DCX H(L)
    {
        uint16_t hl_reg_pair = (uint16_t)state->h << 8 | (uint16_t)state->l;
        hl_reg_pair--;
        state->h = (hl_reg_pair & 0xFF00) >> 8;
        state->l = hl_reg_pair & 0x00FF;
        break;
    }
    case 0x30: // DCX SP
        state->sp--;
        break;
    default:
        unimplemented_instruction(state);
    }
}

// INR REG
// Increments REG by 1
// Affects Zero, Sign, Parity, and Aux Carry flags
// Does NOT affect the carry flag
void op_inr(struct CPUState *state)
{
    uint8_t reg_val = 0;
    uint8_t sum = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    switch (op)
    {
    case 0x04: // INR B
        reg_val = state->b;
        state->b++;
        sum = state->b;
        break;
    case 0x0C: // INR C
        reg_val = state->c;
        state->c++;
        sum = state->c;
        break;
    case 0x14: // INR D
        reg_val = state->d;
        state->d++;
        sum = state->d;
        break;
    case 0x1C: // INR E
        reg_val = state->e;
        state->e++;
        sum = state->e;
        break;
    case 0x24: // INR H
        reg_val = state->h;
        state->h++;
        sum = state->h;
        break;
    case 0x2C: // INR L
        reg_val = state->l;
        state->l++;
        sum = state->l;
        break;
    case 0x34: // INR M
    {
        reg_val = get_pseudoreg_m_val(state);
        sum = reg_val + 1;
        set_pseudoreg_m_val(state, sum);
        break;
    }
    case 0x3C: // INR A
        reg_val = state->a;
        state->a++;
        sum = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Check if there will be an aux carry
    bool aux_carry = aux_carry_add(reg_val, 1);
    // Update zero, sign, parity, and aux carry flags
    // This instruction does NOT change the carry flag
    set_sign_flag(state, sum);
    set_zero_flag(state, sum);
    set_aux_carry_flag(state, aux_carry);
    set_parity_flag(state, sum);
}

// DCR REG
// Decrements REG by 1
// Affects Zero, Sign, Parity, and Aux Carry flags
// Does NOT affect the carry flag
void op_dcr(struct CPUState *state)
{
    uint8_t reg_val = 0;
    uint8_t difference = 0;
    // Get opcode to determine REG
    uint8_t op = mem_read(state, state->pc - 1);
    switch (op)
    {
    case 0x05: // DCR B
        reg_val = state->b;
        state->b--;
        difference = state->b;
        break;
    case 0x0D: // DCR C
        reg_val = state->c;
        state->c--;
        difference = state->c;
        break;
    case 0x15: // DCR D
        reg_val = state->d;
        state->d--;
        difference = state->d;
        break;
    case 0x1D: // DCR E
        reg_val = state->e;
        state->e--;
        difference = state->e;
        break;
    case 0x25: // DCR H
        reg_val = state->h;
        state->h--;
        difference = state->h;
        break;
    case 0x2D: // DCR L
        reg_val = state->l;
        state->l--;
        difference = state->l;
        break;
    case 0x35: // DCR M
    {
        reg_val = get_pseudoreg_m_val(state);
        difference = reg_val - 1;
        set_pseudoreg_m_val(state, difference);
        break;
    }
    case 0x3D: // DCR A
        reg_val = state->a;
        state->a--;
        difference = state->a;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Check if there will be an aux carry
    // Pass in the twos complement of 1 as second operand
    bool aux_carry = aux_carry_add(reg_val, 0xFF);
    // Update zero, sign, parity, and aux carry flags
    // This instruction does NOT change the carry flag
    set_sign_flag(state, difference);
    set_zero_flag(state, difference);
    set_aux_carry_flag(state, aux_carry);
    set_parity_flag(state, difference);
}

// DAD
// Double Add - The 16-bit number in the specified register pair is added to
// the 16-bit number held in the HL registers
// The result replaces the contents of HL registers
// Possible register pair operands are: B(C), D(E), H(L), and SP
// Only affects the Carry flag
void op_dad(struct CPUState *state)
{
    uint16_t addend = 0;
    // Get opcode to determine the register pair
    uint8_t op = mem_read(state, state->pc - 1);
    // Extract upper 4 bits
    switch (op & 0xF0)
    {
    case 0x00: // DAD B(C)
        // Combine registers into one register pair
        addend = (uint16_t)state->b << 8 | (uint16_t)state->c;
        break;
    case 0x10: // DAD D(E)
        addend = (uint16_t)state->d << 8 | (uint16_t)state->e;
        break;
    case 0x20: // DAD H(L) - double HL
        addend = (uint16_t)state->h << 8 | (uint16_t)state->l;
        break;
    case 0x30: // DAD SP
        addend = state->sp;
        break;
    default:
        unimplemented_instruction(state);
    }

    // Get value of HL
    uint16_t hl_reg_pair = (uint16_t)state->h << 8 | (uint16_t)state->l;
    // Uses 32 bits to capture any carry
    uint32_t sum = (uint32_t)hl_reg_pair + (uint32_t)addend;
    // Set carry flag if the result overflowed 2 bytes
    state->flags.c = (sum > 0xFFFF);
    // Store upper byte in H, lower byte in L
    state->h = (sum & 0xFF00) >> 8;
    state->l = sum & 0x00FF;
}

// ADI IMM8
// Add 1-byte sized immediate to accumulator A
// Affects all flags
void op_adi(struct CPUState *state)
{
    // Read the immediate value from memory
    uint16_t addend = mem_read(state, state->pc);

    // Check if there will be an aux carry
    bool aux_carry = aux_carry_add(state->a, addend);

    // Use 16 bits to capture any carry out
    uint16_t sum = (uint16_t)state->a + addend;

    // Update the flags
    set_flags_add(state, sum, aux_carry);

    // Store the sum in A
    state->a = sum & 0xFF;

    // This is a 2-byte instruction, increment pc
    state->pc++;
}

// ACI IMM8
// Add 1-byte sized immediate to accumulator A plus the contents of the carry
// bit
// Affects all flags
void op_aci(struct CPUState *state)
{
    // Read the immediate value from memory
    uint16_t addend = mem_read(state, state->pc);
    uint8_t carry = state->flags.c;

    // Check if there will be an aux carry
    bool aux_carry = aux_carry_adc(state->a, addend, carry);

    // Use 16 bits to capture any carry out
    uint16_t sum = (uint16_t)state->a + addend + carry;

    // Update the flags
    set_flags_add(state, sum, aux_carry);

    // Store the sum in A
    state->a = sum & 0xFF;

    // This is a 2-byte instruction, increment pc
    state->pc++;
}

// SUI IMM8
// Subtract 1-byte sized immediate from accumulator A
// Affects all flags
void op_sui(struct CPUState *state)
{
    // Read the immediate value from memory
    uint8_t subtrahend = mem_read(state, state->pc);
    uint8_t twos_complement = ~subtrahend;
    twos_complement++;

    // Check if there will be an aux carry, works same as for ADI
    bool aux_carry = aux_carry_add(state->a, twos_complement);

    // Use 16 bits to capture any carry out
    uint16_t difference = (uint16_t)state->a + twos_complement;

    // Update the flags
    set_flags_sub(state, difference, aux_carry);

    // Store the difference in A
    state->a = difference & 0xFF;

    // This is a 2-byte instruction, increment pc
    state->pc++;
}

// SBI IMM8
// The carry bit is internally added to the byte of the immediate value
// This sum is then subtracted from accumulator A
// Affects all flags
void op_sbi(struct CPUState *state)
{
    // Read the immediate value from memory
    uint8_t subtrahend = mem_read(state, state->pc);
    // Add current value of the carry bit
    subtrahend += state->flags.c;

    uint8_t twos_complement = ~subtrahend;
    twos_complement++;

    // Check if there will be an aux carry, works same as for ADI
    bool aux_carry = aux_carry_add(state->a, twos_complement);

    // Use 16 bits to capture any carry out
    uint16_t difference = (uint16_t)state->a + twos_complement;

    // Update the flags
    set_flags_sub(state, difference, aux_carry);

    // Store the difference in A
    state->a = difference & 0xFF;

    // This is a 2-byte instruction, increment pc
    state->pc++;
}
// NOLINTEND(readability-magic-numbers)
