#pragma once
#include "range_overlay.h"

namespace ranges {
enum Entry : unsigned { Attack = 1, Minimum = 2, Vision = 4, AntiAir = 8, OpenFire = 16, Obstructed = 32 };
unsigned entries(const Source &source);
struct Legend {
    bool raised = false;
    void draw(unsigned keys, const Source *ghost, bool hint = false);
};

// Logical pixel patterns used by both the world overlay and its key.
int nearest(int r, int g, int b);
struct Ink {
    int green = nearest(14, 61, 19), blue = nearest(21, 37, 63), cyan = nearest(10, 60, 60);
    int red = nearest(62, 14, 9), amber = nearest(63, 42, 4);
};
inline bool dash(int offset, bool air) {
    return offset % (air ? 8 : 6) < 4;
}
template <class Surface> void sightDot(Surface &surface, int x, int y, int a, bool horizontal, int color) {
    if (a % 4)
        return;
    surface.dot(x + 1, y + 1, 0);
    surface.dot(x, y, color);
    surface.dot(x + horizontal, y + !horizontal, color);
}
template <class Surface> void stipple(Surface &surface, int l, int t, int r, int b, int ink, bool blocked) {
    int step = blocked ? 4 : 8;
    for (int j = t + 2; j < b - 1; j += step)
        for (int i = l + 2 + ((j - t) / step % 2) * 2; i < r - 1; i += step)
            surface.dot(i, j, ink);
}
} // namespace ranges
