#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISASSY_LIMIT 100. // Defines how many instructions to print out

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

    // Open rom file
    FILE *f = fopen(argv[1], "rb"); // NOLINT(readability-identifier-length)
    if (f == NULL)
    {
        printf("Error: Could not open %s\n", argv[1]);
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
        return 1;
    }
    fseek(f, 0L, SEEK_SET);

    unsigned char *buffer = malloc(file_size);
    fread(buffer, file_size, 1, f);

    // Close file
    fclose(f);

    char *e1;
    char *e2;

    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        if (argc > 4)
        {
            // assign start and stop as temp long representations in
            // case the user enters a neg number
            long start_tmp = strtol(argv[3], &e1, 10);
            long stop_tmp = strtol(argv[4], &e2, 10);

            if (*e1 == '\0' && *e2 == '\0' && start_tmp <= stop_tmp &&
                start_tmp >= 0 && stop_tmp < file_size)
            {
                // redefine as unsigned type
                size_t start = (size_t)start_tmp;
                size_t stop = (size_t)stop_tmp;

                // start translating directly at start (even if mid-instruction)
                size_t pc = start;
                while (pc <= stop)
                {
                    pc += disassemble_opcode(buffer, pc);
                }
            }
        }
        else
        {
            size_t pc = 0;
            // Printing out first 100 instructions for now
            while (pc < DISASSY_LIMIT) // file_size)
            {
                pc += disassemble_opcode(buffer, pc);
            }
        }
    }
    free(buffer);
    return 0;
}