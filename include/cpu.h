#ifndef CPU_H
#define CPU_H

#include "types.h"

// Masking flags and bitwise shifting constants
// Based on the 3-bit pattern for src and dst registers
// in the 8080 manual chapter 4 page 4-3
#define MASK_2_BITS 0x03
#define MASK_3_BITS 0x07

#define SIGN_BIT    0x07
#define ZERO_BIT    0x06
#define PAD5_BIT    0x05
#define AC_BIT      0x04
#define PAD3_BIT    0x03
#define PAR_BIT     0x02
#define PAD1_BIT    0x01
#define CAR_BIT     0x00

#define SHIFT_DST   0x03
#define SHIFT_SRC   0x00
#define SHIFT_BYTE  0x08
#define SHIFT_RP    0x04

#define REG_B       0x00
#define REG_C       0x01
#define REG_D       0x02
#define REG_E       0x03
#define REG_H       0x04
#define REG_L       0x05
#define REG_M       0x06
#define REG_A       0x07
#define REG_BC      0x00
#define REG_DE      0x01
#define REG_HL      0x02
#define REG_SP      0x03
#define REG_PSW     0x03

#ifdef CPUDIAG
// PC address for printing routine in cpudiag.asm
#define PRINT_ADDR 0x0005

bool get_is_cpudiag_passed(void);

#endif

uint16_t get_addr_from_operands(struct CPUState *cpu);
uint16_t get_bc(struct CPUState *cpu);
uint16_t get_de(struct CPUState *cpu);
uint16_t get_hl(struct CPUState *cpu);
uint8_t get_pseudoreg_m_val(struct CPUState *cpu);
void set_pseudoreg_m_val(struct CPUState *cpu, uint8_t val);
void print_CPUState(struct CPUState *state);
bool parity(uint16_t result);
bool aux_carry_add(uint8_t first_operand, uint8_t second_operand);
bool aux_carry_adc(uint8_t first_operand, uint8_t second_operand,
                   uint8_t carry);
void set_sign_flag(struct CPUState *state, uint16_t result);
void set_zero_flag(struct CPUState *state, uint16_t result);
void set_carry_flag_add(struct CPUState *state, uint16_t result);
void set_carry_flag_sub(struct CPUState *state, uint16_t result);
void set_aux_carry_flag(struct CPUState *state, bool aux_carry);
void set_parity_flag(struct CPUState *state, uint16_t result);
void set_flags_add(struct CPUState *state, uint16_t result, bool aux_carry);
void set_flags_sub(struct CPUState *state, uint16_t result, bool aux_carry);
void unimplemented_instruction(struct CPUState *state);
uint8_t emulate(struct CPUState *state);
void emulate_frame(struct CPUState *state);
void run_emulation_until(struct CPUState *state, uint16_t target_pc, int mode);
void step_emulate(struct CPUState *state, int argc, char *argv[]);
void cpu_init(void);
uint8_t get_opcode_cycles(uint8_t opcode);

#endif
