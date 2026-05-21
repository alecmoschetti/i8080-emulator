#include "disas.h"
#include "cpu.h"
#include "hardware.h"
#include "mem.h"
#include "platform.h"

#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CPU_FREQUENCY         2000000L // 2 MHz speed of original 8080 processor
#define INTERRUPTS_PER_SECOND 120L     // 60 Hz screen rate and 2 interrupts per
#define NS_PER_SEC            1000000000L
#define CYCLES_PER_INTERRUPT  (CPU_FREQUENCY / INTERRUPTS_PER_SECOND)

double get_time()
{
#ifdef _WIN32
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ((double)ts.tv_nsec / (double)NS_PER_SEC);
#endif
}

// This function exits the program if the ROM filepath is not supplied
void error_check_argc(int argc)
{
    // Check proper command line argument
    if (argc < 2)
    {
        printf("Error: Too few arguments.\n");
        printf("Usage: program_name file_path_to_rom (optional: -d to run "
               "disassembler) (optional: disassembler start pos) (optional: "
               "disassembler stop pos)\n");
        exit(EXIT_FAILURE);
    }
}

void run_emulation_until(struct Cabinet *cabinet, uint16_t target_pc, int mode)
{
    uint64_t interrupt_cycles = 0;
    uint8_t identify_interrupt = 1;
    uint64_t total_cycles = 0;
    double start_time = get_time();

    while (!cabinet->cpu.halted)
    {
        uint8_t cycles = emulate(&cabinet->cpu);

        total_cycles += cycles;
        interrupt_cycles += cycles;

        // Interrupt handling
        if (interrupt_cycles >= CYCLES_PER_INTERRUPT)
        {
            interrupt_cycles -= CYCLES_PER_INTERRUPT;

            if (identify_interrupt == 1)
            {
                send_interrupt(&cabinet->cpu, RST_1);
                identify_interrupt = 2;
            }
            else
            {
                send_interrupt(&cabinet->cpu, RST_2);
                identify_interrupt = 1;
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
            ts.tv_nsec = (long)((sleep_time - (double)ts.tv_sec) * NS_PER_SEC);

#ifdef _WIN32
            Sleep(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
#else
            nanosleep(&ts, NULL);
#endif
        }

        // Mode 1: stop at target PC
        // Mode 2: step ONE instruction
        if ((mode == 1 && cabinet->cpu.pc == target_pc) || mode == 2)
        {
            break;
        }
    }
}

int main(int argc, char *argv[])
{
    error_check_argc(argc);

    printf("8080 emulator main driver!\n");
    // Initialize machine state
    printf("Initializing machine state...\n");
    struct Cabinet cabinet = {0};
    // Initialize the padding bit that is set
    cabinet.cpu.flags.pad_1 = 1;

    if (!mem_init(&cabinet.cpu))
    {
        exit(EXIT_FAILURE);
    }

    printf("Initializing hardware...\n");
    // Initialize shift register and offset
    cabinet.hardware.shift.value = 0;
    cabinet.hardware.shift.offset = 0;

    // Connect hardware to cpu
    cabinet.cpu.hardware = &cabinet.hardware;
    build_io_tables(&cabinet.cpu);

    // Create a new game instance
    struct Game game = {0};
    if (!initialize_game(&game))
    {
        fprintf(stderr, "Game initialization failed.\n");
        exit(EXIT_FAILURE);
    }

    // Game loop
    // Only displays a window for now
    // Can hit ESC or click the X to exit
    // TODO: This has to be connected to our emulator
    bool running = true;
    SDL_Event event;
    while (running)
    {
        // Check if there was any input
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
        }

        // Update game state

        // Render to window
        SDL_RenderClear(game.renderer);

        // Swap buffers
        SDL_RenderPresent(game.renderer);
    }

    printf(
        "Machine state and hardware successfully initialized. Ready to fetch "
        "instructions!\n\n");
    printf("Initial machine state:\n\n");
    print_CPUState(&cabinet.cpu);

    long file_size = mem_load(&cabinet.cpu, argv[1]);
    if (file_size == -ERR_ROM_LOAD)
    {
        fprintf(stderr, "Failed to load ROM into memory! ( ˶°ㅁ°)!! ABORT!!!");
        free(cabinet.cpu.memory);
        exit(1);
    }

    // Run the disassembler if user requested

    if (argc > 2 && strcmp(argv[2], "-d") == 0)
    {
        disassemble(cabinet.cpu.memory, (unsigned long)file_size, argc, argv);

        mem_free(&cabinet.cpu);
        return 0;
    }

    // Run stepthrough debugger if '-s' flag entered.
    if (argc > 2 && strcmp(argv[2], "-s") == 0)
    {
        uint16_t target_pc;

        // Default to 0 if no address provided
        if (argc < 4)
        {
            target_pc = 0;
            printf("No start address provided. Defaulting to 0x0000\n");
        }
        else
        {
            target_pc = (uint16_t)strtol(argv[3], NULL, 0);
            printf("Starting step mode near 0x%04x\n", target_pc);
        }

        // Run normally until we reach the target_pc
        run_emulation_until(&cabinet, target_pc, 1);

        // Enter Step Mode!!
        printf("\n--- Entering step mode ---\n");

        // Stepping Loop

        while (!cabinet.cpu.halted)
        {
            print_CPUState(&cabinet.cpu);

            printf("Press ENTER to step (q to quit)...\n");

            int input = getchar();
            if (input == 'q')
            {
                printf("Exiting step mode\n");
                break;
            }

            if (input != '\n')
            {
                getchar();
            }

            // one instruction with full emulator logic
            run_emulation_until(&cabinet, 0, 2);
        }

        mem_free(&cabinet.cpu);
        return 0;
    }

    // Emulate space invaders instructions from ROM memory
    printf("\nEntering emulation...\n\n");

    // TODO: Disabling emulator until keyboard inputs are implemented to prevent
    // the error prints
    // Please re-enable when appropriate
    // run_emulation_until(&cabinet, 0, 0);

    // Free any dynamically allocated memory
    mem_free(&cabinet.cpu);
    cleanup_sdl(&game);
    exit(EXIT_SUCCESS);
}
