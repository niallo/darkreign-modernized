#include "battle_camera.h"
#include "display.h"
#include "display_menu.h"
#include "graph_draw.h"
#include "sdl_input.h"
#include "sdl_video.h"
#include <algorithm>
#include <cmath>

extern "C" {
extern int g_mapViewX, g_mapViewY, g_mapWidth, g_mapHeight;
extern int g_drTurboMode, g_igiCapturedZone;
extern GraphBitmap *g_graphBackBuffer;
extern GraphClipRect *g_graphWorldClip;
extern GraphDirtyGrid *g_graphActiveDirtyGrid;
int __fastcall IgiZone_FindAtPoint(int x, int y);
int __fastcall Mouse_IsCursorVisible();
void __fastcall MapView_JumpToPosition(int x, int y);
void __fastcall IgiMinimap_KeepViewportVisible();
}

namespace {
struct Camera {
    int span = BattleSize;
    double current = BattleSize, target = BattleSize;
    int x = BattleSize/2, y = BattleSize/2;
    int worldX = 0, worldY = 0;
    int displayedX = 0, displayedY = 0;
    bool anchored = false;
    Uint64 last = 0;
} camera;
bool suspended;

int limit() {
    return std::clamp(std::min(g_mapWidth, g_mapHeight) * 24, BattleSize, BattleMaxSpan);
}

// SDL dispatch also runs during presentation. Defer changes until the next
// display update so world picking and all draw passes share a single camera.
bool requestZoom(double scale, int x, int y) {
    if (display::current().zoom == display::Zoom::Off || dr_display_menu_active() ||
        (g_igiCapturedZone && g_igiCapturedZone != 0x25) ||
        !Mouse_IsCursorVisible() || x < 0 || x >= BattleSize || y < 32 || y >= 480 ||
        IgiZone_FindAtPoint(x, y) != 0x25 || !std::isfinite(scale) || scale < 0) return false;
    // Ignore small trackpad drift relative to the original gesture, even
    // across finger lifts. A deliberate change of focus starts a new anchor.
    constexpr int slop = 3;
    y -= 32;
    if (!camera.anchored || std::abs(x - camera.x) > slop || std::abs(y - camera.y) > slop) {
        camera.x = x;
        camera.y = y;
        camera.anchored = false;
    }
    camera.target = scale == 0 ? BattleSize :
        std::clamp(camera.target / scale, double(BattleSize), double(limit()));
    return true;
}

alignas(64) unsigned char pixels[BattleMaxSpan * (BattleMaxSpan + 32)];
GraphBitmap world;
GraphClipRect clip;
GraphBitmap *screen;
GraphClipRect *savedClip;
GraphDirtyGrid *savedGrid;
}

int BattleSpan() { return suspended ? BattleSize : camera.span; }

void BattleSuspend(bool suspend) {
    suspended = suspend;
    if (suspend) {
        dr_sdl_input_set_zoom_handler(nullptr);
        dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
    }
}

void BattleUpdate() {
    if (suspended) return;
    dr_sdl_input_set_zoom_handler(requestZoom);
    // Never advance the simulated clock from camera code. Scripted turbo
    // runs use a fixed presentation interval for reproducible captures.
    const Uint64 now = SDL_GetTicksNS();
    const double dt = g_drTurboMode ? 1.0 / 60 : double(now - camera.last) * 1e-9;
    camera.last = now;
    const auto mode = display::current().zoom;
    camera.target = mode == display::Zoom::Off ? BattleSize :
        std::min(camera.target, double(limit()));
    if (mode == display::Zoom::Smooth && std::abs(camera.target - camera.current) > .25)
        camera.current += (camera.target - camera.current) * -std::expm1(-22 * dt);
    else
        camera.current = camera.target;
    const int next = std::min(int(std::lround(camera.current)), limit());
    // Scrolling, centering and minimap jumps move the view independently.
    if (g_mapViewX != camera.displayedX || g_mapViewY != camera.displayedY)
        camera.anchored = false;
    if (next == camera.span) return;
    // Keep the unclamped world point through every easing step and reversal.
    // Only the displayed origin is constrained by the map edges.
    if (!camera.anchored) {
        camera.worldX = g_mapViewX + BattleNativeX(camera.x);
        camera.worldY = g_mapViewY + BattleNativeX(camera.y);
    }
    camera.span = next;
    MapView_JumpToPosition(camera.worldX - BattleNativeX(camera.x),
                           camera.worldY - BattleNativeX(camera.y));
    camera.displayedX = g_mapViewX;
    camera.displayedY = g_mapViewY;
    camera.anchored = next != BattleSize;
    IgiMinimap_KeepViewportVisible();
    if (next == BattleSize) dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
}

void BattleClose() {
    dr_sdl_input_set_zoom_handler(nullptr);
    suspended = false;
    camera = {};
    dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
}

void BattleBeginDraw() {
    const int n = BattleSpan();
    if (n == BattleSize) return;
    screen = Graph_GetDrawBitmap();
    savedClip = g_graphWorldClip;
    savedGrid = g_graphActiveDirtyGrid;
    world = {pixels, 1, (n + 1) & ~1, n + 32};
    clip = {0, 32, n, n};
    g_graphBackBuffer = &world;
    g_graphWorldClip = &clip;
    g_graphActiveDirtyGrid = nullptr;
}

void BattleEndDraw() {
    if (!screen) return;
    g_graphBackBuffer = screen;
    g_graphWorldClip = savedClip;
    g_graphActiveDirtyGrid = savedGrid;

    // Maintain the indexed logical surface for legacy readback, menus and
    // screenshots. Presentation samples the original full-resolution layer.
    const int n = BattleSpan();
    const auto *source = pixels + 32 * world.width;
    auto *dest = screen->pixels + 32 * screen->width;
    int samples[BattleSize];
    for (int i = 0; i < BattleSize; ++i) samples[i] = BattleSample(i, n);
    for (int y = 0; y < BattleSize; ++y) {
        // A uniform even stride would sample only one phase of dithered fog.
        const int sy = samples[y] - (n == 2 * BattleSize ? (y & 1) : 0);
        const auto *row = source + sy * world.width;
        auto *out = dest + y * screen->width;
        for (int x = 0; x < BattleSize; ++x) out[x] = row[samples[x]];
    }
    dr_sdl_video_world(source, world.width, n, dest, screen->width);
    screen = nullptr;
}
