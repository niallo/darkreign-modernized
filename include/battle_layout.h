#pragma once
#include <algorithm>

enum class BattleAspect { Auto, Classic, Wide10, Wide9 };

// The legacy widget canvas remains 640x480. Only the strip between the
// map and the right dock grows. Commit changes at a frame boundary.
struct BattleLayout {
    static constexpr int height = 480, top = 32, dock = 192;
    static constexpr int classic = 640, maximum = 854;
    int width = classic;

    static constexpr BattleLayout resolve(BattleAspect mode, int w, int h) {
        if (mode == BattleAspect::Classic) return {};
        if (mode == BattleAspect::Wide10) return {768};
        if (mode == BattleAspect::Wide9) return {maximum};
        if (w <= 0 || h <= 0) return {};
        // Round to the nearest pair of pixels for the indexed bitmap.
        return {int(std::clamp((1LL * w * height + h) / (2LL * h) * 2, 1LL * classic, 1LL * maximum))};
    }
    constexpr int field() const { return width - dock; }
    constexpr int extra() const { return width - classic; }
    constexpr bool contains(int x, int y) const {
        return x >= 0 && x < field() && y >= top && y < height;
    }
    constexpr int widgetX(int x) const { return x >= field() ? x - extra() : x; }
    constexpr int pollX(int x, int y, bool mapCapture) const {
        if (mapCapture) return std::min(x, field() - 1);
        // The extra top-bar strip has no widgets. Keep it out of the
        // legacy right-edge scroll zone even when x is greater than 639.
        if (y < top && x < field()) return std::min(x, classic - dock - 1);
        return widgetX(x);
    }
    constexpr int spanX(int spanY) const {
        return (field() * spanY + (height - top) / 2) / (height - top);
    }
};
// The renderer records output changes. The camera commits the new layout
// before sampling input, then video switches presentation on that frame.
inline BattleLayout battleLayout, requestedLayout;
inline int BattleWidth() { return battleLayout.field(); }
