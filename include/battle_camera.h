#pragma once

// Screen coordinates are the original logical UI pixels. Native coordinates
// refer to the unscaled battlefield bitmap, with the same 32px top margin.
// The simulation and map origin always use original world pixels.
constexpr int BattleSize = 448;
constexpr int BattleMaxSpan = 3 * BattleSize;
int BattleSpan();
inline int BattleTiles() { return (BattleSpan() + 23) / 24; }
inline int BattleSample(int x, int span) {
    // Map pixel centers, including negative positions during a drag.
    return x >= 0 ? ((2*x + 1) * span) / (2*BattleSize)
                  : -1 - ((-2*x - 1) * span) / (2*BattleSize);
}
inline int BattleNativeX(int x) { return BattleSample(x, BattleSpan()); }
inline int BattleNativeY(int y) { return BattleNativeX(y - 32) + 32; }
inline int BattleScreenX(int x) {
    const int span = BattleSpan();
    return x >= 0 ? ((2*x + 1) * BattleSize) / (2*span)
                  : -1 - ((-2*x - 1) * BattleSize) / (2*span);
}
inline int BattleScreenY(int y) { return BattleScreenX(y - 32) + 32; }

void BattleUpdate();
void BattleClose();
void BattleBeginDraw();
void BattleEndDraw();
void BattleSuspend(bool suspend);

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
