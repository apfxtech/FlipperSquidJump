/*
    Squid Jump for Flipper Zero
    Interface between the application shell and the game
*/

#pragma once

#include <gui/gui.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void shell_set_buttons(uint8_t held, uint8_t pressed);
void shell_bind_display(ViewPort* view_port, FuriMutex* mutex);
void shell_blit(Canvas* canvas);

void squid_start(void);
void squid_update(void);

#ifdef __cplusplus
}
#endif
