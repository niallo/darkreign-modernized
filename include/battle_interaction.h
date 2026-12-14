#pragma once

#include "battle_camera.h"

extern "C" {
extern int g_mapWidth, g_mapHeight;
void __fastcall IgiMinimap_KeepViewportVisible();
unsigned short __fastcall MapView_ScreenToWorldX(int screenX);
unsigned short __fastcall MapView_ScreenToWorldY(int screenY);
}

// Unit origins are on the 24px grid. The nearest valid origin, including
// the one-tile border rule, must agree for previews, targeting and orders.
inline unsigned short BattleOrderTile(int pixel, int dimension) {
    int tile = (pixel + 12) / 24;
    if (tile >= dimension) tile = dimension - 1;
    return static_cast<unsigned short>(tile < 1 ? 1 : tile);
}

// Preserve the retail camera's framing (nine whole tiles left of the
// destination). Keep bookmarks in unzoomed coordinates across span changes.
inline int BattleCenterOffsetX() { return (BattleSpanX() - BattleSize) / 2; }
inline int BattleCenterOnTileX(int tile) { return (tile - 9) * 24 - BattleCenterOffsetX(); }
inline int BattleCenterOffset() {
    return (BattleSpan() - BattleSize) / 2;
}

inline int BattleCenterOnTile(int tile) {
    return (tile - 9) * 24 - BattleCenterOffset();
}

// Scroll settings and drag acceleration are measured in UI pixels.
inline int BattleScrollDelta(int delta) {
    return (delta * BattleSpan() + (delta < 0 ? -BattleSize : BattleSize) / 2) / BattleSize;
}
