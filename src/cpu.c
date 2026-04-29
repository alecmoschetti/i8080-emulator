#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>

void print_CPUState(struct CPUState *state)
{
    // Helper function to print all current members of a given CPUState instance
    printf("----------------------------------------\n");
    printf("Printing current CPU state...\n\n");
    printf("---------- 8-bit Registers ----------\n");
    printf("Reg A:\t\t\t%02x\n", state->a);
    printf("Reg B:\t\t\t%02x\n", state->b);
    printf("Reg C:\t\t\t%02x\n", state->c);
    printf("Reg D:\t\t\t%02x\n", state->d);
    printf("Reg E:\t\t\t%02x\n", state->e);
    printf("Reg H:\t\t\t%02x\n", state->h);
    printf("Reg L:\t\t\t%02x\n", state->l);
    printf("\n---------- 16-bit PC & SP ----------\n");
    printf("Program Counter:\t%04x\n", state->pc);
    printf("Stack Pointer:\t\t%04x\n", state->sp);
    printf("\n---------- Memory at PC ----------\n");
    printf("memory[pc]:\t\t%02x\n", state->memory[state->pc]);
    printf("\n---------- Status Register ----------\n\n");
    printf("  7   6   5   4    3   2   1   0\n");
    printf("----------------------------------\n");
    printf("| S | Z | 0 | AC | 0 | P | 1 | C |\n");
    printf("----------------------------------\n");
    printf("| %u | %u | %u | %u  | %u | %u | %u | %u |\n", state->flags.s,
           state->flags.z, state->flags.pad_5, state->flags.ac,
           state->flags.pad_3, state->flags.p, state->flags.pad_1,
           state->flags.c);
    printf("\n---------- Interrupt Enable ----------\n");
    if (state->enable_interrupt)
    {
        printf("Interrupt:\t\tON\n");
    }
    else
    {
        printf("Interrupt:\t\tOFF\n");
    }
    printf("----------------------------------------\n");
}

// This function counts the set bits in result
// If that count is even, returns True
// Otherwise, returns False
bool parity(uint16_t result)
{
    unsigned count = 0;
    // Get bits from result
    result = result & 0xFF;
    while (result)
    {
        // Removes least significant set bit from result
        // Each time this happens, we increment count since one set
        // bit has been counted and removed
        result &= (result - 1);
        count++;
    }

    return (count % 2 == 0);
}

// This helper function sets the status flags for a calculated result
void set_flags(struct CPUState *state, uint16_t result)
{
    // Check if bit 7 is set, if so, the result is negative and we set the sign
    // flag
    state->flags.s = ((result & 0x80) != 0);
    // Checks if the result is 0, if so, the zero flag is set
    state->flags.z = ((result & 0xFF) == 0);
    // Checks if result overflowed 1 bytes, if so, there was a carry
    state->flags.c = (result > 0xFF);
    // TODO: Set aux carry flag
    // Checks parity, if parity is even(true) set the flag bit
    state->flags.p = parity(result);
}

void unimplemented_instruction(struct CPUState *state)
{
    // Decrement the program counter
    state->pc--;
    printf("Error: Unimplemented instruction\n");
    exit(1);
}

// NOLINTBEGIN(readability-magic-numbers)
void emulate(struct CPUState *state)
{
    unsigned char *opcode = &state->memory[state->pc];
    printf("Fetched opcode: %02x\n", opcode[0]);

    // Fetching the opcode increments the program counter
    state->pc++;

    // clang-format off
    // TODO: Will be refactored into a dispatch table
    uint16_t result = 0;
    uint16_t hl_reg = 0;
    uint16_t m_pseudo_reg = 0;
    switch(*opcode)
    {
        case 0x00: break;        // NOP
        // ----- Arithmetic group -----
        // ADD REG - Add REG to accumulator A
        // Use 16 bits to capture any carry
        case 0x80:               // ADD B
            result = (uint16_t) state->a + (uint16_t) state->b;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x81:               // ADD C
            result = (uint16_t) state->a + (uint16_t) state->c;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x82:               // ADD D
            result = (uint16_t) state->a + (uint16_t) state->d;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x83:               // ADD E
            result = (uint16_t) state->a + (uint16_t) state->e;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x84:               // ADD H
            result = (uint16_t) state->a + (uint16_t) state->h;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x85:               // ADD L
            result = (uint16_t) state->a + (uint16_t) state->l;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x86:               // ADD M (dereferenced HL)
            // H contains most significant 8 bits (must bit shift to the left)
            // L contains the least significant 8 bits
            hl_reg = (uint16_t) state->h << 8 | (uint16_t) state->l;
            m_pseudo_reg = state->memory[hl_reg];
            result = (uint16_t) state->a + m_pseudo_reg;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        case 0x87:               // ADD A (double the accum)
            result = (uint16_t) state->a + (uint16_t) state->a;
            set_flags(state, result);
            state->a = result & 0xFF;
            break;
        default: unimplemented_instruction(state);
    }
    // clang-format on
    // NOLINTEND(readability-magic-numbers)
}
