// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x16210, 0x1625c) (76 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: @provisional_sub_16210@4 (legacy binding to rename).
// Semantic name: Effects_FindByName (@Effects_FindByName@4).
// Caller at 0x91680 looks up an EffectRecord in g_effects[0..g_effectsCount-1]
// by case-insensitive name using _stricmp.
// Compiler profile: vc42-squad.

#include <string.h>
#include "region_effects.h"

extern "C" EffectRecord *__fastcall Effects_FindByName(const char *name) {
    for (int i = 0; i < g_effectsCount; ++i) {
        if (_stricmp(name, g_effects[i].name) == 0) {
            return &g_effects[i];
        }
    }
    return 0;
}
