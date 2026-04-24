#include "disas.h"
#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISASSY_LIMIT 100   // Defines how many instructions to print out
#define MAX_MEM       64000 // The i8080 has a maximum memory of 64KB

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
    CPUState_t state;
    // Need to create enough space to hold up to 64KB of total memory
    state.memory = (uint8_t *)malloc(MAX_MEM * sizeof(uint8_t));
    if (state.memory == NULL)
    {
        perror("malloc");
        free(state.memory);
        exit(1);
    }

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

    // unsigned char *buffer = malloc(file_size);
    // if (buffer == NULL)
    //{
    //     perror("malloc");
    //     fclose(f);
    //     exit(1);
    // }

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

    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        unsigned pc = 0;
        if (argc > 4)
        {
            char *e1;
            char *e2;
            unsigned long start = strtoul(argv[3], &e1, 10);
            unsigned long stop = strtoul(argv[4], &e2, 10);

            if (*e1 == '\0' && *e2 == '\0' && start <= stop && start >= 0 &&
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

    // Free any dynamically allocated memory
    // free(buffer);
    free(state.memory);
    return 0;
}
