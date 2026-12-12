#pragma once

struct EffectRecord {
    char name[64];
    unsigned char speed[288];
    unsigned char unknown160[4];
    int index;
};

extern "C" {
extern int g_effectsCount;
extern EffectRecord g_effects[16];
}
