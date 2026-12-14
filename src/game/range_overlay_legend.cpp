#include "battle_camera.h"
#include "font_draw.h"
#include "graph_draw.h"
#include "range_legend.h"
#include "sdl_video.h"
#include <algorithm>

extern "C" {
extern int g_igiMouseX, g_igiMouseY, g_mapViewX, g_mapViewY;
extern GraphClipRect *g_graphWorldClip;
extern unsigned char g_paletteRemaps[];
extern GraphRgb g_graphPalette[256];
int __fastcall Font_MeasureText(const unsigned char *, int);
int __fastcall Font_GetHeight(int);
}
namespace ranges {
// Capabilities only. A change in terrain or hidden occupancy cannot
// change which labels appear, even when every ray is unknown.
unsigned entries(const Source &s) {
    unsigned result = s.sight > 0 ? unsigned(Vision) : 0;
    for (int i = 0; i < s.count; ++i) {
        const auto &w = s.weapons[i];
        if (!w.ground && !w.air)
            continue;
        if (w.ground)
            result |= Attack;
        if (w.air)
            result |= AntiAir;
        if (w.minimum > 0)
            result |= Minimum;
        result |= OpenFire;
        if (!w.indirect)
            result |= Obstructed;
    }
    return result;
}
namespace {
struct Panel {
    GraphBitmap &bmp;
    GraphClipRect rect;
    void dot(int x, int y, int color) {
        if (x >= rect.x && y >= rect.y && x < rect.x + rect.width && y < rect.y + rect.height)
            bmp.pixels[y * bmp.width + x] = color;
    }
};
struct Label {
    Entry entry;
    const char *text;
};
constexpr Label labels[] = {{Attack, "Attack range"}, {Minimum, "Min range"}, {AntiAir, "Anti-air"},
                            {Vision, "Sight"},        {OpenFire, "Clear"},    {Obstructed, "Blocked"}};
int measure(const char *text) {
    return Font_MeasureText(reinterpret_cast<const unsigned char *>(text), 1);
}
} // namespace
void Legend::draw(unsigned keys, const Source *ghost, bool hint) {
    auto bmp = Graph_GetDrawBitmap();
    if (!keys || !bmp || !bmp->pixels)
        return;
    constexpr int sample = 22, gap = 5, padding = 7;
    constexpr const char *tip = "Hold G to show ranges";
    int line = std::max(12, Font_GetHeight(1) + 1);
    Label items[6]{};
    int count = 0;
    for (auto label : labels)
        if (keys & label.entry)
            items[count++] = label;
    int rows = hint ? 1 : (count + 1) / 2, widths[2]{};
    if (hint)
        widths[0] = measure(tip);
    else
        for (int i = 0; i < count; ++i)
            widths[i % 2] = std::max(widths[i % 2], sample + gap + measure(items[i].text));
    int w = padding * 2 + widths[0] + (widths[1] ? 12 + widths[1] : 0), h = rows * line + 8;
    int x = 8, y = 32 + BattleSize - 8 - h;
    // Leave a margin for the hand cursor. A larger release threshold
    // keeps the legend from bouncing near the bottom-left boundary.
    int margin = raised ? 34 : 18;
    raised = g_igiMouseX < x + w + margin && g_igiMouseY > y - margin;
    if (ghost) {
        int left = BattleScreenX(ghost->left * 24 - 12 - g_mapViewX);
        int bottom = BattleScreenY((ghost->top + ghost->height) * 24 + 20 - g_mapViewY);
        raised |= left < x + w + margin && bottom > y - margin;
    }
    // Below the eight message rows, above even the tallest placement footprint.
    if (raised)
        y = 180;
    if (x + w > std::min(bmp->width, BattleSize) || y < 32 || y + h > bmp->height)
        return;
    if (auto clip = g_graphWorldClip)
        if (x < clip->x || y < clip->y || x + w > clip->x + clip->width || y + h > clip->y + clip->height)
            return;
    Panel p{*bmp, {x, y, w, h}};
    dr_sdl_video_world_panel(x, y, x + w, y + h);
    int face = nearest(5, 6, 7), light = nearest(29, 31, 32), dark = nearest(1, 1, 2);
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i)
            p.dot(x + i, y + j, (i == w - 1 || j == h - 1) ? dark : (!i || !j) ? light : face);
    // The game's default small font uses a yellow ramp. Preserve the
    // antialiasing and shadow while reserving saturated colors for samples.
    alignas(256) unsigned char remap[256]{};
    int grey[] = {dark, light, nearest(45, 45, 45), nearest(60, 60, 60)};
    for (int i = 1; i < 256; ++i) {
        auto c = g_graphPalette[g_paletteRemaps[i]];
        remap[i] = grey[std::min(3, (c.red * 2 + c.green * 3 + c.blue) / 84)];
    }
    Ink ink;
    for (int i = 0; i < (hint ? 1 : count); ++i) {
        int sx = x + padding + (i % 2) * (widths[0] + 12), sy = y + 4 + i / 2 * line;
        int mid = sy + line / 2;
        auto e = items[i].entry;
        if (!hint) {
            if (e == OpenFire || e == Obstructed) {
                int color = e == Obstructed ? ink.red : (keys & Attack) ? ink.green : ink.blue;
                stipple(p, sx, mid - 6, sx + sample, mid + 6, color, e == Obstructed);
                if (e == OpenFire && (keys & Attack) && (keys & AntiAir))
                    stipple(p, sx, mid + 2, sx + sample, mid + 6, ink.blue, false);
            } else
                for (int a = 0; a < sample; ++a) {
                    if (e == Vision)
                        sightDot(p, sx + a, mid, a, true, ink.cyan);
                    else if (e == Attack || dash(a, e == AntiAir))
                        p.dot(sx + a, mid, e == Attack ? ink.green : e == Minimum ? ink.amber : ink.blue);
                }
        }
        provisional_sub_5a900(sx + (hint ? 0 : sample + gap), sy, hint ? tip : items[i].text, 0, 1, remap,
                              &p.rect, bmp);
    }
}
} // namespace ranges
