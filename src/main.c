#include "disas.h"
#include "cpu.h"
#include "hardware.h"
#include "mem.h"
#include "platform.h"
#include "renderer.h"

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

static void cabinet_init(struct Cabinet *cab)
{
    printf("Initializing machine state...\n");
    // Initialize the padding bit that is set
    cab->cpu.flags.pad_1 = 1;
    wire_cabinet(cab);
}

int main(int argc, char *argv[])
{
    error_check_argc(argc);

    printf("8080 emulator main driver!\n");

    struct Cabinet cabinet = {0};
    cabinet_init(&cabinet);

    if (!mem_init(&cabinet.cpu))
    {
        return EXIT_FAILURE;
    }

    long file_size = mem_load(&cabinet.cpu, argv[1]);
    if (file_size == -ERR_ROM_LOAD)
    {
        fprintf(stderr, "Failed to load ROM into memory! ( ˶°ㅁ°)!! ABORT!!!");
        free(cabinet.cpu.memory);
        return EXIT_FAILURE;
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

        mem_free(&cabinet.cpu);
        return EXIT_SUCCESS;
    }

    // Create a new game instance
    struct Game game = {0};

    if (!initialize_sdl(&game))
    {
        fprintf(stderr, "SDL initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (!initialize_game(&game))
    {
        fprintf(stderr, "Game initialization failed.\n");
        return EXIT_FAILURE;
    }

    // Game loop
    // Only displays a window for now
    // Can hit ESC or click the X to exit
    // TODO: This has to be connected to our emulator
    bool running = true;
    while (running) // Do a frame's worth of emulating and rendering
    {
        // Handle player input
        handle_player_input(&cabinet.hardware, &running);
        // Emulatet a frame's worth of cycles
        emulate_frame(&cabinet.cpu);
        // TODO: Render to VRAM!
        render_frame(&game, &cabinet.cpu);
        // Render to window
        // SDL_RenderClear(game.renderer);
        // Swap buffers
        SDL_RenderPresent(game.renderer);
    }
    // Emulate space invaders instructions from ROM memory
    // printf("\nEntering emulation...\n\n");

    // TODO: Disabling emulator until keyboard inputs are implemented to prevent
    // the error prints
    // Please re-enable when appropriate
    // run_emulation_until(&cabinet, 0, 0);

    mem_free(&cabinet.cpu);
    cleanup_sdl(&game);
    return EXIT_SUCCESS;
}
