#include "game_tables.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55910, 0x55953) (67 bytes).
// Existing binding: @Direction_GetCosSin@12.
//
// Converts a fixed-point direction angle into a 1024-entry table index
// ((direction >> 6) / 256) & 0x3ff and looks up cosine and sine from the
// 1024-entry float cosine table at RVA 0x1da270 (VA 0x5da270).
// Stores cos(angle) into *outCos (stack arg) and sin(angle) = cos(256 - idx)
// into *outSin (EDX).

extern "C" {

void __fastcall Direction_GetCosSin(int direction, float *outSin, float *outCos)
{
    int index = ((direction >> 6) / 256) & 0x3ff;
    *outCos = g_directionCosTable[index];
    *outSin = g_directionCosTable[(256 - index) & 0x3ff];
}
}
