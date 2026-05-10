#include "cpu.h"
#include "mem.h"
#include "stack.h"

// This helper unpacks a uint8_t into the CPUState flags field.
// I did this since direct type-punning via cast
// (e.g. state->flags = *((struct StatusRegister *)&lower))
// violates strict aliasing rules and is undefined behavior.
// So instead, this function extracts each flag field manually.
static inline void unpack_psw(struct CPUState *state, uint8_t psw)
{
    state->flags.s = (psw >> 7) & 1;
    state->flags.z = (psw >> 6) & 1;
    state->flags.pad_5 = 0;
    state->flags.ac = (psw >> 4) & 1;
    state->flags.pad_3 = 0;
    state->flags.p = (psw >> 2) & 1;
    state->flags.pad_1 = 1;
    state->flags.c = psw & 1;
}

// This helper creates and returns a `uint8_t` representing the PSW
// from the current state of the flags register.
// This operation is the inverse of the unpack_psw helper.
static inline uint8_t pack_psw(const struct CPUState *state)
{
    uint8_t psw = 0;

    psw |= (state->flags.s << SIGN_BIT);
    psw |= (state->flags.z << ZERO_BIT);
    // pad 5 and 3 are cleared bits, so no need to update the psw var
    psw |= (state->flags.ac << AC_BIT);
    psw |= (state->flags.p << PAR_BIT);
    // pad 1 is always set
    psw |= (1 << PAD1_BIT);
    // no need to shift on bit zero
    psw |= state->flags.c;

    return psw;
}

// The contents of the specified register pair (retrieved from the opcode)
// are loaded with the values in memory pointed at by the stack pointer.
// The stack pointer address is incremented by 2.
// If PSW was popped, then the flag register is updated accordingly.
void op_pop(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t lower = mem_read(state, state->sp);
    uint8_t higher = mem_read(state, state->sp + 1);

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
    case REG_PSW:
        state->a = higher;
        unpack_psw(state, lower);
        break;
    default: // register pair SP may NOT be specified
        return;
    }

    state->sp += 2;
}

// The contents of the specified register pair (retrieved from the opcode)
// are pushed onto the stack. The stack pointer address decrements by 2.
// The higher register in the pair is written to mem[sp - 1],
// and the lower register in the pair is written to mem[sp - 2].
void op_push(struct CPUState *state)
{
    uint8_t opcode = mem_read(state, state->pc - 1);
    uint8_t lower = 0;
    uint8_t higher = 0;

    switch ((opcode >> SHIFT_RP) & MASK_2_BITS)
    {
    case REG_BC:
        higher = state->b;
        lower = state->c;
        break;
    case REG_DE:
        higher = state->d;
        lower = state->e;
        break;
    case REG_HL:
        higher = state->h;
        lower = state->l;
        break;
    case REG_PSW:
        higher = state->a;
        lower = pack_psw(state);
        break;
    default: // register pair SP may NOT be specified
        return;
    }

    mem_write(state, state->sp - 1, higher);
    mem_write(state, state->sp - 2, lower);
    state->sp -= 2;
}

// Content of the L register is exchanged with the memory pointed at by sp.
// Content of the H register is exchanged with the memory pointed at by sp + 1.
// No advances to PC. No changes in flags. No change to SP address.
void op_xthl(struct CPUState *state)
{
    uint8_t new_l = mem_read(state, state->sp);
    uint8_t new_h = mem_read(state, state->sp + 1);

    mem_write(state, state->sp, state->l);
    mem_write(state, state->sp + 1, state->h);

    state->l = new_l;
    state->h = new_h;
}

// Changes the SP address to whatever is in the register pair HL.
// No advances to PC. No changes in flags.
void op_sphl(struct CPUState *state)
{
    state->sp = get_hl(state);
}
