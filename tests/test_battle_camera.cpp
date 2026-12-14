// Link the real camera, transitions, world-target swap and map bounds.
// Substitute only the input/presentation endpoints and surrounding menu.
#include "battle_camera.h"
#include "display.h"
#include "graph_draw.h"
#include "sdl_input.h"
#include "sdl_video.h"
#include <algorithm>
#include <cassert>
#include <limits>

namespace {
ZoomHandler zoom;
PanHandler pan;
HotkeyHandler hotkey;
display::Settings options;
bool menu;
int zone = 0x25, submissions;
unsigned char logical[640 * 480];
GraphBitmap screen{logical, 1, 640, 480};
GraphClipRect clip{0, 32, 448, 480};
}

const display::Settings &display::current() { return options; }
bool dr_display_menu_active() { return menu; }
extern "C" {
int g_igiCapturedZone;
int g_mapWidth = 200, g_mapHeight = 180, g_drTurboMode = 1;
extern int g_mapViewX, g_mapViewY;
void __fastcall MapView_JumpToPosition(int, int);
void __fastcall MapView_MovePosition(int, int);
void __fastcall IgiMinimap_KeepViewportVisible() {}
int __fastcall IgiZone_FindAtPoint(int, int) { return zone; }
int __fastcall Mouse_IsCursorVisible() { return 1; }
GraphBitmap *g_graphBackBuffer = &screen;
GraphClipRect *g_graphWorldClip = &clip;
GraphDirtyGrid *g_graphActiveDirtyGrid;
GraphBitmap *__fastcall Graph_GetDrawBitmap() { return g_graphBackBuffer; }
void dr_sdl_input_set_zoom_handler(ZoomHandler handler) { zoom = handler; }
void dr_sdl_input_set_pan_handler(PanHandler handler) { pan = handler; }
void dr_sdl_input_set_hotkey_handler(HotkeyHandler handler) { hotkey = handler; }
void dr_sdl_video_world(const unsigned char *world, int pitch, int n,
                        const unsigned char *fallback, int stride) {
    if (!world) return;
    ++submissions;
    assert(n == BattleSpan() && pitch >= n && !(pitch & 1));
    if (battleLayout.extra()) {
        assert(pitch >= BattleSpanX() && stride >= BattleWidth());
        assert(fallback[447 * stride + BattleWidth() - 1] == 99);
        return;
    }
    assert(fallback == logical + 32 * 640 && stride == 640);
    assert(fallback[0] == 99 && fallback[447 * stride + 447] == 99);
    assert(logical[31 * 640] == 0 && fallback[448] == 0);
}
}

static void testBoundaryZoom() {
    const int width = g_mapWidth * 24, height = g_mapHeight * 24;
    for (auto mode : {display::Zoom::Smooth, display::Zoom::Instant}) {
        options.zoom = mode;
        for (int x : {0, 83, 1512, width - BattleSize - 64, width - BattleSize}) {
            for (int y : {0, 49, 1200, height - BattleSize - 95, height - BattleSize}) {
                MapView_JumpToPosition(x, y);
                // Separate gestures, slight pointer jitter and a mid-transition reversal.
                for (double scale : {.5, .5, 1.5, .8, 3.0}) {
                    const int jitter = scale > 1 ? 2 : 0;
                    assert(zoom(scale, 159 + jitter, 338 - jitter));
                    for (int i = 0; i < (scale == .8 ? 2 : 40); ++i) {
                        BattleUpdate();
                        assert(g_mapViewX == std::clamp(x + 159 - BattleNativeX(159), 0, width - BattleSpan()));
                        assert(g_mapViewY == std::clamp(y + 306 - BattleNativeX(306), 0, height - BattleSpan()));
                    }
                }
                assert(BattleSpan() == BattleSize && g_mapViewX == x && g_mapViewY == y);
            }
        }
    }

    // A different cursor position, scrolling or a minimap jump establishes
    // a fresh anchor on the currently displayed map.
    for (int action : {0, 1, 2}) {
        MapView_JumpToPosition(17, 23);
        assert(zoom(.25, 200, 232));
        BattleUpdate();
        assert(g_mapViewX == 0 && g_mapViewY == 0);
        if (action == 1) MapView_MovePosition(50, 0);
        if (action == 2) MapView_JumpToPosition(800, 1200);
        const int p = action == 0 ? 310 : 200;
        const int x = g_mapViewX + BattleNativeX(p), y = g_mapViewY + BattleNativeX(p);
        assert(zoom(3, p, p + 32));
        BattleUpdate();
        assert(g_mapViewX + p == x && g_mapViewY + p == y);
    }
}

static void testMiddleDragPan() {
    options.zoom = display::Zoom::Instant;
    // Reject outside battlefield, in menu, or with non-map zone capture.
    menu = true;
    assert(!pan(PanAction::MiddleDown, 0, 0, 200, 200));
    menu = false;
    g_igiCapturedZone = 3;
    assert(!pan(PanAction::MiddleDown, 0, 0, 200, 200));
    g_igiCapturedZone = 0;
    zone = 0x24;
    assert(!pan(PanAction::MiddleDown, 0, 0, 200, 200));
    zone = 0x25;
    assert(!pan(PanAction::MiddleDown, 0, 0, 448, 200));
    assert(!pan(PanAction::MiddleDown, 0, 0, 200, 31));

    // Deadzone: moving <= 3px does not start panning and MiddleUp returns false (replay click).
    MapView_JumpToPosition(1200, 1000);
    BattleUpdate();
    assert(pan(PanAction::MiddleDown, 0, 0, 200, 220));
    assert(!pan(PanAction::MiddleMove, 0, 0, 203, 217));
    assert(!BattleIsPanning());
    BattleUpdate();
    assert(g_mapViewX == 1200 && g_mapViewY == 1000);
    assert(!pan(PanAction::MiddleUp, 0, 0, 203, 217));
    assert(!BattleIsPanning());

    // 1:1 grab-pan at 100%, 200% and 300% tactical zoom spans.
    for (int targetSpan : {448, 896, 1344}) {
        assert(zoom(targetSpan == 448 ? 0.0 : double(BattleSpan()) / targetSpan, 224, 256));
        BattleUpdate();
        assert(BattleSpan() == targetSpan);
        MapView_JumpToPosition(1600, 1400);
        BattleUpdate();
        const int startX = 210, startY = 250;
        const int grabWorldX = g_mapViewX + BattleNativeX(startX);
        const int grabWorldY = g_mapViewY + BattleNativeY(startY);
        assert(pan(PanAction::MiddleDown, 0, 0, startX, startY));
        for (auto [mx, my] : {std::pair{260, 290}, std::pair{140, 180}, std::pair{320, 350}}) {
            assert(pan(PanAction::MiddleMove, 0, 0, mx, my));
            assert(BattleIsPanning());
            BattleUpdate();
            assert(g_mapViewX + BattleNativeX(mx) == grabWorldX);
            assert(g_mapViewY + BattleNativeY(my) == grabWorldY);
        }
        assert(pan(PanAction::MiddleUp, 0, 0, 320, 350));
        assert(!BattleIsPanning());
    }

    // Map-edge clamping and immediate reversal without stored overscroll.
    assert(zoom(0.0, 224, 256));
    BattleUpdate();
    MapView_JumpToPosition(20, 20);
    BattleUpdate();
    assert(pan(PanAction::MiddleDown, 0, 0, 100, 132));
    assert(pan(PanAction::MiddleMove, 0, 0, 250, 282)); // pushes far past (0, 0)
    BattleUpdate();
    assert(g_mapViewX == 0 && g_mapViewY == 0);
    assert(pan(PanAction::MiddleMove, 0, 0, 240, 272)); // reverse by 10px
    BattleUpdate();
    assert(g_mapViewX == 10 && g_mapViewY == 10);
    assert(pan(PanAction::MiddleUp, 0, 0, 240, 272));

    // Cancel and menu open clear drag cleanly.
    assert(pan(PanAction::MiddleDown, 0, 0, 200, 200));
    assert(pan(PanAction::MiddleMove, 0, 0, 220, 220));
    assert(BattleIsPanning());
    assert(pan(PanAction::Cancel, 0, 0, 220, 220));
    assert(!BattleIsPanning());

    assert(pan(PanAction::MiddleDown, 0, 0, 200, 200));
    assert(pan(PanAction::MiddleMove, 0, 0, 220, 220));
    assert(BattleIsPanning());
    menu = true;
    BattleUpdate();
    assert(!BattleIsPanning());
    menu = false;
}

static void testTrackpadPan() {
    options.zoom = display::Zoom::Instant;
    assert(zoom(0.0, 224, 256));
    BattleUpdate();

    // Reject outside battlefield or NaN.
    assert(!pan(PanAction::Scroll, 1.0, 0.0, 500, 200));
    assert(!pan(PanAction::Scroll, std::numeric_limits<double>::quiet_NaN(), 0.0, 200, 200));

    // Zoom-scaled smooth pan at 100% and 200% span.
    int delta100 = 0, delta200 = 0;
    for (int targetSpan : {448, 896}) {
        assert(zoom(targetSpan == 448 ? 0.0 : double(BattleSpan()) / targetSpan, 224, 256));
        BattleUpdate();
        MapView_JumpToPosition(1000, 1000);
        BattleUpdate();
        assert(pan(PanAction::Scroll, 2.0, -1.0, 220, 240));
        BattleUpdate();
        assert(g_mapViewX > 1000 && g_mapViewY < 1000); // moves on first frame
        const int firstStepX = g_mapViewX - 1000;
        for (int i = 0; i < 40; ++i) BattleUpdate();
        const int totalX = g_mapViewX - 1000;
        const int totalY = g_mapViewY - 1000;
        assert(totalX > firstStepX); // eased across multiple frames
        if (targetSpan == 448) {
            delta100 = totalX;
            assert(totalX == 36 && totalY == -18);
        } else {
            delta200 = totalX;
            assert(totalX == 72 && totalY == -36);
        }
    }
    assert(delta200 == 2 * delta100);

    // StopInertia halts coasting immediately.
    assert(zoom(0.0, 224, 256));
    BattleUpdate();
    MapView_JumpToPosition(1000, 1000);
    BattleUpdate();
    assert(pan(PanAction::Scroll, 4.0, 0.0, 220, 240));
    BattleUpdate();
    const int afterOne = g_mapViewX;
    assert(afterOne > 1000 && afterOne < 1072);
    assert(pan(PanAction::StopInertia, 0, 0, 220, 240));
    for (int i = 0; i < 10; ++i) BattleUpdate();
    assert(g_mapViewX == afterOne);

    // Hitting map edge clears stored inertia on that axis.
    MapView_JumpToPosition(10, 500);
    BattleUpdate();
    assert(pan(PanAction::Scroll, -5.0, 1.0, 220, 240));
    for (int i = 0; i < 5; ++i) BattleUpdate();
    assert(g_mapViewX == 0);
    MapView_JumpToPosition(500, 500);
    BattleUpdate();
    for (int i = 0; i < 10; ++i) BattleUpdate();
    assert(g_mapViewX == 500);
}

static void testBookmarksAlertsAndWasd() {
    options.zoom = display::Zoom::Instant;
    assert(zoom(0.0, 224, 256));
    BattleUpdate();

    // Empty bookmark slot returns false.
    assert(!hotkey(HotkeyAction::JumpBookmark, 0));
    assert(!BattleSaveBookmark(-1) && !BattleSaveBookmark(4));

    // Save bookmark at 100% zoom, jump back at 100%, 200%, and 300% zoom -> same world center!
    MapView_JumpToPosition(1200, 1000);
    BattleUpdate();
    const int savedCenterX = 1200 + 224;
    const int savedCenterY = 1000 + 224;
    assert(hotkey(HotkeyAction::SaveBookmark, 0));

    // Menu or captured zone blocks bookmark save/jump.
    menu = true;
    assert(!hotkey(HotkeyAction::JumpBookmark, 0));
    menu = false;
    g_igiCapturedZone = 0x41;
    assert(!hotkey(HotkeyAction::SaveBookmark, 1));
    assert(!hotkey(HotkeyAction::JumpBookmark, 0));
    g_igiCapturedZone = 0;

    for (int span : {448, 896, 1344}) {
        assert(zoom(span == 448 ? 0.0 : double(BattleSpan()) / span, 224, 256));
        BattleUpdate();
        assert(BattleSpan() == span);
        MapView_JumpToPosition(0, 0);
        BattleUpdate();
        assert(hotkey(HotkeyAction::JumpBookmark, 0));
        assert(g_mapViewX == savedCenterX - span / 2);
        assert(g_mapViewY == savedCenterY - span / 2);
    }

    // Map-edge clamping on corner bookmark when zoomed out.
    assert(zoom(0.0, 224, 256));
    BattleUpdate();
    MapView_JumpToPosition(10, 10);
    BattleUpdate();
    assert(hotkey(HotkeyAction::SaveBookmark, 1));
    assert(zoom(double(BattleSpan()) / 1344, 224, 256));
    BattleUpdate();
    MapView_JumpToPosition(1500, 1500);
    BattleUpdate();
    assert(hotkey(HotkeyAction::JumpBookmark, 1));
    assert(g_mapViewX == 0 && g_mapViewY == 0);

    // Alert ring buffer: recording, deduplication, centering at zoom, and rapid cycling.
    assert(zoom(0.0, 224, 256));
    BattleUpdate();
    assert(!hotkey(HotkeyAction::JumpAlert, 0));
    BattleRecordAlert(0, 0); // ignored
    assert(!hotkey(HotkeyAction::JumpAlert, 0));
    BattleRecordAlert(40, 50);
    BattleRecordAlert(41, 51); // within 2 tiles -> deduplicated in place
    BattleRecordAlert(80, 60);
    MapView_JumpToPosition(0, 0);
    BattleUpdate();
    // 1st press -> newest alert (80, 60).
    assert(hotkey(HotkeyAction::JumpAlert, 0));
    assert(g_mapViewX == 80 * 24 + 12 - 224 && g_mapViewY == 60 * 24 + 12 - 224);
    // Rapid 2nd press -> previous distinct alert (41, 51).
    assert(hotkey(HotkeyAction::JumpAlert, 0));
    assert(g_mapViewX == 41 * 24 + 12 - 224 && g_mapViewY == 51 * 24 + 12 - 224);
    // Rapid 3rd press -> wraps back to newest (80, 60).
    assert(hotkey(HotkeyAction::JumpAlert, 0));
    assert(g_mapViewX == 80 * 24 + 12 - 224 && g_mapViewY == 60 * 24 + 12 - 224);

    // WASD pan key query and command remapping.
    int u = 0, l = 0, d = 0, r = 0;
    options.cameraKeys = display::CameraKeys::Classic;
    assert(!BattleWasdPanKeys(u, l, d, r));
    assert(BattleRemapCommandKey(0x11, 0) == 0x11);
    assert(BattleRemapCommandKey(0x2c, 0) == 0x2c);

    options.cameraKeys = display::CameraKeys::WASD;
    assert(BattleWasdPanKeys(u, l, d, r) && u == 0x11 && l == 0x1e && d == 0x1f && r == 0x20);
    assert(BattleRemapCommandKey(0x11, 0) == -1);     // unmodified W suppressed
    assert(BattleRemapCommandKey(0x20, 0x01) == 0x20); // Shift+D still passes through
    assert(BattleRemapCommandKey(0x2c, 0) == 0x11);   // Z -> Stop (W)
    assert(BattleRemapCommandKey(0x2f, 0) == 0x1e);   // V -> Attack (A)
    assert(BattleRemapCommandKey(0x25, 0) == 0x1f);   // K -> Hold (S)
    assert(BattleRemapCommandKey(0x15, 0) == 0x20);   // Y -> Deploy (D)
    g_igiCapturedZone = 1;
    assert(!BattleWasdPanKeys(u, l, d, r));
    g_igiCapturedZone = 0;
    options.cameraKeys = display::CameraKeys::Classic;

    // BattleClose clears bookmarks and alerts.
    BattleClose();
    assert(!hotkey);
    BattleUpdate();
    assert(hotkey && !hotkey(HotkeyAction::JumpBookmark, 0) && !hotkey(HotkeyAction::JumpAlert, 0));
}

int main() {
    BattleUpdate();
    assert(zoom && pan && hotkey && BattleSpan() == 448);
    menu = true;
    assert(!zoom(.5, 120, 234));
    menu = false;
    g_igiCapturedZone = 3;
    assert(!zoom(.5, 120, 234));
    g_igiCapturedZone = 0;
    zone = 0x24;
    assert(!zoom(.5, 120, 234));
    zone = 0x25;
    assert(!zoom(.5, 448, 40) && !zoom(.5, 0, 31));
    assert(!zoom(std::numeric_limits<double>::quiet_NaN(), 0, 32));
    for (int y : {32, 207, 479}) {
        for (int x : {0, 97, 447}) {
            MapView_JumpToPosition(1536, 1301);
            assert(zoom(.5, x, y));
            for (int i = 0; i < 40; ++i) {
                const int last = BattleSpan();
                BattleUpdate();
                assert(last <= BattleSpan() && BattleSpan() <= 896);
                if (!i) assert(last < BattleSpan() && BattleSpan() < 896);
                assert(g_mapViewX + BattleNativeX(x) == 1536 + x);
                assert(g_mapViewY + BattleNativeY(y) == 1301 + y);
            }
            assert(BattleSpan() == 896);
            assert(zoom(0, x, y));
            for (int i = 0; i < 40; ++i) BattleUpdate();
            assert(BattleSpan() == 448 && g_mapViewX == 1536 && g_mapViewY == 1301);
        }
    }
    testBoundaryZoom();
    testMiddleDragPan();
    testTrackpadPan();
    testBookmarksAlertsAndWasd();
    options.zoom = display::Zoom::Instant;
    for (int n : {673, 896, 1344}) {
        assert(zoom(double(BattleSpan()) / n, 230, 129));
        BattleUpdate();
        assert(BattleSpan() == n);
        BattleBeginDraw();
        auto *bmp = Graph_GetDrawBitmap();
        assert(bmp != &screen && bmp->height == n + 32 && g_graphWorldClip->width == n);
        SDL_memset(bmp->pixels + 32 * bmp->width, 99, n * bmp->width);
        BattleEndDraw();
        assert(Graph_GetDrawBitmap() == &screen && g_graphWorldClip == &clip);
    }
    assert(submissions == 3);
    BattleSuspend(true);
    assert(!zoom && !pan && !hotkey && BattleSpan() == 448);
    BattleSuspend(false);
    BattleUpdate();
    assert(zoom && pan && hotkey && BattleSpan() == 1344);
    g_mapHeight = 27;
    BattleUpdate();
    assert(BattleSpan() == 648 && g_mapViewY == 0);
    options.zoom = display::Zoom::Off;
    BattleUpdate();
    assert(BattleSpan() == 448 && !zoom(.5, 224, 256));
    BattleClose();
    assert(!zoom && !pan && !hotkey);

    static_assert(BattleLayout::resolve(BattleAspect::Auto, 1920, 1080).width == 854);
    static_assert(BattleLayout::resolve(BattleAspect::Auto, 1280, 800).width == 768);
    static_assert(BattleLayout::resolve(BattleAspect::Auto, 800, 1000).width == 640);
    static_assert(BattleLayout::resolve(BattleAspect::Auto, 3440, 1440).width == 854);
    static_assert(BattleLayout::resolve(BattleAspect::Auto, 3024, 1964).width == 740);
    static_assert(BattleLayout::resolve(BattleAspect::Classic, 1920, 1080).width == 640);
    static_assert(BattleLayout{854}.pollX(640, 12, false) == 447);
    static_assert(BattleLayout{854}.pollX(640, 45, false) == 640);
    static_assert(BattleLayout{854}.pollX(700, 45, true) == 661);
    static_assert(BattleLayout{854}.pollX(853, 45, false) == 639);
    g_mapHeight = 180;
    options.zoom = display::Zoom::Instant;
    MapView_JumpToPosition(1400, 1300);
    for (int width : {768, 854, 740, 640}) {
        requestedLayout = {width};
        BattleUpdate();
        assert(g_mapViewX + BattleSpanX() / 2 == 1624);
        assert(battleLayout.widgetX(BattleWidth()) == 448);
        assert(battleLayout.widgetX(width - 1) == 639);
        assert(!zoom(.5, BattleWidth(), 250));
        const int x = BattleWidth() - 1;
        for (int n : {448, 673, 896, 1344, 448}) {
            MapView_JumpToPosition(1400, 1300);
            const int anchor = g_mapViewX + BattleNativeX(x);
            assert(zoom(double(BattleSpan()) / n, x, 250));
            BattleUpdate();
            assert(BattleSpan() == n && g_mapViewX + BattleNativeX(x) == anchor);
            assert(BattleScreenX(BattleNativeX(x)) == x);
            if (battleLayout.extra()) {
                BattleBeginDraw();
                auto *bmp = Graph_GetDrawBitmap();
                assert(g_graphWorldClip->width == BattleSpanX());
                SDL_memset(bmp->pixels + 32 * bmp->width, 99, n * bmp->width);
                BattleEndDraw();
                assert(g_graphWorldClip->width == BattleWidth());
                BattleFinishOverlay();
                assert(Graph_GetDrawBitmap() == &screen);
            }
            MapView_JumpToPosition(99999, 99999);
            assert(g_mapViewX == g_mapWidth * 24 - BattleSpanX());
            assert(g_mapViewY == g_mapHeight * 24 - BattleSpan());
        }
        MapView_JumpToPosition(1624 - BattleSpanX() / 2, 1300);
    }
    requestedLayout = {854};
    g_mapWidth = 40;
    BattleUpdate();
    assert(zoom(.333, 300, 200));
    BattleUpdate();
    assert(BattleSpanX() <= 960 && BattleSpanX() >= 959);
    BattleClose();
}
