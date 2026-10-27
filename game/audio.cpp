/**
  @file   audio.cpp
  @author apfxtech
  @brief  tone sequence player on the Flipper speaker

  Squid Jump, Flipper Zero port

  apfxtech, 2026, license: GPL-3.0 (see LICENSE)

  SPDX-License-Identifier: GPL-3.0-only
*/

#include "audio.h"

#include <furi.h>
#include <furi_hal_speaker.h>

#define AUDIO_VOLUME 1.0f

bool audio_enabled = false;

static bool audio_owned = false;
static bool audio_active = false;
static bool audio_hold = false;
static const uint16_t* audio_sequence = NULL;
static const uint16_t* audio_cursor = NULL;
static uint32_t audio_deadline = 0;

void audio_init(void) {
    audio_owned = furi_hal_speaker_acquire(100);
}

void audio_deinit(void) {
    if(!audio_owned) return;

    if(audio_active) furi_hal_speaker_stop();
    furi_hal_speaker_release();

    audio_owned = false;
    audio_active = false;
}

static void audio_output(uint16_t frequency) {
    if(!audio_owned) return;

    if(frequency == 0) {
        if(audio_active) {
            furi_hal_speaker_stop();
            audio_active = false;
        }
        return;
    }

    furi_hal_speaker_start((float)frequency, AUDIO_VOLUME);
    audio_active = true;
}

static bool audio_next_note(uint32_t base) {
    uint16_t frequency = *audio_cursor++;

    if(frequency == TONES_REPEAT) {
        audio_cursor = audio_sequence;
        frequency = *audio_cursor++;
    }
    if(frequency == TONES_END) return false;

    const uint16_t duration = *audio_cursor++;

    audio_output((uint16_t)(frequency & (uint16_t)~TONE_HIGH_VOLUME));
    audio_hold = (duration == 0);
    audio_deadline = base + duration;

    return true;
}

void audio_tones(const uint16_t* sequence) {
    if(!audio_enabled || !sequence) return;

    audio_sequence = sequence;
    audio_cursor = sequence;
    audio_hold = false;

    if(!audio_next_note(furi_get_tick())) audio_stop();
}

void audio_tone(uint16_t frequency) {
    if(!audio_enabled) return;

    audio_sequence = NULL;
    audio_cursor = NULL;
    audio_hold = true;

    audio_output(frequency);
}

void audio_stop(void) {
    audio_sequence = NULL;
    audio_cursor = NULL;
    audio_hold = false;

    audio_output(0);
}

bool audio_playing(void) {
    return audio_active || audio_cursor != NULL;
}

uint32_t audio_update(void) {
    if(!audio_enabled && audio_playing()) audio_stop();
    if(!audio_cursor || audio_hold) return UINT32_MAX;

    for(;;) {
        const int32_t remaining = (int32_t)(audio_deadline - furi_get_tick());
        if(remaining > 0) return (uint32_t)remaining;

        if(!audio_next_note(audio_deadline)) {
            audio_stop();
            return UINT32_MAX;
        }
        if(audio_hold) return UINT32_MAX;
    }
}
