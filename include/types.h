#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define IO_PORT_COUNT 256

// Forward declare the Hardware type so the following typedefs know it exists
struct Hardware;

// Input receives a value from a hardware port and stores it in the CPU (in
// accumulator A)
// Returns the value that was stored
typedef uint8_t (*input_router)(struct Hardware *);

// Output sends value from the CPU (from accumulator A) to a hardware port
// Does not return anything
typedef void (*output_router)(struct Hardware *, uint8_t value);

// An IO API 'class' that has functions to read/write from/to any device.
// A device (our hardware struct) is kept generic here so specific game
// hardware can be swapped in and out.
struct IOBus
{
    uint8_t (*read)(void *device, uint8_t port);
    void (*write)(void *device, uint8_t port, uint8_t value);
    void *device;
};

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
    uint8_t l;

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

    // ----- The bus system that connects our cpu <--> hardware -----
    struct IOBus io;

    // ----- Flags -----
    // Note: Accumulator register A and flags together are called PSW (Program
    // Status Word), can be pushed to or popped from the stack
    struct StatusRegister flags;

    // ----- Interrupt Handler -----
    uint8_t enable_interrupt;

    // ----- halted flag of op_hlt and emulate loop -----
    bool halted;
};

struct ShiftRegister
{
    // holds shift register (16-bit value - 8 bits written or read at a time
    uint16_t value;
    // shift offset (range 0-7)
    uint8_t offset;
};

struct Hardware
{
    // IN ports
    uint8_t inp0;
    uint8_t inp1;
    uint8_t inp2;
    // OUT ports
    uint8_t sound1;   // stretch goal
    uint8_t sound2;   // stretch goal
    uint8_t watchdog; // Unused according to Kevin (emulator101.com)

    struct ShiftRegister shift; // Both IN/OUT ports
    // These are dispatch tables for I/O ports to their specific implementation
    // functions for the hardware (similar to our opcode router table)
    // Indexed by port number
    input_router input_table[IO_PORT_COUNT];
    output_router output_table[IO_PORT_COUNT];
    uint8_t test_val;
};

struct Cabinet
{
    struct CPUState cpu;
    struct Hardware hardware;
};

#endif
