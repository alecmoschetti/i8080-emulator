#include "hardware.h"
#include "platform.h"

// Helper function to either set or clear bit at port
static void set_port_bit(uint8_t *byte_at_port, uint8_t pressed, uint8_t value)
{
    if (byte_at_port)
    {
        if (pressed)
        {
            *byte_at_port |= value;
        }
        else
        {
            *byte_at_port &= ~value;
        }
    }
}

// SDL2 SETUP AND TEARDOWN ////////////////////////////////////////////////////
// Based on Beginners Guide to SDL2 in C by Programming Rainbow on YouTube

// SDL Cleanup
// Uses SDL library functions to clean up any allocated resources
void cleanup_sdl(struct Game *game)
{
    // Remove the Texturing
    free(game->pixels);
    SDL_DestroyTexture(game->texture);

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

    printf("Renderer pointer: %p\n", (void*)game->renderer);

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

    game->pixels = malloc(sizeof(uint32_t) * 224 * 256);

    game->texture = SDL_CreateTexture(
        game->renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        224,
        256
    );

    if (!game->renderer)
    {
        fprintf(stderr, "Renderer is NULL before texture creation!\n");
        return false;
    }

    if (!game->texture)
    {
        fprintf(stderr, "Texture error: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

// This function is based largely on the emulator101.com Keyboard page
void handle_player_input(struct Hardware *hw, bool *running)
{
    SDL_Event event;
    // Check if there was any input
    while (SDL_PollEvent(&event))
    {
        SDL_Scancode input_key_scancode = event.key.keysym.scancode;

        if (event.type == SDL_QUIT || input_key_scancode == SDL_SCANCODE_ESCAPE)
        {
            *running = false;
            return;
        }

        if (event.type != SDL_KEYDOWN && event.type != SDL_KEYUP)
        {
            // If this isn't a key press event skip this iter!
            continue;
        }

        uint8_t pressed = event.type == SDL_KEYDOWN ? 1 : 0;

        switch (input_key_scancode)
        {
        case SDL_SCANCODE_C:
            set_port_bit(&hw->inp1, pressed, P1_CREDIT);
            break;
        case SDL_SCANCODE_RETURN:
            set_port_bit(&hw->inp1, pressed, P1_1P_START);
            break;
        case SDL_SCANCODE_RIGHT:
            set_port_bit(&hw->inp1, pressed, P1_1P_RIGHT);
            break;
        case SDL_SCANCODE_LEFT:
            set_port_bit(&hw->inp1, pressed, P1_1P_LEFT);
            break;
        case SDL_SCANCODE_SPACE:
            set_port_bit(&hw->inp1, pressed, P1_1P_SHOOT);
            break;
        default:
            break;
        }
    }
}
