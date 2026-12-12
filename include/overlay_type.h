#pragma once

#include "dr_types.h"
#include "graph.h"

struct HealthExplosion;

struct OverlayType {
    unsigned char unknown00[0x104];
    char name[64];
    GraphBitmap bitmap;
    dr_uptr unknown154[3];
    HealthExplosion *explosions;
    int index;
    union {
        unsigned unknown168[4];
        struct {
            unsigned spriteWidth;
            unsigned spriteHeight;
            unsigned level;
            unsigned passability;
        };
    };
    unsigned liveCount;
    unsigned flags;
};
