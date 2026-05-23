#ifndef PLATFORM_H
#define PLATFORM_H

#include "types.h"

#include <stdbool.h>

// SDL2 include may be different on different systems
#include <SDL2/SDL.h>

// SDL2 Window constants
// TODO: Width and height will have to be scaled to work for Space Invaders
#define WINDOW_TITLE   "Space Invaders"
#define DISPLAY_WIDTH  800
#define DISPLAY_HEIGHT 600
#define SDL_DELAY      5000

struct Game
{
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *texture;
    uint32_t *pixels;
};

void cleanup_sdl(struct Game *game);
bool initialize_sdl(struct Game *game);
bool initialize_game(struct Game *game);
void handle_player_input(struct Hardware *hw, bool *running);
#endif
