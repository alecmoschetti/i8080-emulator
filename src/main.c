#include "disas.h"
#include "cpu.h"
#include "mem.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DISASSY_LIMIT           100 // Defines how many instructions to print out
#define CPU_FREQUENCY           2000000 // 2 MHz speed of original 8080 processor
#define INTERRUPTS_PER_SECOND   120 // 60 Hz screen refresh rate and 2 interrupts per
#define CYCLES_PER_INTERRUPT    (CPU_FREQUENCY / INTERRUPTS_PER_SECOND)

double get_time()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec + ts.tv_nsec / 1e9;
}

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
        exit(EXIT_FAILURE);
    }

    // Initialize machine state
    printf("Initializing machine state...\n");
    struct CPUState state = {0};
    // Initialize the padding bit that is set
    state.flags.pad_1 = 1;

    if (!mem_init(&state))
    {
        exit(EXIT_FAILURE);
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
    printf("\nEntering emulation...\n\n");

    // Initialize cycles and interrupt
    int interrupt_cycles = 0;
    int identify_interrupt = 1;


    double start_time = get_time();
    long total_cycles = 0;

    while (!state.halted)
    {
        int cycles = emulate(&state);

        total_cycles += cycles;
        interrupt_cycles += cycles;

        if (interrupt_cycles >= CYCLES_PER_INTERRUPT)
        {
            interrupt_cycles -= CYCLES_PER_INTERRUPT;

            if (state.enable_interrupt)
            {
                send_interrupt(&state, identify_interrupt);
                if (identify_interrupt == 1)
                {
                    send_interrupt(&state, RST_1);
                    identify_interrupt = 2;
                }
                else
                {
                    send_interrupt(&state, RST_2);
                    identify_interrupt = 1;
                }

            }
        }
        // Timing throttle
        double expected_time = (double)total_cycles / CPU_FREQUENCY;
        double actual_time = get_time() - start_time;
      
        if (expected_time > actual_time)
        {
            double sleep_time = expected_time - actual_time;

            struct timespec ts;
            ts.tv_sec = (time_t)sleep_time;
            ts.tv_nsec = (sleep_time - ts.tv_sec) * 1e9;

            nanosleep(&ts, NULL);
        }
    }

    // Free any dynamically allocated memory
    mem_free(&state);
    exit(EXIT_SUCCESS);
}
