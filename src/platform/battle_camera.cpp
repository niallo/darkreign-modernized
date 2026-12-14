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
struct Bookmark {
    bool valid = false;
    int centerX = 0, centerY = 0;
};
struct AlertEntry {
    int tileX = 0, tileY = 0;
};
constexpr int MaxBookmarks = 4;
constexpr int MaxAlerts = 8;

struct Camera {
    int span = BattleSize;
    double current = BattleSize, target = BattleSize;
    int x = BattleSize/2, y = BattleSize/2;
    int worldX = 0, worldY = 0;
    int displayedX = 0, displayedY = 0;
    bool hasDisplayed = false;
    bool anchored = false;
    bool panPending = false;
    bool panDragging = false;
    int panStartX = 0, panStartY = 0;
    int panCurX = 0, panCurY = 0;
    int panAnchorWorldX = 0, panAnchorWorldY = 0;
    double panPendingX = 0.0, panPendingY = 0.0;
    double panSubX = 0.0, panSubY = 0.0;
    Bookmark bookmarks[MaxBookmarks] = {};
    AlertEntry alerts[MaxAlerts] = {};
    int alertCount = 0;
    int alertHead = 0;
    int alertCursor = -1;
    Uint64 alertLastJumpNs = 0;
    Uint64 last = 0;
} camera;
bool suspended;

int limit() {
    const int horizontalLimit = g_mapWidth * 24 * BattleSize / BattleWidth();
    return std::clamp(std::min(horizontalLimit, g_mapHeight * 24), BattleSize, BattleMaxSpan);
}

bool canInteract(int x, int y) {
    return !suspended && !dr_display_menu_active() &&
           (!g_igiCapturedZone || g_igiCapturedZone == 0x25) &&
           Mouse_IsCursorVisible() && battleLayout.contains(x, y) &&
           IgiZone_FindAtPoint(x, y) == 0x25;
}

void clearPanInertia() {
    camera.panPendingX = 0.0;
    camera.panPendingY = 0.0;
    camera.panSubX = 0.0;
    camera.panSubY = 0.0;
}

void cancelPan() {
    camera.panPending = false;
    camera.panDragging = false;
    clearPanInertia();
}

// SDL dispatch also runs during presentation. Defer changes until the next
// display update so world picking and all draw passes share a single camera.
bool requestZoom(double scale, int x, int y) {
    if (display::current().zoom == display::Zoom::Off || !canInteract(x, y) ||
        !std::isfinite(scale) || scale < 0) return false;
    clearPanInertia();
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

bool requestPan(PanAction action, double dx, double dy, int x, int y) {
    switch (action) {
    case PanAction::Cancel:
        cancelPan();
        return true;
    case PanAction::StopInertia:
        clearPanInertia();
        return true;
    case PanAction::MiddleDown:
        if (!canInteract(x, y)) return false;
        clearPanInertia();
        camera.panPending = true;
        camera.panDragging = false;
        camera.panStartX = camera.panCurX = x;
        camera.panStartY = camera.panCurY = y;
        camera.panAnchorWorldX = g_mapViewX + BattleNativeX(x);
        camera.panAnchorWorldY = g_mapViewY + BattleNativeY(y);
        return true;
    case PanAction::MiddleMove:
        if (!camera.panPending && !camera.panDragging) return false;
        if (suspended || dr_display_menu_active() ||
            (g_igiCapturedZone && g_igiCapturedZone != 0x25) || !Mouse_IsCursorVisible()) {
            cancelPan();
            return false;
        }
        camera.panCurX = x;
        camera.panCurY = y;
        if (camera.panPending) {
            constexpr int dragDeadzone = 3;
            if (std::abs(x - camera.panStartX) > dragDeadzone ||
                std::abs(y - camera.panStartY) > dragDeadzone) {
                camera.panPending = false;
                camera.panDragging = true;
                clearPanInertia();
            }
        }
        return camera.panDragging;
    case PanAction::MiddleUp: {
        const bool consumed = camera.panDragging;
        camera.panPending = false;
        camera.panDragging = false;
        return consumed;
    }
    case PanAction::Scroll:
        if (!canInteract(x, y) || !std::isfinite(dx) || !std::isfinite(dy)) return false;
        if (camera.panDragging) return true;
        {
            constexpr double pixelsPerUnit = 18.0;
            const double zoomScale = double(BattleSpan()) / double(BattleSize);
            camera.panPendingX += dx * pixelsPerUnit * zoomScale;
            camera.panPendingY += dy * pixelsPerUnit * zoomScale;
        }
        return true;
    }
    return false;
}

bool canUseHotkeys() {
    return !suspended && !dr_display_menu_active() && g_igiCapturedZone == 0;
}

bool requestHotkey(HotkeyAction action, int slot) {
    switch (action) {
    case HotkeyAction::SaveBookmark:
        return BattleSaveBookmark(slot);
    case HotkeyAction::JumpBookmark:
        return BattleJumpBookmark(slot);
    case HotkeyAction::JumpAlert:
        return BattleJumpAlert();
    }
    return false;
}

alignas(64) unsigned char pixels[BattleMaxWidth * (BattleMaxSpan + 32)];
GraphBitmap world, overlay;
GraphClipRect clip;
GraphBitmap *screen;
GraphClipRect *savedClip;
GraphDirtyGrid *savedGrid;
}

int BattleSpan() { return suspended ? BattleSize : camera.span; }

bool BattleIsPanning() { return !suspended && camera.panDragging; }

bool BattleSaveBookmark(int slot) {
    if (!canUseHotkeys() || slot < 0 || slot >= MaxBookmarks) return false;
    const int half = BattleSpan() / 2;
    camera.bookmarks[slot] = {true, g_mapViewX + BattleSpanX() / 2, g_mapViewY + half};
    return true;
}

bool BattleJumpBookmark(int slot) {
    if (!canUseHotkeys() || slot < 0 || slot >= MaxBookmarks || !camera.bookmarks[slot].valid)
        return false;
    clearPanInertia();
    camera.anchored = false;
    const int half = BattleSpan() / 2;
    MapView_JumpToPosition(camera.bookmarks[slot].centerX - BattleSpanX() / 2,
                           camera.bookmarks[slot].centerY - half);
    IgiMinimap_KeepViewportVisible();
    camera.displayedX = g_mapViewX;
    camera.displayedY = g_mapViewY;
    camera.hasDisplayed = true;
    return true;
}

void BattleRecordAlert(int tileX, int tileY) {
    if (tileX <= 0 || tileY <= 0 || tileX >= g_mapWidth || tileY >= g_mapHeight) return;
    if (camera.alertCount > 0) {
        auto &latest = camera.alerts[camera.alertHead];
        if (std::abs(tileX - latest.tileX) <= 2 && std::abs(tileY - latest.tileY) <= 2) {
            latest = {tileX, tileY};
            camera.alertCursor = -1;
            return;
        }
    }
    camera.alertHead = (camera.alertHead + 1) % MaxAlerts;
    camera.alerts[camera.alertHead] = {tileX, tileY};
    if (camera.alertCount < MaxAlerts) ++camera.alertCount;
    camera.alertCursor = -1;
}

bool BattleJumpAlert() {
    if (!canUseHotkeys() || camera.alertCount <= 0) return false;
    const Uint64 now = SDL_GetTicksNS();
    constexpr Uint64 cycleWindowNs = 2500000000ULL;
    if (camera.alertCursor < 0 || now < camera.alertLastJumpNs ||
        (now - camera.alertLastJumpNs) > cycleWindowNs) {
        camera.alertCursor = 0;
    } else {
        camera.alertCursor = (camera.alertCursor + 1) % camera.alertCount;
    }
    camera.alertLastJumpNs = now;
    const int idx = (camera.alertHead - camera.alertCursor + MaxAlerts) % MaxAlerts;
    const auto &entry = camera.alerts[idx];
    clearPanInertia();
    camera.anchored = false;
    const int half = BattleSpan() / 2;
    MapView_JumpToPosition(entry.tileX * 24 + 12 - BattleSpanX() / 2, entry.tileY * 24 + 12 - half);
    IgiMinimap_KeepViewportVisible();
    camera.displayedX = g_mapViewX;
    camera.displayedY = g_mapViewY;
    camera.hasDisplayed = true;
    return true;
}

bool BattleWasdPanKeys(int &up, int &left, int &down, int &right) {
    if (!canUseHotkeys() || display::current().cameraKeys != display::CameraKeys::WASD)
        return false;
    const auto &hk = display::current().hotkeys;
    up = hk.panUp;
    left = hk.panLeft;
    down = hk.panDown;
    right = hk.panRight;
    return true;
}

int BattleRemapCommandKey(int keyCode, int modifiers) {
    if (display::current().cameraKeys != display::CameraKeys::WASD) return keyCode;
    const auto &hk = display::current().hotkeys;
    if (!(modifiers & 0x0f)) {
        if (keyCode == hk.panUp || keyCode == hk.panLeft ||
            keyCode == hk.panDown || keyCode == hk.panRight) {
            return -1;
        }
    }
    if (keyCode == hk.cmdStop) return 0x11;
    if (keyCode == hk.cmdAttack) return 0x1e;
    if (keyCode == hk.cmdHold) return 0x1f;
    if (keyCode == hk.cmdDeploy) return 0x20;
    return keyCode;
}

void BattleSuspend(bool suspend) {
    static BattleLayout saved;
    if (suspend == suspended) return;
    if (suspend) saved = battleLayout;
    battleLayout = suspend ? BattleLayout{} : saved;
    suspended = suspend;
    if (suspend) {
        cancelPan();
        dr_sdl_input_set_zoom_handler(nullptr);
        dr_sdl_input_set_pan_handler(nullptr);
        dr_sdl_input_set_hotkey_handler(nullptr);
        dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
    }
}

void BattleUpdate() {
    if (suspended) return;
    if (battleLayout.width != requestedLayout.width) {
        const int center = g_mapViewX + BattleSpanX() / 2;
        dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
        battleLayout = requestedLayout;
        cancelPan();
        camera.anchored = false;
        camera.x = BattleWidth() / 2;
        camera.y = BattleSize / 2;
        MapView_JumpToPosition(center - BattleSpanX() / 2, g_mapViewY);
        IgiMinimap_KeepViewportVisible();
    }
    dr_sdl_input_set_zoom_handler(requestZoom);
    dr_sdl_input_set_pan_handler(requestPan);
    dr_sdl_input_set_hotkey_handler(requestHotkey);
    // Never advance the simulated clock from camera code. Scripted turbo
    // runs use a fixed presentation interval for reproducible captures.
    const Uint64 now = SDL_GetTicksNS();
    const double dt = (g_drTurboMode || !camera.last)
        ? 1.0 / 60
        : std::clamp(double(now - camera.last) * 1e-9, 0.0, 0.1);
    camera.last = now;
    if (dr_display_menu_active() || (g_igiCapturedZone && g_igiCapturedZone != 0x25) ||
        !Mouse_IsCursorVisible()) {
        cancelPan();
    }
    const auto mode = display::current().zoom;
    camera.current = std::min(camera.current, double(limit()));
    camera.target = mode == display::Zoom::Off ? BattleSize :
        std::min(camera.target, double(limit()));
    if (mode == display::Zoom::Smooth && std::abs(camera.target - camera.current) > .25)
        camera.current += (camera.target - camera.current) * -std::expm1(-22 * dt);
    else
        camera.current = camera.target;
    const int next = std::min(int(std::lround(camera.current)), limit());
    // Scrolling, centering and minimap jumps move the view independently.
    if (camera.hasDisplayed && (g_mapViewX != camera.displayedX || g_mapViewY != camera.displayedY)) {
        camera.anchored = false;
        clearPanInertia();
        if (camera.panPending) {
            camera.panAnchorWorldX = g_mapViewX + BattleNativeX(camera.panStartX);
            camera.panAnchorWorldY = g_mapViewY + BattleNativeY(camera.panStartY);
        }
    }
    if (next != camera.span) {
        // Keep the unclamped world point through every easing step and reversal.
        // Only the displayed origin is constrained by the map edges.
        if (!camera.anchored) {
            camera.worldX = g_mapViewX + BattleNativeX(camera.x);
            camera.worldY = g_mapViewY + BattleSample(camera.y, BattleSpan());
        }
        camera.span = next;
        MapView_JumpToPosition(camera.worldX - BattleNativeX(camera.x),
                               camera.worldY - BattleSample(camera.y, BattleSpan()));
        camera.anchored = next != BattleSize;
        IgiMinimap_KeepViewportVisible();
        if (next == BattleSize) dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
    }
    if (camera.panDragging) {
        const int desiredX = camera.panAnchorWorldX - BattleNativeX(camera.panCurX);
        const int desiredY = camera.panAnchorWorldY - BattleNativeY(camera.panCurY);
        if (desiredX != g_mapViewX || desiredY != g_mapViewY) {
            MapView_JumpToPosition(desiredX, desiredY);
            IgiMinimap_KeepViewportVisible();
            camera.anchored = false;
        }
        // Re-anchor any clamped axis so reversing away from a map edge responds immediately.
        if (g_mapViewX != desiredX)
            camera.panAnchorWorldX = g_mapViewX + BattleNativeX(camera.panCurX);
        if (g_mapViewY != desiredY)
            camera.panAnchorWorldY = g_mapViewY + BattleNativeY(camera.panCurY);
    } else if (camera.panPendingX != 0.0 || camera.panPendingY != 0.0) {
        const double alpha = -std::expm1(-22.0 * dt);
        auto stepAxis = [alpha](double &pending, double &sub) -> int {
            if (std::abs(pending) <= 0.5) {
                sub += pending;
                pending = 0.0;
                const int whole = int(std::lround(sub));
                sub = 0.0;
                return whole;
            }
            const double move = pending * alpha;
            pending -= move;
            sub += move;
            const int whole = int(std::trunc(sub));
            sub -= whole;
            return whole;
        };
        const int dx = stepAxis(camera.panPendingX, camera.panSubX);
        const int dy = stepAxis(camera.panPendingY, camera.panSubY);
        if (dx != 0 || dy != 0) {
            const int desiredX = g_mapViewX + dx;
            const int desiredY = g_mapViewY + dy;
            MapView_JumpToPosition(desiredX, desiredY);
            IgiMinimap_KeepViewportVisible();
            camera.anchored = false;
            if (g_mapViewX != desiredX) {
                camera.panPendingX = 0.0;
                camera.panSubX = 0.0;
            }
            if (g_mapViewY != desiredY) {
                camera.panPendingY = 0.0;
                camera.panSubY = 0.0;
            }
        }
    }
    camera.displayedX = g_mapViewX;
    camera.displayedY = g_mapViewY;
    camera.hasDisplayed = true;
}

void BattleClose() {
    dr_sdl_input_set_zoom_handler(nullptr);
    dr_sdl_input_set_pan_handler(nullptr);
    dr_sdl_input_set_hotkey_handler(nullptr);
    battleLayout = {};
    suspended = false;
    camera = {};
    dr_sdl_video_world(nullptr, 0, 0, nullptr, 0);
}

void BattleBeginDraw() {
    const int n = BattleSpan();
    if (BattleSpanX() == BattleSize) return;
    screen = Graph_GetDrawBitmap();
    savedClip = g_graphWorldClip;
    savedGrid = g_graphActiveDirtyGrid;
    world = {pixels, 1, (BattleSpanX() + 1) & ~1, n + 32};
    clip = {0, 32, BattleSpanX(), n};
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
    const bool wide = battleLayout.extra() != 0;
    overlay = {battleOverlay[0], 1, int(sizeof battleOverlay[0]), 480};
    auto *logical = wide ? &overlay : screen;
    auto *dest = logical->pixels + 32 * logical->width;
    const int width = BattleWidth();
    int samples[BattleLayout::maximum - BattleLayout::dock];
    for (int i = 0; i < width; ++i) samples[i] = BattleNativeX(i);
    for (int y = 0; y < BattleSize; ++y) {
        // A uniform even stride would sample only one phase of dithered fog.
        const int sy = BattleSample(y, n) - (n == 2 * BattleSize ? (y & 1) : 0);
        const auto *row = source + sy * world.width;
        auto *out = dest + y * logical->width;
        if (n == BattleSize)
            std::copy_n(row, width, out);
        else
            for (int x = 0; x < width; ++x) out[x] = row[samples[x]];
    }
    dr_sdl_video_world(source, world.width, n, dest, logical->width);
    if (wide) {
        clip = {0, 32, BattleWidth(), BattleSize};
        g_graphWorldClip = &clip;
        g_graphBackBuffer = &overlay;
        g_graphActiveDirtyGrid = nullptr;
        return;
    }
    screen = nullptr;
}

void BattleFinishOverlay() {
    if (!screen) return;
    // Legacy panel draws and bitmap reads still address the original canvas.
    for (int y = 32; y < 480; ++y)
        std::copy_n(battleOverlay[y], BattleSize, screen->pixels + y * screen->width);
    g_graphBackBuffer = screen;
    g_graphWorldClip = savedClip;
    g_graphActiveDirtyGrid = savedGrid;
    screen = nullptr;
}
