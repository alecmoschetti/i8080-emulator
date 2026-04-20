#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>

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
        printf("Usage: program_name file_path_to_rom\n");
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

    int pc = 0;
    // Printing out first 100 instructions for now
    while (pc < DISASSY_LIMIT) // file_size)
    {
        pc += disassemble_opcode(buffer, pc);
    }

    free(buffer);
    return 0;
}
