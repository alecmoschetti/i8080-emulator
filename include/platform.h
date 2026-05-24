#ifndef PLATFORM_H
#define PLATFORM_H

#include "types.h"

#include <stdbool.h>

// SDL2 include may be different on different systems
#include <SDL2/SDL.h>
// Needed to play sounds
#include <SDL2/SDL_mixer.h>

// SDL2 Window constants
#define WINDOW_TITLE     "Space Invaders"
#define DISPLAY_WIDTH    800
#define DISPLAY_HEIGHT   600
#define SDL_DELAY        5000
#define WIDTH            224
#define HEIGHT           256
#define WHITE            0xFFFFFFFF
#define BLACK            0xFF000000

// Audio constants - Can change these to try out different settings
// Audio playback frequency in Hz
// Using SDL2_mixer default value of 44100
#define AUDIO_FREQUENCY  MIX_DEFAULT_FREQUENCY
// Audio data format
// Using SDL2_mixer default format AUDIO_S16SYS (16-bit audio)
#define AUDIO_FORMAT     MIX_DEFAULT_FORMAT
// Number of channels, 1 is mono, 2 is stereo, etc.
#define AUDIO_CHANNELS   1
// Audio buffer size in sample FRAMES (total samples divided by channel count)
// Using number recommended in Programming Rainbow tutorial on YouTube
// Might cause crackling if number is too small
#define AUDIO_CHUNKSIZE  1024

#define SOUND_UFO        "sounds/0.ogg" // Repeats
#define SOUND_SHOT       "sounds/1.ogg"
#define SOUND_PLAYER_DIE "sounds/2.ogg"
#define SOUND_ALIEN_DIE  "sounds/3.ogg"
#define SOUND_MVMT_1     "sounds/4.ogg"
#define SOUND_MVMT_2     "sounds/5.ogg"
#define SOUND_MVMT_3     "sounds/6.ogg"
#define SOUND_MVMT_4     "sounds/7.ogg"
#define SOUND_UFO_HIT    "sounds/8.ogg"

struct Game
{
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *texture;
    uint32_t *pixels;

    Mix_Chunk *sound_ufo;
    Mix_Chunk *sound_shot;
    Mix_Chunk *sound_player_die;
    Mix_Chunk *sound_alien_die;
    Mix_Chunk *sound_mvmt_1;
    Mix_Chunk *sound_mvmt_2;
    Mix_Chunk *sound_mvmt_3;
    Mix_Chunk *sound_mvmt_4;
    Mix_Chunk *sound_ufo_hit;
};

void cleanup_sdl(struct Game *game);
bool initialize_sdl(struct Game *game);
bool initialize_sound(Mix_Chunk **game_sound, const char *sound_file);
bool initialize_game(struct Game *game);
void handle_player_input(struct Hardware *hw, bool *running);
void play_sounds(struct Hardware *hw, struct Game *game);
#endif
