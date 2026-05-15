#ifndef DISAS_H
#define DISAS_H

#include <stdint.h>

#define DISASSY_LIMIT           100 // Defines how many instructions to print out
									//
unsigned disassemble_opcode(unsigned char *opcode_addr, unsigned pc);
void disassemble(uint8_t *mem, unsigned long fsize, int argc, char *argv[]);

#endif
