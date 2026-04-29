#ifndef CPU_H
#define CPU_H

#include <stdbool.h>
#include <stdint.h>

// Order of bits match the original format of the flags byte
//   7   6   5   4    3   2   1   0
// ----------------------------------
// | S | Z | 0 | AC | 0 | P | 1 | C |
// ----------------------------------
// Using bit fields to pack the values into one bit each
// Pads are named based on their bit position from the above chart
struct StatusRegister
{
    // sign - set if result is negative
    uint8_t s     : 1;

    // zero - set if result is 0
    uint8_t z     : 1;

    // 1 bit of padding, always 0
    uint8_t pad_5 : 1;

    // auxiliary carry - used for binary-coded decimal arithmetic
    uint8_t ac    : 1;

    // 1 bit of padding, always 0
    uint8_t pad_3 : 1;

    // parity - set if number of 1 bits in the result is even
    uint8_t p     : 1;

    // 1 bit of padding, always 1
    uint8_t pad_1 : 1;

    // carry - set if last addition resulted in a carry or
    // if the last subtraction required a borrow
    uint8_t c     : 1;
};

struct CPUState
{
    // ----- 8-bit registers -----
    // Primary accumulator
    uint8_t a;
    // The other six registers can be used as individual 8-bit registers
    // or in 16-bit register pairs BC, DE, and HL
    uint8_t b;
    uint8_t c;
    uint8_t d;
    uint8_t e;
    uint8_t h;
    uint8_t l; // Note: The dereferenced memory location pointed to by HL is
               // also called pseudo-register M

    // ----- 16-bit Stack Pointer and Program Counter -----
    uint16_t sp;
    uint16_t pc;

    // ----- 64KB of memory -----
    // ROM
    // $0000 - $07ff: invaders.h
    // $0800 - $0fff: invaders.g
    // $1000 - $17ff: invaders.f
    // $1800 - $1fff: invaders.d
    // RAM
    // $2000 - $23ff: work RAM
    // $2400 - $3fff: video RAM
    // $4000 -      : RAM mirror
    uint8_t *memory;

    // ----- Flags -----
    // Note: Accumulator register A and flags together are called PSW (Program
    // Status Word), can be pushed to or popped from the stack
    struct StatusRegister flags;

    // ----- Interrupt Handler -----
    uint8_t enable_interrupt;
};

void print_CPUState(struct CPUState *state);
void set_flags(struct CPUState *state, uint16_t result);
bool parity(uint16_t result);
void unimplemented_instruction(struct CPUState *state);
void emulate(struct CPUState *state);

typedef void (*opcode_router)(struct CPUState *state);
void build_opcode_table(void);

#endif
