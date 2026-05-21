#ifndef HARDWARE_H
#define HARDWARE_H

#include "types.h"

#define BYTE_MASK  0xFF
#define BYTE_SHIFT 0x08

// RST VECTORS
enum RSTVector
{
    RST_1 = 0x0008,
    RST_2 = 0x0010,
};

void send_interrupt(struct CPUState *cpu, enum RSTVector rst);
void wire_hardware(struct CPUState *cpu, struct Hardware *hw);
void build_io_tables(struct Hardware *hw);
uint8_t input_test(struct Hardware *hardware);
void output_test(struct Hardware *hardware, uint8_t val);
uint8_t shift_read(struct Hardware *hw);
void shift_set_offset(struct Hardware *hw, uint8_t val);
void shift_write(struct Hardware *hw, uint8_t val);

#endif
