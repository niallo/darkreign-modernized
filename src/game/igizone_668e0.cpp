// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x668e0..0x66909 (41 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Igizone.c (queue symbol: sub_668e0).
// Semantic name: IgiZone_IsActive (original symbol name unresolved).

#include "igizone.h"

extern "C" {
extern Zone zones[98]; // RVA 0x343dac (_zones), stride 116 bytes; nextactive=+0x1c (0x343dc8), prevactive=+0x20 (0x343dcc)
}

extern "C" unsigned char __fastcall IgiZone_IsActive(int zd) {
    if (zones[zd].nextactive || zones[zd].prevactive) {
        return 1;
    }
    return 0;
}
