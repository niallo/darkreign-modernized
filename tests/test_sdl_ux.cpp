#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_input.h"
#include "sdl_video.h"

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
void *Event_Dequeue(void) { return nullptr; }
void *Game_AllocateZeroed(unsigned n, unsigned s) { return std::calloc(n, s); }
}

void dr_ai_campaign_on_tick(unsigned) {}
void dr_gameplay_test_on_tick(unsigned) {}

extern "C" int Video_Initialize(void *, int, int, int, int);
extern "C" void Video_Shutdown(void *);

// Opt in on a desktop. The default CTest run needs no display server.
static void testDisplay() {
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

    assert(SDL_SetWindowSize(window, 960, 540));
    assert(SDL_SyncWindow(window));
    SDL_PumpEvents();
    dr_sdl_video_on_window_resized();
    int width, height;
    assert(SDL_GetWindowSize(window, &width, &height));
    assert(width == 960 && height == 540);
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
        assert(!!(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) == expected);
    }
    Video_Shutdown(nullptr);
    SDL_Quit();
    std::puts("PASS: native window resize, mouse coordinates and fullscreen transitions");
}

int main(int argc, char **argv) {
    if (argc == 2 && std::strcmp(argv[1], "--display") == 0) {
        testDisplay();
        return 0;
    }
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");

    // 1. Aspect-preserved letterbox/pillarbox window -> logical 640x480 coordinate mapping
    int lx = -1, ly = -1;

    // 1x 4:3 window (640x480)
    dr_sdl_video_map_window_to_logical(320.0f, 240.0f, 640, 480, 640, 480, &lx, &ly);
    assert(lx == 320 && ly == 240);

    // 2x Retina 4:3 window (1280x960)
    dr_sdl_video_map_window_to_logical(640.0f, 480.0f, 1280, 960, 640, 480, &lx, &ly);
    assert(lx == 320 && ly == 240);
    dr_sdl_video_map_window_to_logical(1279.0f, 959.0f, 1280, 960, 640, 480, &lx, &ly);
    assert(lx == 639 && ly == 479);

    // 16:9 widescreen (1920x1080): scale = 1080/480 = 2.25, viewW = 1440, pillarbox offX = 240
    dr_sdl_video_map_window_to_logical(960.0f, 540.0f, 1920, 1080, 640, 480, &lx, &ly);
    assert(lx == 320 && ly == 240);
    // Left pillarbox edge -> clamped to 0
    dr_sdl_video_map_window_to_logical(100.0f, 540.0f, 1920, 1080, 640, 480, &lx, &ly);
    assert(lx == 0 && ly == 240);
    // Right pillarbox edge -> clamped to 639
    dr_sdl_video_map_window_to_logical(1850.0f, 540.0f, 1920, 1080, 640, 480, &lx, &ly);
    assert(lx == 639 && ly == 240);

    // Tall 4:5 window (640x800): scale = 1.0, viewH = 480, letterbox offY = 160
    dr_sdl_video_map_window_to_logical(320.0f, 400.0f, 640, 800, 640, 480, &lx, &ly);
    assert(lx == 320 && ly == 240);
    dr_sdl_video_map_window_to_logical(320.0f, 50.0f, 640, 800, 640, 480, &lx, &ly);
    assert(lx == 320 && ly == 0);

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

    std::printf("PASS: test_sdl_ux (aspect-preserved HiDPI mapping, Cmd/Alt+Enter fullscreen, Cmd+Q quit, resize)\n");
    return 0;
}
