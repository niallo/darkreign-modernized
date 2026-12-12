#include "game_tables.h"
/*
 * Recovery of 0x450f0 (37 B, [0x450f0, 0x45115))
 * Legacy queue symbol: @f_450f0@0
 */

extern "C" {
    void __fastcall Save_RegisterBlock(int blockType, void *ptr, int fieldId, int size);
}

extern "C" void __fastcall MoveCurves_RegisterSaveBlocks(void) {
    for (int i = 0; i < 600; i++) {
        Save_RegisterBlock(3, &g_moveCurves[i], 42, 3);
    }
}
