#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISASSY_LIMIT 100. // Defines how many instructions to print out

int main(int argc, char *argv[])
{
    printf("8080 emulator main driver!\n");

    // Test calling an emulator_lib function from main
    print_confirmation();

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
    int start;
    int stop;

    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        if (argc > 4)
        {
            start = (int)strtol(argv[3], &e1, 10);
            stop = (int)strtol(argv[4], &e2, 10);

            if (*e1 == '\0' && *e2 == '\0' && start <= stop && start >= 0 &&
                stop < file_size)
            {
                int pc = start;
                while (pc <= stop)
                {
                    pc += disassemble_opcode(buffer, pc);
                }
            }
            else
            {
                int pc = 0;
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
}