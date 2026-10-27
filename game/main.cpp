/*
    Squid Jump for Flipper Zero
    Application shell: viewport, input and timing
*/

#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>

#include <string.h>

#include "game/audio.h"
#include "game/platform.h"
#include "game/shell.h"

#define SQUID_FRAME_RATE 60

#define BACK_EXIT_HOLD_MS 800

typedef struct {
    FuriMutex* mutex;
    FuriMessageQueue* input_queue;
    ViewPort* view_port;
    Gui* gui;

    uint8_t held;
    uint8_t press_latch;
    bool back_down;
    bool back_as_b;
    uint32_t back_tick;
    bool exit_requested;
} SquidJumpApp;

static void draw_callback(Canvas* canvas, void* context) {
    SquidJumpApp* app = (SquidJumpApp*)context;

    furi_mutex_acquire(app->mutex, FuriWaitForever);
    shell_blit(canvas);
    furi_mutex_release(app->mutex);
}

static void input_callback(InputEvent* event, void* context) {
    SquidJumpApp* app = (SquidJumpApp*)context;
    furi_message_queue_put(app->input_queue, event, 0);
}

static uint8_t button_from_key(InputKey key) {
    switch(key) {
    case InputKeyUp:
        return BUTTON_UP;
    case InputKeyDown:
        return BUTTON_DOWN;
    case InputKeyLeft:
        return BUTTON_LEFT;
    case InputKeyRight:
        return BUTTON_RIGHT;
    case InputKeyOk:
        return BUTTON_A;
    case InputKeyBack:
        return BUTTON_B;
    default:
        return 0;
    }
}

static void back_becomes_b(SquidJumpApp* app) {
    if(app->back_as_b) return;
    app->back_as_b = true;
    app->held |= BUTTON_B;
    app->press_latch |= BUTTON_B;
}

static void input_apply(SquidJumpApp* app, const InputEvent* event) {
    if(event->key == InputKeyBack) {
        if(event->type == InputTypePress) {
            app->back_down = true;
            app->back_as_b = false;
            app->back_tick = furi_get_tick();
            if(app->held != 0) back_becomes_b(app);
        } else if(event->type == InputTypeRelease) {
            if(app->back_down && !app->back_as_b) app->press_latch |= BUTTON_B;
            app->held &= (uint8_t)~BUTTON_B;
            app->back_down = false;
            app->back_as_b = false;
        }
        return;
    }

    const uint8_t bit = button_from_key(event->key);
    if(!bit) return;

    if(event->type == InputTypePress) {
        app->held |= bit;
        app->press_latch |= bit;
        if(app->back_down) back_becomes_b(app);
    } else if(event->type == InputTypeRepeat) {
        app->held |= bit;
    } else if(event->type == InputTypeRelease) {
        app->held &= (uint8_t)~bit;
    }
}

static void back_gesture_check(SquidJumpApp* app) {
    if(!app->back_down || app->back_as_b) return;

    const uint32_t hold = furi_get_tick() - app->back_tick;
    if(hold >= furi_kernel_get_tick_frequency() * BACK_EXIT_HOLD_MS / 1000) {
        app->exit_requested = true;
    }
}

extern "C" int32_t squid_app(void* p) {
    UNUSED(p);

    SquidJumpApp* app = (SquidJumpApp*)malloc(sizeof(SquidJumpApp));
    memset(app, 0, sizeof(SquidJumpApp));

    app->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    app->input_queue = furi_message_queue_alloc(16, sizeof(InputEvent));

    app->view_port = view_port_alloc();
    view_port_draw_callback_set(app->view_port, draw_callback, app);
    view_port_input_callback_set(app->view_port, input_callback, app);

    shell_bind_display(app->view_port, app->mutex);
    squid_start();

    app->gui = (Gui*)furi_record_open(RECORD_GUI);
    gui_add_view_port(app->gui, app->view_port, GuiLayerFullscreen);

    const uint32_t period = furi_kernel_get_tick_frequency() / SQUID_FRAME_RATE;
    uint32_t next_frame = furi_get_tick() + period;

    while(!app->exit_requested) {
        const uint32_t tone_wait = audio_update();

        int32_t remaining = (int32_t)(next_frame - furi_get_tick());
        if(remaining < 0) remaining = 0;

        uint32_t wait = (uint32_t)remaining;
        if(tone_wait < wait) wait = tone_wait;

        InputEvent event;
        if(wait > 0 && furi_message_queue_get(app->input_queue, &event, wait) == FuriStatusOk) {
            input_apply(app, &event);
            back_gesture_check(app);
            continue;
        }

        back_gesture_check(app);
        if(app->exit_requested) break;

        if((int32_t)(furi_get_tick() - next_frame) < 0) continue;

        next_frame += period;
        if((int32_t)(furi_get_tick() - next_frame) > (int32_t)period) {
            next_frame = furi_get_tick() + period;
        }

        const uint8_t press = app->press_latch;
        app->press_latch = 0;
        shell_set_buttons(app->held, press);

        squid_update();
    }

    gui_remove_view_port(app->gui, app->view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(app->view_port);

    audio_deinit();

    furi_message_queue_free(app->input_queue);
    furi_mutex_free(app->mutex);

    free(app);

    return 0;
}
