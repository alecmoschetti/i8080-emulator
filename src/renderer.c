#include "renderer.h"
#include "mem.h"
#include <SDL2/SDL.h>

#define WIDTH  224
#define HEIGHT 256
#define WHITE  0xFFFFFFFF
#define BLACK  0x000000FF

void render_frame(struct Game *game, struct CPUState *cpu)
{
    uint8_t *vram = &cpu->memory[VRAM_START];
    int vram_size = VRAM_END - VRAM_START + 1;

    // Clear pixel buffer first
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        game->pixels[i] = 0x000000FF; // black
    }

    for (int i = 0; i < vram_size; i++)
    {
        uint8_t byte = vram[i];

        for (int bit = 0; bit < 8; bit++)
        {
            int pixel_on = byte & (1 << bit);

            int mem_x = i / 32;
            int mem_y = ((i % 32) * 8) + bit;

            // mem_x is the column (0 to 223). Maps directly to screen X.
            int screen_x = mem_x;
            // mem_y is the row from the bottom (0 to 255).
            // SDL draws top-down, so we invert Y to flip it upright.
            int screen_y = HEIGHT - 1 - mem_y;

            // SAFETY CHECK
            if (screen_x >= 0 && screen_x < WIDTH && screen_y >= 0 &&
                screen_y < HEIGHT)
            {
                game->pixels[(screen_y * WIDTH) + screen_x] =
                    pixel_on ? WHITE : BLACK;
            }
        }
    }

    SDL_UpdateTexture(game->texture, NULL, game->pixels,
                      WIDTH * sizeof(uint32_t));

    SDL_RenderCopy(game->renderer, game->texture, NULL, NULL);
}
