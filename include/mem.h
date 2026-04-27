#ifndef MEM_H
#define MEM_H

#include "cpu.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Space Invaders specific
#define ROM_START    0x0000
#define ROM_END      0x1FFF
#define RAM_START    0x2000
#define RAM_END      0x23FF
#define VRAM_START   0x2400
#define VRAM_END     0x3FFF
#define ADDR_MASK    VRAM_END

// Intel 8080 specific
#define TOTAL_MEM    ((size_t)0x10000)

// Error codes
#define ERR_ROM_LOAD 1

long mem_load(struct CPUState *cpu, const char *fp);
bool mem_init(struct CPUState *cpu);
void mem_free(struct CPUState *cpu);
uint8_t mem_read(struct CPUState *cpu, uint16_t addr);
void mem_write(struct CPUState *cpu, uint16_t addr, uint8_t value);

#endif
