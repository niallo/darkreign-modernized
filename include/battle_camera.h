#pragma once
#include "battle_layout.h"

// Screen coordinates are the original logical UI pixels. Native coordinates
// refer to the unscaled battlefield bitmap, with the same 32px top margin.
// The simulation and map origin always use original world pixels.
constexpr int BattleSize = BattleLayout::height - BattleLayout::top;
static_assert(BattleSize == BattleLayout::classic - BattleLayout::dock);
// The extra columns have no corresponding pixels in the legacy framebuffer.
inline unsigned char battleOverlay[BattleLayout::height][BattleLayout::maximum - BattleLayout::dock];
constexpr int BattleMaxSpan = 3 * BattleSize;
constexpr int BattleMaxWidth = (BattleLayout::maximum - BattleLayout::dock) * 3;
int BattleSpan(); // Vertical world extent, also the zoom denominator.
inline int BattleSpanX() { return battleLayout.spanX(BattleSpan()); }
inline int BattleTilesX() { return (BattleSpanX() + 23) / 24; }
inline int BattleTiles() { return (BattleSpan() + 23) / 24; }
// Use the actual raster dimensions for each axis. A fractional zoom
// rounds the world width to a pixel, as does the SDL source rectangle.
inline int BattleSample(int x, int span, int logical = BattleSize) {
    return x >= 0 ? ((2*x + 1) * span) / (2*logical)
                  : -1 - ((-2*x - 1) * span) / (2*logical);
}
inline int BattleNativeX(int x) { return BattleSample(x, BattleSpanX(), BattleWidth()); }
inline int BattleNativeY(int y) { return BattleSample(y - 32, BattleSpan()) + 32; }
inline int BattleScreenX(int x) { return BattleSample(x, BattleWidth(), BattleSpanX()); }
inline int BattleScreenY(int y) { return BattleSample(y - 32, BattleSize, BattleSpan()) + 32; }

void BattleUpdate();
void BattleClose();
void BattleBeginDraw();
void BattleEndDraw();
void BattleFinishOverlay();
void BattleSuspend(bool suspend);
bool BattleIsPanning();
bool BattleSaveBookmark(int slot);
bool BattleJumpBookmark(int slot);
void BattleRecordAlert(int tileX, int tileY);
bool BattleJumpAlert();
bool BattleWasdPanKeys(int &up, int &left, int &down, int &right);
int BattleRemapCommandKey(int keyCode, int modifiers);

// The health bar has a four-pixel frame and the corner strokes are
// seven pixels long. Leave enough space between them on small sprites.
inline void BattleSelectionBox(int &x, int &y, int &halfWidth, int &height, int &bar) {
    if (BattleSpan() == BattleSize) return;
    x = BattleScreenX(x);
    y = BattleScreenY(y);
    halfWidth = BattleScreenX(halfWidth);
    height = BattleScreenX(height);
    bar = BattleScreenX(bar);
    if (height < 16) {
        y -= (16 - height) / 2;
        height = 16;
    }
    if (halfWidth < 8) halfWidth = 8;
    if (bar < 5) bar = 5;
}
