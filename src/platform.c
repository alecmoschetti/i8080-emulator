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
    // ---------- Destroy Resources ----------
    // Remove the Texturing
    free(game->pixels);
    SDL_DestroyTexture(game->texture);

    Mix_FreeChunk(game->sound_ufo_hit);
    Mix_FreeChunk(game->sound_mvmt_4);
    Mix_FreeChunk(game->sound_mvmt_3);
    Mix_FreeChunk(game->sound_mvmt_2);
    Mix_FreeChunk(game->sound_mvmt_1);
    Mix_FreeChunk(game->sound_alien_die);
    Mix_FreeChunk(game->sound_player_die);
    Mix_FreeChunk(game->sound_shot);
    Mix_FreeChunk(game->sound_ufo);
    Mix_CloseAudio();

    // These check for NULL ptrs internally
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);

    // ---------- Shut Down Systems ----------
    Mix_Quit();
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

    // Constant MIX_INIT_OGG is defined in the SDL2_mixer library
    int mix_init = Mix_Init(MIX_INIT_OGG);
    if ((mix_init & MIX_INIT_OGG) != MIX_INIT_OGG)
    {
        fprintf(stderr, "initialize_sdl: Error initializing SDL2_mixer - %s\n",
                SDL_GetError());
        return false;
    }

    if (Mix_OpenAudio(AUDIO_FREQUENCY, AUDIO_FORMAT, AUDIO_CHANNELS,
                      AUDIO_CHUNKSIZE))
    {
        fprintf(stderr, "initialize_sdl: Error opening audio - %s\n",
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

bool initialize_sound(Mix_Chunk **game_sound, const char *sound_file)
{
    *game_sound = Mix_LoadWAV(sound_file);
    if (!*game_sound)
    {
        fprintf(stderr, "Error loading sound file %s!\n", sound_file);
        return false;
    }
    return true;
}

bool initialize_game(struct Game *game)
{
    // Create a Game instance and initialize SDL2
    printf("\nInitializing SDL2 platform...\n");

    game->pixels = malloc(sizeof(uint32_t) * WIDTH * HEIGHT);

    game->texture =
        SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_ARGB8888,
                          SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

    // Initialize sounds
    if (!initialize_sound(&game->sound_ufo, SOUND_UFO))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_shot, SOUND_SHOT))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_player_die, SOUND_PLAYER_DIE))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_alien_die, SOUND_ALIEN_DIE))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_mvmt_1, SOUND_MVMT_1))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_mvmt_2, SOUND_MVMT_2))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_mvmt_3, SOUND_MVMT_3))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_mvmt_4, SOUND_MVMT_4))
    {
        return false;
    }
    if (!initialize_sound(&game->sound_ufo_hit, SOUND_UFO_HIT))
    {
        return false;
    }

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
        case SDL_SCANCODE_1:
            set_port_bit(&hw->inp1, pressed, P1_1P_START);
            break;
        case SDL_SCANCODE_2:
            set_port_bit(&hw->inp1, pressed, P1_2P_START);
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
        case SDL_SCANCODE_D:
            set_port_bit(&hw->inp2, pressed, P2_RIGHT);
            break;
        case SDL_SCANCODE_A:
            set_port_bit(&hw->inp2, pressed, P2_LEFT);
            break;
        case SDL_SCANCODE_P:
            set_port_bit(&hw->inp2, pressed, P2_SHOOT);
            break;
        default:
            break;
        }
    }
}

// NOLINTBEGIN
// Added to silence warnings about nesting ifs
// This function is based largely on the emulator101.com Sound page
void play_sounds(struct Hardware *hw, struct Game *game)
{
    // Save previous values of out ports 3 and 5
    static uint8_t last_out3 = 0;
    static uint8_t last_out5 = 0;

    // Get current values of the output ports
    uint8_t curr_out3 = hw->out3;
    uint8_t curr_out5 = hw->out5;

    // Check if output port 3 changed
    if (curr_out3 != last_out3)
    {
        bool last_ufo = last_out3 & OUT_P3_UFO;
        bool curr_ufo = curr_out3 & OUT_P3_UFO;

        // UFO sounds - repeats while UFO is on the screen
        if (curr_ufo && !last_ufo)
        {
            // Third argument for loop value: -1 tells chunk to loop infinitely
            Mix_PlayChannel(-1, game->sound_ufo, -1);
        }
        else if (!curr_ufo && last_ufo)
        {
            Mix_HaltChannel(-1);
        }

        // Player shot
        if ((curr_out3 & OUT_P3_SHOT) && !(last_out3 & OUT_P3_SHOT))
        {
            Mix_PlayChannel(-1, game->sound_shot, 0);
        }

        // Player die
        if ((curr_out3 & OUT_P3_PLAYER_DIE) && !(last_out3 & OUT_P3_PLAYER_DIE))
        {
            Mix_PlayChannel(-1, game->sound_player_die, 0);
        }

        // Alien die
        if ((curr_out3 & OUT_P3_ALIEN_DIE) && !(last_out3 & OUT_P3_ALIEN_DIE))
        {
            Mix_PlayChannel(-1, game->sound_alien_die, 0);
        }

        last_out3 = curr_out3;
    }

    // Check if output port 5 changed
    if (curr_out5 != last_out5)
    {
        // Fleet sound 1
        if ((curr_out5 & OUT_P5_FLEET_MVMT1) &&
            !(last_out5 & OUT_P5_FLEET_MVMT1))
        {
            Mix_PlayChannel(-1, game->sound_mvmt_1, 0);
        }

        // Fleet sound 2
        if ((curr_out5 & OUT_P5_FLEET_MVMT2) &&
            !(last_out5 & OUT_P5_FLEET_MVMT2))
        {
            Mix_PlayChannel(-1, game->sound_mvmt_2, 0);
        }

        // Fleet sound 3
        if ((curr_out5 & OUT_P5_FLEET_MVMT3) &&
            !(last_out5 & OUT_P5_FLEET_MVMT3))
        {
            Mix_PlayChannel(-1, game->sound_mvmt_3, 0);
        }

        // Fleet sound 4
        if ((curr_out5 & OUT_P5_FLEET_MVMT4) &&
            !(last_out5 & OUT_P5_FLEET_MVMT4))
        {
            Mix_PlayChannel(-1, game->sound_mvmt_4, 0);
        }

        // UFO hit
        if ((curr_out5 & OUT_P5_UFO_HIT) && !(last_out5 & OUT_P5_UFO_HIT))
        {
            Mix_PlayChannel(-1, game->sound_ufo_hit, 0);
        }

        last_out5 = curr_out5;
    }
}
// NOLINTEND
