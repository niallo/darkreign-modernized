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
void dr_sdl_video_world(const unsigned char *world, int pitch, int n,
                        const unsigned char *fallback, int stride) {
    if (!world) return;
    ++submissions;
    assert(n == BattleSpan() && pitch >= n && !(pitch & 1));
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

int main() {
    BattleUpdate();
    assert(zoom && BattleSpan() == 448);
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
    assert(!zoom && BattleSpan() == 448);
    BattleSuspend(false);
    BattleUpdate();
    assert(zoom && BattleSpan() == 1344);
    g_mapHeight = 27;
    BattleUpdate();
    assert(BattleSpan() == 648 && g_mapViewY == 0);
    options.zoom = display::Zoom::Off;
    BattleUpdate();
    assert(BattleSpan() == 448 && !zoom(.5, 224, 256));
    BattleClose();
    assert(!zoom);
}
