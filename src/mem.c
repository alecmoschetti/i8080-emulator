#include "mem.h"

#include <stdio.h>

// Returns -ERR_ROM_LOAD(-1) on error and file_size on success.
// This function assumes that cpu->memory is allocated already.
long mem_load(struct CPUState *cpu, const char *fp)
{
    // Open rom file
    FILE *f = fopen(fp, "rb"); // NOLINT(readability-identifier-length)

    if (f == NULL)
    {
        fprintf(stderr, "Error: Could not open %s\n", fp);
        return -ERR_ROM_LOAD;
    }

    // Get file size
    fseek(f, 0L, SEEK_END);
    long file_size = ftell(f);

    if (file_size < 0)
    {
        perror("ftell");
        fclose(f);
        return -ERR_ROM_LOAD;
    }

    fseek(f, 0L, SEEK_SET);

    if ((fread(cpu->memory, file_size, 1, f)) != 1)
    {
        perror("fread");
        fclose(f);
        return -ERR_ROM_LOAD;
    }

    // Always make sure to close open files
    fclose(f);

    return file_size;
}

// C macros true / false resolve to 1 / 0 respectively.
// Returns False if no CPUState or if malloc() fails.
// Returns True on success to malloc()
bool mem_init(struct CPUState *cpu)
{
    if (cpu)
    {
        // Need to create enough space to hold up to 64KB of total memory
        cpu->memory = (uint8_t *)malloc(TOTAL_MEM);
        if (cpu->memory == NULL)
        {
            perror("malloc");
            return false;
        }

        return true;
    }

    return false;
}

// mem_free cannot fail.
// If there is nothing to free, then there is no problem.
void mem_free(struct CPUState *cpu)
{
    if (cpu && cpu->memory)
    {
        free(cpu->memory);
        // No dangling pointers
        // This assignment to NULL is debatable
        // https://stackoverflow.com/questions/1025589/setting-variable-to-null-after-free
        // But I find it useful for testing and don't think it hurts,
        // it just isn't the end all be all for catching double-free bugs.
        // We just need to be careful about creating pointers to our pointers,
        // which I don't think we'll need to do in our code base.
        cpu->memory = NULL;
    }
}

// mem_read is the main way to access memory in our program.
// Passing PC as the arg to the addr param will return the current opcode
// pointed at by PC. This function should also be used inside the opcode
// handlers to get the argument(s) following the opcode.
// The addr argument is the index into our memory array.
// mem_read cannot fail, it can only be failed. ( •̀ ᴖ •́ )
uint8_t mem_read(struct CPUState *cpu, uint16_t addr)
{
#ifndef CPUDIAG
    addr &= ADDR_MASK;
#endif
    return cpu->memory[addr];
}

// mem_write is the main way to write values to memory in our program.
// It guards against any writes to read-only memory based on the space invaders
// memory map. If we were to accept different games, we would need to update
// those constants in mem.h or write a new interface for instantiating them, or
// both. The addr parameter is the index into the cpu's memory array, it
// physically cannot be larger than the bounds of the array since 16-bits maxes
// out at 0xFFFF and our array can index up to 0x10000
void mem_write(struct CPUState *cpu, uint16_t addr, uint8_t value)
{
#ifndef CPUDIAG
    addr &= ADDR_MASK; // To ensure address doesn't pass 16KiB memory space.

    if (addr < RAM_START) // NO WRITING TO READ ONLY MEM
    {
        fprintf(stderr, "MEM_WRITE ERR: ATTEMPTED TO WRITE TO ROM AT 0x%04x\n",
                addr);
        return;
    }
#endif

    cpu->memory[addr] = value;
}
