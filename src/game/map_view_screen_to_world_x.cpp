#include "battle_camera.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x28aa0, 0x28aca) (42 bytes)
// Semantic symbol: @MapView_ScreenToWorldX@4 (replaces legacy @f_28aa0@4)
// Companion to @MapView_ScreenToWorldY@4 at RVA 0x28ad0 (src/mapview_screen_to_world_y.cpp).
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Converts a screen-space X coordinate into a clamped world-space pixel X
// coordinate within [0, g_mapWidth * 24 - 1].

extern "C" {
extern int g_mapViewX; // RVA 0x1d3df0 (_g_mapViewX)
extern int g_mapWidth; // RVA 0x1e5a7c (_g_mapWidth)
}

extern "C" unsigned short __fastcall MapView_ScreenToWorldX(int screenX) {
    unsigned short worldX = (unsigned short)(g_mapViewX + BattleNativeX(screenX));
    if (worldX >= g_mapWidth * 24) {
        worldX = (unsigned short)(g_mapWidth * 24 - 1);
    }
    return worldX;
}
