#include "disas.h"
#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISASSY_LIMIT    100   // Defines how many instructions to print out
#define MAX_MEM          64000 // The i8080 has a maximum memory of 64KB
#define WORK_RAM_START   0x2000
#define VIDEO_RAM_START  0x2400
#define RAM_MIRROR_START 0x4000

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
    struct CPUState state;
    state.program_ctr = 0;
    // Initialize the padding bits that do not change
    state.flags.pad_5 = 0;
    state.flags.pad_3 = 0;
    state.flags.pad_1 = 1;
    // Need to create enough space to hold up to 64KB of total memory
    state.memory = (uint8_t *)malloc(MAX_MEM * sizeof(uint8_t));
    if (state.memory == NULL)
    {
        perror("malloc");
        free(state.memory);
        exit(1);
    }
    printf("Machine state successfully initialized. Ready to fetch "
           "instructions!\n\n");

    // Open rom file
    FILE *f = fopen(argv[1], "rb"); // NOLINT(readability-identifier-length)
    if (f == NULL)
    {
        printf("Error: Could not open %s\n", argv[1]);
        free(state.memory);
        exit(1);
    }

    // Get file size
    fseek(f, 0L, SEEK_END);
    // Using long to store the results of ftell
    long file_size = ftell(f);

    if (file_size < 0)
    {
        perror("ftell");
        fclose(f);
        free(state.memory);
        return 1;
    }
    fseek(f, 0L, SEEK_SET);

    // Store ROM at the start of the machine's memory
    if ((fread(state.memory, file_size, 1, f)) != 1)
    {
        perror("fread");
        fclose(f);
        free(state.memory);
        exit(1);
    }

    // Close file
    fclose(f);

    // Run the disassembler if user requested
    printf("Running disassembler...\n\n");
    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        unsigned pc = 0;
        if (argc > 4)
        {
            char *e1;
            char *e2;
            unsigned long start = strtoul(argv[3], &e1, 10);
            unsigned long stop = strtoul(argv[4], &e2, 10);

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
    free(state.memory);
    return 0;
}
