#include "cpu.h"
#include "mem.h"
#include "transfer.h"

// I used the static keyword since I don't intend for this function to be shared
// https://www.gnu.org/software/gnu-c-manual/gnu-c-manual.html#Static-Functions
static uint8_t *decode_mov_reg(struct CPUState *state, uint8_t opcode,
                               unsigned shift)
{
    /*
     * The binary fields of the machine opcode for MOV r1, r2
     * as noted in the user manual is:
     * [ 0 1 D D D S S S]
     * This function will shift and bitwise AND
     * to get the values at the corresponding registers.
     *
     * E.g., MOVCB OPCODE 0x48 which is 0100 1000
     * that results with the dst register 001, and the src register 000.
     * In the 8080 manual in chapter 4 The Instruction Set, on page 4-3
     * they outline the 3-bit pattern designating one of the registers:
     * | DDD or SSS | REGISTER NAME |
     * | 111		| A				|
     * | 000		| B				|
     * | 001		| C				|
     * | 010		| D				|
     * | 011		| E				|
     * | 100		| H				|
     * | 101		| L				|
     */

    switch ((opcode >> shift) & MASK_3_BITS)
    {
    case REG_B:
        return &(state->b);
    case REG_C:
        return &(state->c);
    case REG_D:
        return &(state->d);
    case REG_E:
        return &(state->e);
    case REG_H:
        return &(state->h);
    case REG_L:
        return &(state->l);
    case REG_A:
        return &(state->a);
    default:
        return NULL; // Pseudo-register M either MOV r, M op or MOV M, r op
    }
}

// Does not advance the PC register since the operands are encoded
// in the OPCODE itself. Thus this is a 1-byte instruction.
// None of the data transfer instructions touch the flags register.
void op_mov(struct CPUState *state)
{
    if (state)
    {
        uint8_t opcode = mem_read(state, state->pc - 1);
        uint8_t *dst = decode_mov_reg(state, opcode, SHIFT_DST);
        uint8_t *src = decode_mov_reg(state, opcode, SHIFT_SRC);

        // If no src, then it's a MOV r, M (Move from memory)
        uint8_t val_to_move = src ? *src : get_pseudoreg_m_val(state);

        if (!dst) // MOV M, r (Move to memory)
        {
            set_pseudoreg_m_val(state, val_to_move);
        }
        else
        {
            *dst = val_to_move;
        }
    }
}

// MVI is a two-byte instruction thus it should increment pc once.
void op_mvi(struct CPUState *state)
{
    if (state)
    {
        uint8_t opcode = mem_read(state, state->pc - 1);
        uint8_t *dst = decode_mov_reg(state, opcode, SHIFT_DST);

        // if no dst, then it's a MVI M, data (Move to memory)
        if (!dst)
        {
            set_pseudoreg_m_val(state, mem_read(state, state->pc++));
        }
        else
        {
            *dst = mem_read(state, state->pc++);
        }
    }
}

// Advances the PC register by 2 since it reads 2 operands
// for to pass to the specified register pair.
// Byte 2 goes in the lower register, and byte 3 goes in the upper register.
void op_lxi(struct CPUState *state)
{
    if (state)
    {
        uint8_t opcode = mem_read(state, state->pc - 1);
        uint8_t lower = mem_read(state, state->pc++);
        uint8_t higher = mem_read(state, state->pc++);

        /*
         * The binary fields of the machine opcode for LXI rp, data 16
         * as noted in the user manual is:
         * [ 0 0 R P 0 0 0 1]
         * This function will shift and bitwise AND
         * to get the corresponding register pair.
         *
         * E.g., LXIB OPCODE 0x01 which is 0000 0001
         * that results with the register pair BC.
         * In the 8080 manual in chapter 4 The Instruction Set, on page 4-3
         * they outline the 2-bit pattern designating one of the registers:
         * | RP 	| REGISTER PAIR |
         * | 00		| B-C			|
         * | 01		| D-E			|
         * | 10		| H-L			|
         * | 11		| SP			|
         */

        switch ((opcode >> SHIFT_RP) & MASK_2_BITS)
        {
        case REG_BC:
            state->b = higher;
            state->c = lower;
            break;
        case REG_DE:
            state->d = higher;
            state->e = lower;
            break;
        case REG_HL:
            state->h = higher;
            state->l = lower;
            break;
        case REG_SP:
            state->sp = ((uint16_t)higher << SHIFT_BYTE) | (uint16_t)lower;
            break;
        default:
            break;
        }
    }
}

// Advances PC by 2 since it reads two operands
void op_lda(struct CPUState *state)
{
    if (state)
    {
        uint16_t addr = get_addr_from_operands(state);
        uint8_t val = mem_read(state, addr);
        state->a = val;
    }
}

// Does not advance PC further since it gets its operands based on the opcode.
// Follows same decode logic reading the RP from bits 4 and 5 in the opcode.
// Only register pairs BC and DE are used.
void op_ldax(struct CPUState *state)
{
    if (state)
    {
        uint8_t opcode = mem_read(state, state->pc - 1);
        uint16_t rp;

        switch ((opcode >> SHIFT_RP) & MASK_2_BITS)
        {
        case REG_BC:
            rp = get_bc(state);
            break;
        case REG_DE:
            rp = get_de(state);
            break;
        default: // Only register pairs B and D may be specified
            return;
        }

        state->a = mem_read(state, rp);
    }
}

// Advances PC by 2 since it reads two operands
void op_sta(struct CPUState *state)
{
    if (state)
    {
        uint8_t val = state->a;
        uint16_t addr = get_addr_from_operands(state);

        mem_write(state, addr, val);
    }
}

// Does not advance PC further since it gets its operands based on the opcode.
// Follows same decode logic reading the RP from bits 4 and 5 in the opcode.
// Only register pairs BC and DE are used.
void op_stax(struct CPUState *state)
{
    if (state)
    {
        uint8_t opcode = mem_read(state, state->pc - 1);
        uint16_t rp;

        switch ((opcode >> SHIFT_RP) & MASK_2_BITS)
        {
        case REG_BC:
            rp = get_bc(state);
            break;
        case REG_DE:
            rp = get_de(state);
            break;
        default: // Only register pairs B and D may be specified
            return;
        }

        mem_write(state, rp, state->a);
    }
}

// Stores the contents of HL reg pair in memory pointed to by the two operands.
// Advances PC by 2 since it reads two operands
void op_shld(struct CPUState *state)
{
    if (state)
    {
        uint16_t addr = get_addr_from_operands(state);
        mem_write(state, addr, state->l);
        mem_write(state, addr + 1, state->h);
    }
}

// Loads registers H and L from the address pointed to by the two operands
// Advances PC by 2 since it reads two operands
void op_lhld(struct CPUState *state)
{
    if (state)
    {
        uint16_t addr = get_addr_from_operands(state);
        state->l = mem_read(state, addr);
        state->h = mem_read(state, addr + 1);
    }
}

// The contents of registers H and L are exchanged with registers D and E.
// Does not advance PC
void op_xchg(struct CPUState *state)
{
    if (state)
    {
        uint8_t tmp = state->h;

        state->h = state->d;
        state->d = tmp;

        tmp = state->l;

        state->l = state->e;
        state->e = tmp;
    }
}
