// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x160b0, 0x1618a) (218 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: @provisional_sub_160b0@12 (legacy binding to rename).
// Semantic name: Effects_DefineType (@Effects_DefineType@12).
// Called from DefineEffectType parser (0x61300) at 0x613e4 to register or
// redefine an EffectRecord in g_effects[0..15] with default movement-speed
// and secondary effect tables.
// Compiler profile: vc42-squad.

#include <string.h>
#include "region_effects.h"

extern "C" EffectRecord *__fastcall Effects_DefineType(const char *name,
                                                       unsigned char defaultSpeed,
                                                       unsigned char defaultModifier)
{
    int found = 0;
    int index;
    int row;
    int col;

    if (g_effectsCount >= 16) {
        return 0;
    }

    for (index = 0; index < g_effectsCount; ++index) {
        if (!_stricmp(g_effects[index].name, name)) {
            found = 1;
            break;
        }
    }

    g_effects[index].index = index;
    strncpy(g_effects[index].name, name, sizeof(g_effects[index].name) - 1);

    for (row = 0; row < 18; ++row) {
        for (col = 0; col < 8; ++col) {
            g_effects[index].speed[row * 8 + col] = defaultSpeed;
            g_effects[index].speed[144 + row * 8 + col] = defaultModifier;
        }
    }

    g_effects[index].unknown160[0] = 0xff;
    g_effects[index].unknown160[1] = 0;

    if (!found) {
        g_effectsCount++;
    }

    return &g_effects[index];
}
