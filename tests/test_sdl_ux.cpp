#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_input.h"
#include "pending_event.h"
#include "sdl_video.h"
#include "presentation.h"
#include "battle_camera.h"
#include "temp_dir.h"
#include <fstream>
#include <cmath>

#include <SDL3/SDL.h>

#include <cassert>
#include <initializer_list>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Minimal symbols referenced by sdl_video.cpp and sdl_input.cpp
extern "C" {
signed char g_videoPaletteIntensity = 5;
unsigned g_gameTick = 0;
int g_tacticsWindowActive = 1;
unsigned g_drHeadlessMaxTicks = 0;
int g_videoSurfaceReady = 0;
int g_videoScreenWidth = 640;
int g_videoScreenHeight = 480;
int g_videoSurfaceWidth = 640;
int g_videoSurfaceHeight = 480;
int g_videoDisplayWidth = 640;
int g_videoDisplayHeight = 480;
int g_videoDisplayDepth = 8;
int g_videoBytesPerPixel = 1;
unsigned char *g_videoBackBuffer = nullptr;
int g_videoBackBufferPitch = 640;
unsigned char *g_videoFrontBuffer = nullptr;
int g_videoFrontBufferPitch = 640;
int g_videoFullscreenFlag = 0;
void *g_videoPaletteEntries = nullptr;
int g_mouseCursorVisible = 0;
int g_mouseFrozen = 0;
int g_runMode = 0;

unsigned timeGetTime(void) { return 1000; }
int Key_PeekEvent(void *outEvent);
void Key_ClearEvents(void);
int Key_GetModifiers(void);
void Mouse_SamplePollPoint(int *outX, int *outY, int *outButtons);
void Mouse_SetPosition(int x, int y);
int Save_WriteCurrentGame(const char *) { return 0; }
int Save_LoadGame(const char *, int) { return 0; }
void Save_SetLastPath(const char *) {}
int provisional_Save_c_routine_at_0x8f6b0(void) { return 0; }
void Mouse_ClearPacketQueue(void);
void Game_FreeSlot(void *slot) {
    auto **event = static_cast<PendingEvent **>(slot);
    std::free(*event);
    *event = nullptr;
}
void *Game_AllocateZeroed(unsigned n, unsigned s) { return std::calloc(n, s); }
}

void dr_ai_campaign_on_tick(unsigned) {}
void dr_gameplay_test_on_tick(unsigned) {}

extern "C" int Video_Initialize(void *, int, int, int, int);
extern "C" void Video_Shutdown(void *);
extern "C" Uint8 *Engine_GetBackBufferPixels();
extern "C" int Engine_PrepareFlip();
extern "C" int Engine_Flip();

static void testSettings() {
    using namespace display;
    TempDir dir;
    auto file = dir.path() + "/modernized.ini";
    assert(display::read(file) == Settings{});
    std::ofstream fixture{std::filesystem::path(file)};
    fixture << "[Other]\nValue=3\n[Display]\nScalingMode=invalid\nFullscreen=4\n"
            << "CRTScanlineIntensity=0.35\nCRTMode=strong\nCRTCurvature=nan\n"
            << "CRTBloom=-1\nVSync=0\n[Game]\nPathfinding=classic\nOtherOption=1\n";
    fixture.close();
    assert(fixture && std::filesystem::file_size(file) > 0);
    auto s = display::read(file);
    assert(s.crt == CRT::Strong);
    assert(s.scan == .35f);
    assert(!s.vsync && !s.enhancedPaths);
    assert(s.bloom == .16f);
    assert(s.scale == Scale::Auto && !s.fullscreen && s.curve == 0);
    s.scale = Scale::Sharp;
    s.curve = .75f;
    assert(display::write(file, s));
    assert(display::read(file) == s);
    std::string line;
    std::ifstream in{std::filesystem::path(file)};
    std::getline(in, line);
    assert(line == "[Other]");
    in.close();
    display::init(dir.path(), true);
    assert(current().fullscreen);
    commit();
    assert(display::read(file) == s);
    beginPreview();
    shortcut(true);
    assert(current().crt == CRT::Off && display::read(file) == s);
    endPreview(false);
    assert(current().crt == s.crt && !current().enhancedPaths);
    beginPreview();
    apply(Settings{});
    endPreview(true);
    assert(display::read(file) == Settings{});
    std::ifstream updated{std::filesystem::path(file)};
    std::string contents((std::istreambuf_iterator<char>(updated)), {});
    assert(contents.find("OtherOption=1") != std::string::npos);
    assert(contents.find("Pathfinding=enhanced") != std::string::npos);
    assert(contents.find("Pathfinding=classic") == std::string::npos);
    assert(resolve(Scale::Auto, 640, 480, 1920, 1080) == Scale::Sharp);
    assert(resolve(Scale::Auto, 640, 480, 2560, 1440) == Scale::Integer);
    assert(resolve(Scale::Auto, 640, 480, 3840, 2160) == Scale::Sharp);
    assert(resolve(Scale::Auto, 640, 480, 3024, 1964) == Scale::Integer);
    assert(resolve(Scale::Auto, 640, 480, 3456, 2234) == Scale::Sharp);
    assert(resolve(Scale::Auto, 640, 480, 1920, 1010) == Scale::Integer);
    assert(resolve(Scale::Auto, 640, 480, 1920, 1011) == Scale::Sharp);
    assert(resolve(Scale::Integer, 640, 480, 500, 350) == Scale::Classic);
    for (float curve : {.1f, .5f, 1.f})
        for (int i = 0; i <= 20; ++i)
            for (int j = 0; j <= 20; ++j) {
                float u = i / 20.f, v = j / 20.f, x = u, y = v;
                warp(x, y, curve);
                unwarp(x, y, curve);
                assert(std::abs(u - x) * 1024 < .01 && std::abs(v - y) * 768 < .01);
            }
    display::init("", false);
}

// Map physical pixels back through SDL and the CRT mesh, including the edges.
static void testModes(SDL_Window *window) {
    using namespace display;
    auto *r = SDL_GetRenderer(window);
    int ww, wh, ow, oh;
    assert(SDL_GetWindowSize(window, &ww, &wh));
    assert(SDL_GetRenderOutputSize(r, &ow, &oh));
    beginPreview();
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            Settings s;
            s.scale = Scale(i);
            s.preset(CRT(j));
            s.curve = .8f;
            apply(s);
            SDL_FRect rect{};
            assert(SDL_GetRenderLogicalPresentationRect(r, &rect));
            if (resolve(s.scale, 640, 480, ow, oh) == Scale::Integer)
                assert(int(rect.w) % 640 == 0 && int(rect.h) % 480 == 0);
            for (int x : {1, 100, 320, 605, 638})
                for (int y : {1, 17, 240, 475}) {
                    float u = x / 640.f, v = y / 480.f;
                    if (j) warp(u, v, s.curve);
                    SDL_Event e{};
                    e.type = SDL_EVENT_MOUSE_MOTION;
                    e.motion.x = (rect.x + rect.w * u) * ww / ow;
                    e.motion.y = (rect.y + rect.h * v) * wh / oh;
                    dr_sdl_input_process_event(&e);
                    int mx, my;
                    Mouse_SamplePollPoint(&mx, &my, nullptr);
                    assert(mx == x && my == y);
                }
        }
    }
    apply(Settings{});
    for (auto sc : {SDL_SCANCODE_F7, SDL_SCANCODE_F8}) {
        SDL_Event e{};
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.scancode = sc;
        e.key.mod = SDL_KMOD_LCTRL | SDL_KMOD_LSHIFT;
        dr_sdl_input_process_event(&e);
        e.key.repeat = true;
        dr_sdl_input_process_event(&e);
    }
    assert(current().scale == Scale::Classic && current().crt == CRT::Subtle);
    endPreview(false);
    Mouse_ClearPacketQueue();
}

// Include the source upload and a readback fence at the end of each batch.
static void benchmark() {
    using namespace display;
    assert(SDL_Init(SDL_INIT_VIDEO));
    auto window = SDL_CreateWindow("Presentation benchmark", 1920, 1080, SDL_WINDOW_HIDDEN);
    assert(window);
    auto r = SDL_CreateRenderer(window, nullptr);
    assert(r);
    SDL_SetRenderVSync(r, 0);
    auto t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, 480);
    assert(t);
    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_NEAREST);
    std::vector<Uint32> pixels(640 * 480);
    for (size_t i = 0; i < pixels.size(); ++i)
        pixels[i] = 0xff000000u | Uint32(i * 2654435761u);
    Presentation pipeline;
    std::vector<Uint8> map(BattleMaxSpan * BattleMaxSpan);
    Uint32 palette[256];
    for (int i = 0; i < 256; ++i) palette[i] = 0xff000000u | i * 0x10101u;
    for (size_t i = 0; i < map.size(); ++i) map[i] = Uint8(i * 73);
    for (int i = 0; i < 7; ++i) {
        Settings s;
        s.scale = i == 0 ? Scale::Classic : Scale::Sharp;
        if (i == 2 || i == 3 || i == 6) s.preset(CRT::Classic);
        if (i == 3 || i == 6) s.curve = .6f;
        apply(s);
        WorldLayer layer;
        if (i >= 4) {
            layer = {map.data(), palette, BattleMaxSpan, i == 4 ? 896 : BattleMaxSpan};
            for (int y = 32; y < 480; ++y)
                for (int x = 0; x < BattleSize; ++x)
                    pixels[y * 640 + x] &= 0xffffffu;
        }
        Uint64 start = 0;
        for (int f = -10; f < 120; ++f) {
            if (!f) start = SDL_GetTicksNS();
            assert(SDL_UpdateTexture(t, nullptr, pixels.data(), 640 * 4));
            pipeline.present(r, t, 640, 480, layer);
            if (f == -1 || f == 119) {
                auto surface = SDL_RenderReadPixels(r, nullptr);
                assert(surface);
                SDL_DestroySurface(surface);
            }
            assert(SDL_FlushRenderer(r));
        }
        std::printf("%s %s CRT %s curve %.1f span %d: %.3f ms/frame\n", SDL_GetRendererName(r),
                    scaleNames[int(pipeline.effective)], crtNames[int(s.crt)], pipeline.curve,
                    layer.pixels ? layer.span : BattleSize,
                    double(SDL_GetTicksNS() - start) / 120e6);
        assert(pipeline.effective == s.scale && pipeline.curve == s.curve);
    }
    pipeline.reset();
    SDL_DestroyTexture(t);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

// Render a known flat colour. The centre must stay illuminated and the
// scanline mask must vary vertically without bleeding into the bars.
static void testPresentation(SDL_Window *window) {
    using namespace display;
    auto r = SDL_GetRenderer(window);
    auto t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, 480);
    assert(t);
    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_NEAREST);
    std::vector<Uint32> pixels(640 * 480, 0xff808080);
    assert(SDL_UpdateTexture(t, nullptr, pixels.data(), 640 * 4));
    Presentation pipeline;
    beginPreview();
    for (auto mode : {Scale::Classic, Scale::Integer, Scale::Sharp, Scale::Auto}) {
        Settings s;
        s.scale = mode;
        if (mode != Scale::Classic) s.preset(CRT::Strong);
        apply(s);
        pipeline.present(r, t, 640, 480);
        assert(pipeline.effective == resolve(mode, 640, 480, 1920, 1080));
        auto frame = SDL_RenderReadPixels(r, nullptr);
        assert(frame);
        int lo = 255, hi = 0;
        for (int y = 0; y < 12; ++y) {
            Uint8 red, green, blue, a;
            assert(SDL_ReadSurfacePixel(frame, frame->w / 2, frame->h / 2 + y, &red, &green, &blue, &a));
            lo = std::min(lo, int(green));
            hi = std::max(hi, int(green));
        }
        assert(lo > 60 && hi < 190);
        if (s.crt == CRT::Off)
            assert(lo == 128 && hi == 128);
        else
            assert(hi > lo);
        SDL_DestroySurface(frame);
    }
    endPreview(false);
    pipeline.reset();
    SDL_DestroyTexture(t);
}

// Exercise the complete upload and physical screenshot path. Every logical
// battlefield pixel contains four distinct native samples at 2x density.
static void testWorldCapture(int density) {
#if SDL_VERSION_ATLEAST(3, 4, 0)
    using namespace display;
    TempDir dir;
    auto previous = std::filesystem::current_path();
    std::filesystem::current_path(dir.path());
    auto frame = Engine_GetBackBufferPixels();
    std::fill_n(frame, 640 * 480, 70);
    auto fallback = frame + 32 * 640;
    std::vector<Uint8> native(BattleMaxSpan * BattleMaxSpan);
    for (int y = 0; y < BattleMaxSpan; ++y)
        for (int x = 0; x < BattleMaxSpan; ++x)
            native[y * BattleMaxSpan + x] = (x + y) % 2 ? 240 : 16;
    beginPreview();
    for (int span : {896, 673, BattleMaxSpan, 449, BattleSize}) {
        Settings settings;
        if (span == 673) {
            settings.scale = Scale::Sharp;
            settings.preset(CRT::Classic);
            settings.curve = .3f;
        }
        apply(settings);
        fallback[40] = 70;
        dr_sdl_video_world(native.data(), BattleMaxSpan, span, fallback, 640);
        fallback[40] = 190; // HUD mark painted after the scaling pass
        Uint8 cursor[32 * 32] = {70}; // identical to fallback, still opaque
        dr_sdl_video_world_cursor(cursor, 32, 20, 32);
        dr_sdl_video_world_panel(60, 32, 96, 56);
        capture("world.png");
        Engine_PrepareFlip();
        Engine_Flip();
        auto shot = SDL_LoadPNG("world.png");
        assert(shot && shot->w == 640 * density && shot->h == 480 * density);
        auto value = [&](int x, int y) {
            Uint8 r, g, b, a;
            assert(SDL_ReadSurfacePixel(shot, x, y, &r, &g, &b, &a));
            return int(g);
        };
        if (span == 673) {
            // The CRT and curvature passes must include the native layer.
            int high = 0;
            for (int x = 300 * density; x < 330 * density; ++x)
                high = std::max(high, value(x, 240 * density));
            assert(high > 95);
        } else {
            int y = 32 * density;
            assert(value(20 * density, y) == 70 && value(40 * density, y) == 190);
            assert(value(65 * density, y) == 70);
            assert(value(BattleSize * density, y) == 70 && value(0, y - 1) == 70);
            if (span == BattleSize)
                assert(value(0, y) == 70);
            else if (span == 449) {
                if (density == 3) {
                    // The nearest integer prescale keeps edge pixels sharp.
                    assert(value(2, y) < 65 && value(3, y) > 190);
                    assert(value(BattleSize * density - 1, y) == 16);
                }
            } else if (density == 2 && span == 896)
                assert(value(0, y) == 16 && value(1, y) == 240 && value(0, y + 1) == 240);
            else if (density == 1)
                assert(std::abs(value(100, y + 20) - 128) <= 2);
        }
        SDL_DestroySurface(shot);
    }
    endPreview(false);
    std::filesystem::current_path(previous);
#endif
}

// Opt-in real renderer test. Keep the window hidden so this can run on a
// developer's desktop without focus changes or switching macOS Spaces.
static void testZoomPresentation() {
    TempDir profile;
    display::init(profile.path(), false);
    SDL_setenv_unsafe("DR_CAPTURE_SIZE", "640x480", 1);
    dr_sdl_video_configure(1, 0, nullptr);
    Video_Initialize(nullptr, 640, 480, 8, 0);
    int count = 0;
    auto windows = SDL_GetWindows(&count);
    assert(windows && count == 1);
    auto window = windows[0];
    SDL_free(windows);
    auto renderer = SDL_GetRenderer(window);
    assert(renderer && (SDL_GetWindowFlags(window) & SDL_WINDOW_HIDDEN));
    std::printf("Zoom presentation on %s / %s\n", SDL_GetCurrentVideoDriver(), SDL_GetRendererName(renderer));
    auto resize = [&](int w, int h) {
        assert(SDL_SetWindowSize(window, w, h));
        assert(SDL_SyncWindow(window));
        dr_sdl_video_on_window_resized();
    };
    for (int density : {1, 2, 3, 1}) {
        resize(640 * density, 480 * density);
        testWorldCapture(density);
    }
    resize(1920, 1080);
    testPresentation(window);
    testModes(window);
    resize(1280, 960);
    for (int expected : {1, 0}) {
        assert(dr_sdl_video_toggle_fullscreen() == expected);
        assert(SDL_SyncWindow(window));
        dr_sdl_video_on_window_resized();
        auto flags = SDL_GetWindowFlags(window);
        assert(flags & SDL_WINDOW_HIDDEN);
        assert(!!(flags & SDL_WINDOW_FULLSCREEN) == expected);
        assert(SDL_GetRenderer(window) == renderer);
        testModes(window);
        testWorldCapture(2);
    }
    Video_Shutdown(nullptr);
    SDL_unsetenv_unsafe("DR_CAPTURE_SIZE");
    SDL_Quit();
}

// Exercise SDL's actual letterbox viewport and game input conversion.
static void testMapping() {
    dr_sdl_video_configure(1, 0, nullptr);
    Video_Initialize(nullptr, 640, 480, 8, 0);
    int count = 0;
    SDL_Window **windows = SDL_GetWindows(&count);
    assert(windows && count == 1);
    SDL_Window *window = windows[0];
    SDL_free(windows);
    assert(SDL_GetRenderer(window));
    auto resize = [window](int w, int h) {
        assert(SDL_SetWindowSize(window, w, h));
        assert(SDL_SyncWindow(window));
        SDL_PumpEvents();
        dr_sdl_video_on_window_resized();
    };
    auto check = [](float x, float y, int expectedX, int expectedY) {
        SDL_Event ev{};
        ev.type = SDL_EVENT_MOUSE_MOTION;
        ev.motion.x = x;
        ev.motion.y = y;
        dr_sdl_input_process_event(&ev);
        int mx, my;
        Mouse_SamplePollPoint(&mx, &my, nullptr);
        if (mx != expectedX || my != expectedY) fprintf(stderr,"map %f %f => %d %d expected %d %d\n",x,y,mx,my,expectedX,expectedY);
        assert(mx == expectedX && my == expectedY);
    };
    check(320, 240, 320, 240);
    testWorldCapture(1);
    resize(1280, 960);
    testWorldCapture(2);
    check(640, 480, 320, 240);
    check(1279, 959, 639, 479);
    resize(1920, 1080);
    check(960, 540, 320, 240);
    check(100, 540, 0, 240);
    check(1850, 540, 639, 240);
    check(600, 270, 160, 120);

    static double factor;
    static int anchorX, anchorY;
    dr_sdl_input_set_zoom_handler([](double scale, int x, int y) {
        factor = scale;
        anchorX = x;
        anchorY = y;
        return true;
    });
    SDL_Event wheel{};
    wheel.type = SDL_EVENT_MOUSE_WHEEL;
    wheel.wheel.windowID = SDL_GetWindowID(window);
    wheel.wheel.mouse_x = 100;
    wheel.wheel.mouse_y = 540;
    wheel.wheel.y = -6;
    dr_sdl_input_process_event(&wheel);
    assert(factor == 0);
    wheel.wheel.mouse_x = 960;
    dr_sdl_input_process_event(&wheel);
    assert(factor == .5 && anchorX == 320 && anchorY == 240);
    wheel.wheel.direction = SDL_MOUSEWHEEL_FLIPPED;
    dr_sdl_input_process_event(&wheel);
    assert(factor == 2);
#if SDL_VERSION_ATLEAST(3, 4, 0)
    SDL_Event pinch{};
    pinch.type = SDL_EVENT_PINCH_UPDATE;
    pinch.pinch.scale = .875f;
    dr_sdl_input_process_event(&pinch);
    assert(factor == .875 && anchorX == 160 && anchorY == 120);
#endif
    Key_ClearEvents();
    SDL_Event key{};
    key.type = SDL_EVENT_KEY_DOWN;
    key.key.mod = SDL_KMOD_CTRL | SDL_KMOD_SHIFT;
    for (auto code : {SDL_SCANCODE_MINUS, SDL_SCANCODE_EQUALS, SDL_SCANCODE_0}) {
        key.key.scancode = code;
        dr_sdl_input_process_event(&key);
        assert(anchorX == 224 && anchorY == 256);
        assert(code == SDL_SCANCODE_0 ? factor == 0 :
               code == SDL_SCANCODE_MINUS ? factor > 0 && factor < 1 : factor > 1);
    }
    unsigned char packet[16]{};
    assert(!Key_PeekEvent(packet));
    dr_sdl_input_set_zoom_handler(nullptr);
    testModes(window);
    testPresentation(window);
    resize(640, 800);
    check(320, 400, 320, 240);
    check(320, 50, 320, 0);
    check(320, 750, 320, 479);
    testModes(window);
    Video_Shutdown(nullptr);
    SDL_Quit();
}

static void testDragRelease() {
    Mouse_ClearPacketQueue();
    SDL_Event down{};
    down.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    down.button.button = SDL_BUTTON_LEFT;
    down.button.x = 40;
    down.button.y = 50;
    SDL_Event up = down;
    up.type = SDL_EVENT_MOUSE_BUTTON_UP;
    PendingEvent *head = nullptr, *tail = nullptr;
    PendingEvent event{};
    for (bool switchAway : {true, false}) {
        dr_sdl_input_process_event(&down);
        SDL_Event move{};
        move.type = SDL_EVENT_MOUSE_MOTION;
        for (int i = 0; i < 256; ++i) {
            move.motion.x = 40 + i;
            move.motion.y = 50 + i;
            dr_sdl_input_process_event(&move);
        }
        if (switchAway) {
            SDL_Event focus{};
            focus.type = SDL_EVENT_WINDOW_FOCUS_LOST;
            dr_sdl_input_process_event(&focus);
            focus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
            dr_sdl_input_process_event(&focus);
        }
        // A late release after switching away must not end the drag twice.
        dr_sdl_input_process_event(&up);
        Event_CollectPending(&tail, &head);
        assert(Event_Dequeue(&tail, &head, &event) && event.flags == 0x40);
        do {
            assert(Event_Dequeue(&tail, &head, &event));
        } while (event.flags == 0x8000);
        assert(event.flags == 0x200 && !head && !tail);
        assert(event.x == (switchAway ? 295 : 40) && event.y == (switchAway ? 305 : 50));
    }
}

static void testPauseKey() {
    SDL_Event ev{};
    ev.type = SDL_EVENT_KEY_DOWN;
    ev.key.key = SDLK_PAUSE;
    ev.key.scancode = SDL_SCANCODE_PAUSE;
    dr_sdl_input_process_event(&ev);
    ev.key.repeat = true;
    dr_sdl_input_process_event(&ev);
    ev.type = SDL_EVENT_KEY_UP;
    ev.key.repeat = false;
    dr_sdl_input_process_event(&ev);
    PendingEvent *head = nullptr, *tail = nullptr;
    PendingEvent event{};
    Event_CollectPending(&tail, &head);
    assert(Event_Dequeue(&tail, &head, &event));
    assert(event.flags == 0x80 && event.scanCode == 0x45);
    assert(!head && !tail);
}

// Exercise the same point coordinates on regular and high-density
// drawables without requiring a second physical monitor.
static void testDensities() {
    TempDir profile;
    display::init(profile.path(), false);
    for (bool retina : {false, true, false}) {
        if (retina)
            SDL_unsetenv_unsafe("DR_CAPTURE_SIZE");
        else
            SDL_setenv_unsafe("DR_CAPTURE_SIZE", "960x540", 1);
        dr_sdl_video_configure(1, 0, nullptr);
        Video_Initialize(nullptr, 640, 480, 8, 0);
        int count = 0;
        auto list = SDL_GetWindows(&count);
        assert(list && count == 1);
        auto window = list[0];
        SDL_free(list);
        assert(SDL_SetWindowSize(window, 960, 540));
        assert(SDL_SyncWindow(window));
        SDL_Event event{};
        event.type = SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED;
        dr_sdl_input_process_event(&event);
        std::printf("Mapping at density %.2f\n", SDL_GetWindowPixelDensity(window));
        testModes(window);
        Video_Shutdown(nullptr);
    }
    SDL_unsetenv_unsafe("DR_CAPTURE_SIZE");
    display::init("",false);
    SDL_Quit();
}

// Opt in on a desktop. The default CTest run needs no display server.
static void testDisplay(bool focusTest) {
    dr_sdl_video_configure(0, 0, nullptr);
    Video_Initialize(nullptr, 640, 480, 8, 0);
    int count = 0;
    SDL_Window **windows = SDL_GetWindows(&count);
    assert(windows && count == 1);
    SDL_Window *window = windows[0];
    SDL_free(windows);
    auto *renderer = SDL_GetRenderer(window);
    assert(renderer);
    std::printf("Display %s, renderer %s, pixel density %.2f, scale %.2f\n",
                SDL_GetCurrentVideoDriver(), SDL_GetRendererName(renderer),
                SDL_GetWindowPixelDensity(window), SDL_GetWindowDisplayScale(window));

    // The OS may grant focus asynchronously on window creation.
    SDL_SetWindowTitle(window, "Dark Reign input test - click to focus");
    auto waitForFocus = [window](bool expected) {
        const auto start = SDL_GetTicks();
        do {
            dr_platform_poll_events();
            if ((SDL_GetKeyboardFocus() == window) == expected) return true;
            SDL_Delay(10);
        } while (SDL_GetTicks() - start < 30000);
        std::fprintf(stderr, "Window flags 0x%llx, keyboard focus %p, mouse focus %p\n",
                     static_cast<unsigned long long>(SDL_GetWindowFlags(window)),
                     static_cast<void *>(SDL_GetKeyboardFocus()), static_cast<void *>(SDL_GetMouseFocus()));
        return false;
    };
    assert(SDL_RaiseWindow(window));
    if (focusTest) assert(waitForFocus(true));
    assert(SDL_SetWindowSize(window, 960, 540));
    assert(SDL_SyncWindow(window));
    SDL_PumpEvents();
    dr_sdl_video_on_window_resized();
    int width, height;
    assert(SDL_GetWindowSize(window, &width, &height));
    assert(width == 960 && height == 540);
    testModes(window);
    SDL_Event ev{};
    ev.type = SDL_EVENT_MOUSE_MOTION;
    ev.motion.x = width * 0.5f;
    ev.motion.y = height * 0.5f;
    dr_sdl_input_process_event(&ev);
    int mx, my;
    Mouse_SamplePollPoint(&mx, &my, nullptr);
    assert(mx == 320 && my == 240);

    ev = {};
    ev.type = SDL_EVENT_KEY_DOWN;
    ev.key.key = SDLK_RETURN;
    ev.key.scancode = SDL_SCANCODE_RETURN;
    ev.key.mod = SDL_KMOD_LALT;
    for (int expected : {1, 0}) {
        dr_sdl_input_process_event(&ev);
        assert(SDL_SyncWindow(window));
        assert(dr_sdl_video_is_fullscreen() == expected);
        // Cocoa can finish a Space transition after the resize acknowledgement.
        for (int i = 0; i < 300 && !!(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != expected; ++i) {
            dr_platform_poll_events();
            SDL_Delay(10);
        }
        assert(!!(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) == expected);
        // Changing the game's logical resolution must not lose Alt+Enter state.
        Video_Initialize(nullptr, expected ? 800 : 640, expected ? 600 : 480, 8, 0);
        assert(dr_sdl_video_is_fullscreen() == expected);
        assert(SDL_GetRenderer(window) == renderer);
    }
    if (!focusTest) {
        Video_Shutdown(nullptr);
        SDL_Quit();
        std::puts("PASS: native resize, CRT pointer mapping and fullscreen");
        return;
    }
    assert(waitForFocus(true));
    SDL_Event button{};
    button.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    button.button.button = SDL_BUTTON_LEFT;
    dr_sdl_input_process_event(&button);
    assert(SDL_HideWindow(window));
    assert(SDL_SyncWindow(window));
    assert(waitForFocus(false));
    int held = -1;
    Mouse_SamplePollPoint(nullptr, nullptr, &held);
    assert(!held);
    assert(SDL_ShowWindow(window));
    assert(SDL_SyncWindow(window));
    assert(SDL_RaiseWindow(window));
    assert(waitForFocus(true));
    Video_Shutdown(nullptr);
    SDL_Quit();
    std::puts("PASS: native resize, mouse mapping, fullscreen mode changes and focus loss");
}

int main(int argc, char **argv) {
    if (argc == 2 && std::strcmp(argv[1], "--zoom-presentation") == 0) {
        testZoomPresentation();
        return 0;
    }
    if (argc == 2 && std::strcmp(argv[1], "--presentation") == 0) {
        testDensities();
        testDisplay(false);
        return 0;
    }
    if (argc == 2 && std::strcmp(argv[1], "--benchmark") == 0) {
        benchmark();
        return 0;
    }
    if (argc == 2 && std::strcmp(argv[1], "--display") == 0) {
        testDisplay(true);
        return 0;
    }
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");

    testMapping();
    testDragRelease();
    testPauseKey();

    // 2. Cmd+Enter / Alt+Enter fullscreen toggle (must NOT leak Enter into game key queue)
    dr_sdl_video_configure(1, 0, nullptr);
    Key_ClearEvents();
    assert(dr_sdl_video_is_fullscreen() == 0);

    SDL_Event ev = {};
    ev.type = SDL_EVENT_KEY_DOWN;
    ev.key.key = SDLK_RETURN;
    ev.key.scancode = SDL_SCANCODE_RETURN;
    ev.key.mod = SDL_KMOD_LGUI;
    ev.key.repeat = false;
    dr_sdl_input_process_event(&ev);
    assert(dr_sdl_video_is_fullscreen() == 1);
    unsigned char keyBuf[16] = {};
    assert(Key_PeekEvent(keyBuf) == 0);

    // Repeat keydown should NOT flip fullscreen back
    ev.key.repeat = true;
    dr_sdl_input_process_event(&ev);
    assert(dr_sdl_video_is_fullscreen() == 1);

    // Alt+Enter toggles back to windowed
    ev.key.mod = SDL_KMOD_LALT;
    ev.key.repeat = false;
    dr_sdl_input_process_event(&ev);
    assert(dr_sdl_video_is_fullscreen() == 0);
    assert(Key_PeekEvent(keyBuf) == 0);

    // 3. Window resize event + mouse motion mapping
    SDL_Event resizeEv = {};
    resizeEv.type = SDL_EVENT_WINDOW_RESIZED;
    dr_sdl_input_process_event(&resizeEv);

    SDL_Event moveEv = {};
    moveEv.type = SDL_EVENT_MOUSE_MOTION;
    moveEv.motion.x = 410.0f;
    moveEv.motion.y = 290.0f;
    dr_sdl_input_process_event(&moveEv);
    int mx = 0, my = 0;
    Mouse_SamplePollPoint(&mx, &my, nullptr);
    assert(mx == 410 && my == 290);

    // Switching away mid-drag can swallow both release events.
    SDL_Event shift{};
    shift.type = SDL_EVENT_KEY_DOWN;
    shift.key.key = SDLK_LSHIFT;
    shift.key.scancode = SDL_SCANCODE_LSHIFT;
    shift.key.mod = SDL_KMOD_LSHIFT;
    dr_sdl_input_process_event(&shift);
    SDL_Event button{};
    button.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    button.button.button = SDL_BUTTON_LEFT;
    dr_sdl_input_process_event(&button);
    int held = 0;
    Mouse_SamplePollPoint(nullptr, nullptr, &held);
    assert(held == 1 && Key_GetModifiers() == 2);
    SDL_Event focus{};
    focus.type = SDL_EVENT_WINDOW_FOCUS_LOST;
    dr_sdl_input_process_event(&focus);
    focus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
    dr_sdl_input_process_event(&focus);
    Mouse_SamplePollPoint(nullptr, nullptr, &held);
    assert(!held && !Key_GetModifiers());
    Key_ClearEvents();

    // 4. Cmd+Q clean shutdown (must NOT leak 'Q' into game key queue)
    assert(dr_platform_should_quit() == 0);
    SDL_Event quitEv = {};
    quitEv.type = SDL_EVENT_KEY_DOWN;
    quitEv.key.key = SDLK_Q;
    quitEv.key.scancode = SDL_SCANCODE_Q;
    quitEv.key.mod = SDL_KMOD_LGUI;
    dr_sdl_input_process_event(&quitEv);
    assert(dr_platform_should_quit() == 1);
    assert(Key_PeekEvent(keyBuf) == 0);

    testSettings();
    std::printf("PASS: test_sdl_ux (aspect-preserved HiDPI mapping, Cmd/Alt+Enter fullscreen, Cmd+Q quit, resize)\n");
    return 0;
}
