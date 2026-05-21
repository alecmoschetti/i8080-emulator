#include "platform.h"

// Based on Beginners Guide to SDL2 in C by Programming Rainbow on YouTube

// SDL Cleanup
// Uses SDL library functions to clean up any allocated resources
void cleanup_sdl(struct Game *game)
{
    // These check for NULL ptrs internally
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);

    // Shut down SDL
    SDL_Quit();
}

// Function to initializes SDL2
// Returns true on success, false on failure
bool initialize_sdl(struct Game *game)
{
    if (SDL_Init(SDL_INIT_EVERYTHING))
    {
        fprintf(stderr, "initialize_sdl: Error initializing SDL2 - %s\n",
                SDL_GetError());
        return false;
    }

    // Center vertically and horizontally
    // Passing in 0 for flags
    // On success, returns a pointer to the new window
    game->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                                    SDL_WINDOWPOS_CENTERED, DISPLAY_WIDTH,
                                    DISPLAY_HEIGHT, 0);
    if (!game->window)
    {
        fprintf(stderr, "initialize_sdl: Error creating window - %s\n",
                SDL_GetError());
        return false;
    }

    // Passing in -1 for index to initialize first renderer, 0 for flags
    // On success, returns a pointer to the new renderer
    game->renderer = SDL_CreateRenderer(game->window, -1, 0);
    if (!game->renderer)
    {
        fprintf(stderr, "initialize_sdl: Error creating renderer - %s\n",
                SDL_GetError());
        return false;
    }

    return true;
}

bool initialize_game(struct Game *game)
{
    // Create a Game instance and initialize SDL2
    printf("Initializing SDL2 platform...\n");
    if (!initialize_sdl(game))
    {
        printf("SDL initialization failed. Cleaning up SDL...\n");
        cleanup_sdl(game);
        return false;
    }

    return true;
}

void handle_player_input(struct Hardware *hw, bool *running)
{
    SDL_Event event;
    // Check if there was any input
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT ||
            event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
        {
            *running = false;
            break;
        }

        switch (event.type)
        {
        default:
            break;
        }
    }
}
