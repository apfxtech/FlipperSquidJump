/*
    Squid Jump for Flipper Zero
    Platform layer: input, timing and save storage
*/

#include <furi.h>
#include <furi_hal_random.h>
#include <furi_hal_rtc.h>
#include <storage/storage.h>
#include <string.h>

#include "game/platform.h"
#include "game/shell.h"

#define SAVE_PATH      APP_DATA_PATH("eeprom.bin")
#define SAVE_BASE_ADDR 500
#define SAVE_SIZE      16

uint16_t frame_count = 0;

static uint8_t buttons_held = 0;
static uint8_t buttons_previous = 0;

static uint8_t save_data[SAVE_SIZE];
static bool save_loaded = false;

static ViewPort* display_view_port = NULL;
static FuriMutex* display_mutex = NULL;
static uint8_t display_buffer[GFX_SIZE];

void shell_set_buttons(uint8_t held, uint8_t pressed) {
    buttons_previous = buttons_held;
    buttons_held = (uint8_t)(held | pressed);
    frame_count++;
}

bool input_pressed(uint8_t buttons) {
    return (buttons_held & buttons) != 0;
}

bool input_just_pressed(uint8_t buttons) {
    return (buttons_held & ~buttons_previous & buttons) != 0;
}

bool input_just_released(uint8_t buttons) {
    return (~buttons_held & buttons_previous & buttons) != 0;
}

void shell_bind_display(ViewPort* view_port, FuriMutex* mutex) {
    display_view_port = view_port;
    display_mutex = mutex;
}

void platform_display(void) {
    if(!display_view_port) return;

    furi_mutex_acquire(display_mutex, FuriWaitForever);
    memcpy(display_buffer, gfx_buffer(), GFX_SIZE);
    furi_mutex_release(display_mutex);

    view_port_update(display_view_port);
}

void shell_blit(Canvas* canvas) {
    uint8_t* target = canvas_get_buffer(canvas);
    size_t size = canvas_get_buffer_size(canvas);
    if(size > GFX_SIZE) size = GFX_SIZE;
    memcpy(target, display_buffer, size);
}

void platform_led(uint8_t red, uint8_t green, uint8_t blue) {
    UNUSED(red);
    UNUSED(green);
    UNUSED(blue);
}

bool platform_sound_default(void) {
    return !furi_hal_rtc_is_flag_set(FuriHalRtcFlagStealthMode);
}

uint32_t platform_random_seed(void) {
    return furi_hal_random_get();
}

static void save_load(void) {
    if(save_loaded) return;
    save_loaded = true;

    memset(save_data, 0x00, SAVE_SIZE);

    Storage* storage = (Storage*)furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);

    if(storage_file_open(file, SAVE_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        storage_file_read(file, save_data, SAVE_SIZE);
        storage_file_close(file);
    }

    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

uint8_t save_read(int address) {
    save_load();

    address -= SAVE_BASE_ADDR;
    return ((unsigned)address < SAVE_SIZE) ? save_data[address] : 0;
}

void save_write(int address, uint8_t value) {
    save_load();

    address -= SAVE_BASE_ADDR;
    if((unsigned)address < SAVE_SIZE) save_data[address] = value;
}

void save_commit(void) {
    save_load();

    Storage* storage = (Storage*)furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);

    if(storage_file_open(file, SAVE_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        storage_file_write(file, save_data, SAVE_SIZE);
        storage_file_close(file);
    }

    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}
