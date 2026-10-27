/*
    Squid Jump for Flipper Zero
    Platform layer: input, timing and save storage
*/

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "game/audio.h"
#include "game/render.h"

#define WIDTH  GFX_WIDTH
#define HEIGHT GFX_HEIGHT

#define BUTTON_LEFT  0x01
#define BUTTON_RIGHT 0x02
#define BUTTON_UP    0x04
#define BUTTON_DOWN  0x08
#define BUTTON_A     0x10
#define BUTTON_B     0x20

#define NOTE_D5  587
#define NOTE_D6  1175
#define NOTE_FS6 1480
#define NOTE_D7  2349

#define RGB_ON  1
#define RGB_OFF 0

typedef uint8_t byte;

struct Rect {
    int16_t x;
    int16_t y;
    uint8_t width;
    uint8_t height;

    Rect() = default;
    Rect(int16_t x, int16_t y, uint8_t width, uint8_t height)
        : x(x)
        , y(y)
        , width(width)
        , height(height) {
    }
};

static inline bool collide(Rect a, Rect b) {
    return !(
        b.x >= a.x + a.width || b.x + b.width <= a.x || b.y >= a.y + a.height ||
        b.y + b.height <= a.y);
}

extern uint16_t frame_count;

bool input_pressed(uint8_t buttons);
bool input_just_pressed(uint8_t buttons);
bool input_just_released(uint8_t buttons);

void platform_display(void);
bool platform_sound_default(void);
void platform_led(uint8_t red, uint8_t green, uint8_t blue);
uint32_t platform_random_seed(void);

uint8_t save_read(int address);
void save_write(int address, uint8_t value);
void save_commit(void);

static inline long random(long max) {
    return (max > 0) ? rand() % max : 0;
}

static inline long random(long min, long max) {
    return (max > min) ? min + rand() % (max - min) : min;
}

static inline void randomSeed(unsigned long seed) {
    srand(seed);
}
