#include "disas.h"
#include "cpu.h"
#include "hardware.h"
#include "mem.h"
#include "platform.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int main(int argc, char *argv[])
{
    error_check_argc(argc);

    printf("8080 emulator main driver!\n");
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

    if (argc > 2)
    {
        // Run the disassembler if user requested
        if (strcmp(argv[2], "-d") == 0)
        {
            disassemble(cabinet.cpu.memory, (unsigned long)file_size, argc,
                        argv);
        }
        // Run stepthrough debugger if '-s' flag entered.
        else if (strcmp(argv[2], "-s") == 0)
        {
            step_emulate(&cabinet.cpu, argc, argv);
        }

        goto _cleanup;
    }

    // Emulate space invaders instructions from ROM memory
    printf("\nEntering emulation...\n\n");

    // TODO: Disabling emulator until keyboard inputs are implemented to prevent
    // the error prints
    // Please re-enable when appropriate
    // run_emulation_until(&cabinet, 0, 0);

_cleanup:
    // Free any dynamically allocated memory
    mem_free(&cabinet.cpu);
    cleanup_sdl(&game);
    exit(EXIT_SUCCESS);
}
