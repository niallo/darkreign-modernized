#include "battle_camera.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x28ad0, 0x28afb) (43 bytes).
// Semantic recovery for @MapView_ScreenToWorldY@4 (replaces legacy @f_28ad0@4).
// Converts a screen-space Y coordinate (offset by the 32-pixel top bar) into a
// clamped world-space pixel Y coordinate within [0, g_mapHeight * 24 - 1].

extern "C" {
extern int g_mapViewY;
extern int g_mapHeight;
}

extern "C" unsigned short __fastcall MapView_ScreenToWorldY(int screenY)
{
    unsigned short worldY = (unsigned short)(g_mapViewY + BattleNativeY(screenY) - 32);
    if (worldY >= g_mapHeight * 24) {
        worldY = (unsigned short)(g_mapHeight * 24 - 1);
    }
    return worldY;
}
