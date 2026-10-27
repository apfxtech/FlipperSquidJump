#pragma once

#include <math.h>
#include <stdint.h>

struct Player {
    float x;
    float y;
    float velocity; // Up is +
    float xvelocity; // Right is +
    bool falling;
    int charge;
    int lastplatform;
    uint16_t poweruptimer;
    byte powerupstate;
    bool jumpcharge;
    float velocitymod;

    int intX() {
        return (int)floorf(x);
    }
    int intY() {
        return (int)floorf(y);
    }
};

struct Platform {
    float x;
    int y;
    int len;
    int type;
    bool facingright;
    byte sprite;

    int intX() {
        return (int)floorf(x);
    }
};

#define POWERUP_TIME 660
#define MAX_POWERUPS 6
struct Powerup {
    int x;
    int y;
    byte type;
    bool hidden;
};

struct Star {
    int x;
    int y;
    byte type;
};

#define MAX_PLATFORMS 28 // 'Not in the mood' for dynamic lists
struct Stage {
    int num;
    struct Platform platforms[MAX_PLATFORMS];
    int totalplatforms;
    struct Powerup powerups[MAX_POWERUPS];
    int totalpowerups;
    byte staroffset;
    byte speed;
};

struct Zapfish {
    int y;
};
