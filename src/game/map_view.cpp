#include <string.h>

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
int g_mapViewX = 0;
int g_mapViewY = 0;
int g_mapViewTileX = 0;
int g_mapViewTileY = 0;
int g_mapViewRemainderX = 0;
int g_mapViewRemainderY = 0;
int g_mapViewMode = 0;
int g_mapViewRedraw = 1;
unsigned char g_mapViewTileFlags[20 * 20];
}

static inline int clampViewPosition(int position, int maximum) {
    int limit = maximum < position ? maximum : position;
    return limit > 0 ? limit : 0;
}

static inline void storeViewPosition(int x, int y) {
    g_mapViewX = x;
    g_mapViewY = y;
    g_mapViewTileX = x / 24;
    g_mapViewRemainderX = x % 24;
    g_mapViewTileY = y / 24;
    g_mapViewRemainderY = y % 24;
}

extern "C" void __fastcall MapView_ResetDrawState() {
    memset(g_mapViewTileFlags, 0x80, sizeof(g_mapViewTileFlags));
    g_mapViewMode = 0;
    g_mapViewRedraw = 1;
}

extern "C" void __fastcall MapView_SetPosition(int x, int y) {
    x = clampViewPosition(x, g_mapWidth * 24 - 448);
    y = clampViewPosition(y, g_mapHeight * 24 - 448);
    storeViewPosition(x, y);
}

extern "C" void __fastcall MapView_SetPositionWithSpan(int x, int y, int span) {
    x = clampViewPosition(x, (g_mapWidth - 19 * span) * 24);
    y = clampViewPosition(y, (g_mapHeight - 19 * span) * 24);
    storeViewPosition(x, y);
}

extern "C" void __fastcall MapView_MovePosition(int dx, int dy) {
    int x = clampViewPosition(g_mapViewX + dx, g_mapWidth * 24 - 448);
    int y = clampViewPosition(g_mapViewY + dy, g_mapHeight * 24 - 448);
    storeViewPosition(x, y);
}

extern "C" void __fastcall MapView_JumpToPosition(int x, int y) {
    x = clampViewPosition(x, g_mapWidth * 24 - 448);
    y = clampViewPosition(y, g_mapHeight * 24 - 448);
    g_mapViewX = x;
    g_mapViewY = y;
    g_mapViewTileX = x / 24;
    g_mapViewRemainderX = x % 24;
    g_mapViewTileY = y / 24;
    g_mapViewRedraw = 1;
    g_mapViewRemainderY = y % 24;
}

extern "C" int __fastcall MapView_GetMode() {
    return g_mapViewMode;
}
