#include "disas.h"
#include "cpu.h"
#include "mem.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISASSY_LIMIT 100 // Defines how many instructions to print out

int main(int argc, char *argv[])
{
    printf("8080 emulator main driver!\n");

    // Check proper command line argument
    if (argc < 2)
    {
        printf("Error: Too few arguments.\n");
        printf("Usage: program_name file_path_to_rom (optional: -d to run "
               "disassembler) (optional: disassembler start pos) (optional: "
               "disassembler stop pos)\n");
        exit(1);
    }

    // Initialize machine state
    printf("Initializing machine state...\n");
    struct CPUState state = {0};
    state.pc = 0;
    // Initialize the padding bits that do not change
    state.flags.pad_5 = 0;
    state.flags.pad_3 = 0;
    state.flags.pad_1 = 1;

    if (!mem_init(&state))
    {
        exit(1);
    }

    printf("Machine state successfully initialized. Ready to fetch "
           "instructions!\n\n");
    printf("Initial machine state:\n\n");
    print_CPUState(&state);

    long file_size = mem_load(&state, argv[1]);
    if (file_size == -ERR_ROM_LOAD)
    {
        fprintf(stderr, "Failed to load ROM into memory! ( ˶°ㅁ°)!! ABORT!!!");
        free(state.memory);
        exit(1);
    }

    // Run the disassembler if user requested
    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        printf("Running disassembler...\n\n");
        unsigned pc = 0;
        if (argc > 4)
        {
            char *e1;
            char *e2;

            // if base is zero, the string may include 0x as a prefix
            // and the number will be read in base 16;
            // otherwise a zero base is taken as 10.
            unsigned long start = strtoul(argv[3], &e1, 0);
            unsigned long stop = strtoul(argv[4], &e2, 0);

            if (*e1 == '\0' && *e2 == '\0' && start <= stop &&
                stop < (unsigned long)file_size)
            {
                // start translating directly at start (even if mid-instruction)
                pc = start;
                while (pc <= stop)
                {
                    pc += disassemble_opcode(state.memory, pc);
                }
            }
        }
        else
        {
            pc = 0;
            // Printing out first 100 instructions for now
            while (pc < DISASSY_LIMIT) // file_size)
            {
                pc += disassemble_opcode(state.memory, pc);
            }
        }

        mem_free(&state);
        return 0;
    }

    // Emulate space invaders instructions from ROM memory
    // Testing first 10 instructions to see if it works
    // TODO: Refactor into a while loop later
    printf("\nEntering emulation...\n\n");
    for (int i = 0; i < 10; i++)
    {
        emulate(&state);
    }

    // Free any dynamically allocated memory
    mem_free(&state);
    return 0;
}
