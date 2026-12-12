// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x166b0, 0x166e8) (56 bytes).
// Queue symbol: @f_166b0@0 (Effects.c).
// Semantic symbol: @Effects_RegisterForSave@0.
// Profile: vc42-squad.
//
// Registers each active EffectRecord in g_effects[0..g_effectsCount-1] with
// the save-game block registry (mode 3, tag 0x2c, size 0x168).

#include "region_effects.h"

extern "C" void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size); // RVA 0x8e300

extern "C" void __fastcall Effects_RegisterForSave() {
    int i;
    EffectRecord *effect;
    for (i = 0, effect = g_effects; i < g_effectsCount; ++i, ++effect) {
        Save_RegisterBlock(3, effect, 0x2c, sizeof(EffectRecord));
    }
}
