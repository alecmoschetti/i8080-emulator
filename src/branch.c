#include "branch.h"
#include "cpu.h"
#include "mem.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool condition_is_true(uint8_t opcode, struct CPUState *state)
{
    uint8_t is_unconditional = opcode & 0x01;
    if (is_unconditional)
    {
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
    uint8_t opcode = mem_read(state, state->pc - 1);

    if (condition_is_true(opcode, state))
    {
        uint16_t low = (uint16_t)mem_read(state, state->sp);
        uint16_t high = (uint16_t)mem_read(state, state->sp + 1);

        state->pc = (high << 8) | low;
        state->sp += 2;
    }
}

void op_jump(struct CPUState *state)
{
    // Grab the opcode. Emulate has already incremented PC.
    uint8_t opcode = mem_read(state, state->pc - 1);

    uint16_t low = (uint16_t)mem_read(state, state->pc);
    uint16_t high = (uint16_t)mem_read(state, state->pc + 1);
    uint16_t target = (high << 8) | low;

    if (condition_is_true(opcode, state))
    {
        state->pc = target;
    }
    else
    {
        // Skip over the immediate address
        state->pc += 2;
    }
}

void op_call(struct CPUState *state)
{
    // Grab the opcode. Emulate has already incremented PC.
    uint8_t opcode = mem_read(state, state->pc - 1);

    uint16_t low = (uint16_t)mem_read(state, state->pc);
    uint16_t high = (uint16_t)mem_read(state, state->pc + 1);
    uint16_t target = (high << 8) | low;

    if (condition_is_true(opcode, state))
    {
        // Return address = PC after immediate operands
        uint16_t return_address = state->pc + 2;

        // Push return address onto stack (high byte first)
        state->sp -= 1;
        mem_write(state, state->sp, (return_address >> 8) & 0xFF);
        state->sp -= 1;
        mem_write(state, state->sp, return_address & 0xFF);

        // Jump to target
        state->pc = target;
    }
    else
    {
        // Skip over immediate operands
        state->pc += 2;
    }
}

void op_pchl(struct CPUState *state)
{
    state->pc = get_hl(state);
}

void op_rst(struct CPUState *state)
{
    // Grab the opcode. Emulate has already incremented PC.
    uint8_t opcode = mem_read(state, state->pc - 1);

    // Extract RST number (bits 5–3)
    uint8_t rst_num = (opcode >> 3) & 0x07;
    uint16_t target = rst_num * 8;

    // Return address is current PC
    uint16_t return_address = state->pc;

    // Push return address
    state->sp -= 1;
    mem_write(state, state->sp, (return_address >> 8) & 0xFF);
    state->sp -= 1;
    mem_write(state, state->sp, return_address & 0xFF);

    // Jump to restart vector
    state->pc = target;
}
