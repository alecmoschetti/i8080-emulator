#include "renderer.h"
#include <SDL2/SDL.h>

#define WIDTH 224
#define HEIGHT 256

// Fake code to see if the render function actually does something
// void render_frame(struct Game *game, struct CPUState *cpu)
// {
//     (void)cpu;

//     // Draw a solid color in the screen
//     SDL_SetRenderDrawColor(game->renderer, 0, 255, 0, 255); // green
//     SDL_RenderClear(game->renderer);

// }

// void render_frame(struct Game *game, struct CPUState *cpu)
// {
//     (void)cpu;

//     // Fill pixel buffer with a pattern (checkerboard)
//     for (int y = 0; y < HEIGHT; y++)
//     {
//         for (int x = 0; x < WIDTH; x++)
//         {
//             if ((x / 10 + y / 10) % 2)
//                 game->pixels[y * WIDTH + x] = 0xFFFFFFFF; // white
//             else
//                 game->pixels[y * WIDTH + x] = 0x000000FF; // black
//         }
//     }

//     // Push pixels to texture
//     SDL_UpdateTexture(game->texture, NULL, game->pixels, WIDTH * sizeof(uint32_t));

//     // Draw texture
//     SDL_RenderCopy(game->renderer, game->texture, NULL, NULL);
// }
void render_frame(struct Game *game, struct CPUState *cpu)
{
    (void)cpu;

    // Step 1: Clear to RED directly using renderer
    SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
    SDL_RenderClear(game->renderer);
}