#define DR_PORT_NO_FOPEN_REDIRECT 1
extern void dr_ai_campaign_on_tick(unsigned tick) __attribute__((weak));
extern void dr_gameplay_test_on_tick(unsigned tick) __attribute__((weak));
extern "C" unsigned char g_keyRawState[256];
#include "sdl_input.h"
#include "pending_event.h"
#include "sdl_video.h"
#include "display.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {
ZoomHandler zoomHandler;
PanHandler panHandler;
HotkeyHandler hotkeyHandler;
bool rangeFocused = true;


// Must match include/graph.h GraphBitmap on LP64
struct DrGraphBitmap {
    unsigned char *pixels;
    int externalPixels;
    int width;
    int height;
};

// Must match include/key_event.h KeyEvent
#pragma pack(push, 1)
struct DrKeyEvent {
    int32_t scanCode;
    uint8_t ascii;
    uint8_t modifiers;
};
#pragma pack(pop)

// Must match include/mouse_poll.h MousePollPacket (with 32-bit x/y for LP64)
struct DrMousePollPacket {
    uint32_t kind;
    uint32_t time;
    int32_t x;
    int32_t y;
    uint32_t unknown;
    int32_t buttons;
    uint8_t modifiers;
};

struct ScriptAction {
    unsigned tick = 0;
    bool byFlip = false;
    std::string op;   // move, mousedown, mouseup, click, rclick, keydown, keyup, key, shot, quit
    int x = 0;
    int y = 0;
    std::string arg;
    bool fired = false;
};

struct SdlInputState {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int logicalW = 640;
    int logicalH = 480;

    // Mouse state
    int mouseX = 320;
    int mouseY = 240;
    int buttons = 0;          // bit0=L, bit1=R, bit2=M
    int clipMinX = 0;
    int clipMinY = 0;
    int clipMaxX = 639;
    int clipMaxY = 479;
    bool cursorVisible = false;
    bool cursorFrozen = false;
    int frozenX = 320;
    int frozenY = 240;
    int hotSpotX = 0;
    int hotSpotY = 0;
    DrGraphBitmap cursorBitmap = {nullptr, 1, 32, 32};

    uint32_t lastLeftDownMs = 0;
    int lastLeftDownX = -100;
    int lastLeftDownY = -100;
    uint32_t lastRightDownMs = 0;
    int lastRightDownX = -100;
    int lastRightDownY = -100;
    bool middlePanDeferred = false;
    Uint64 lastTrackpadScrollNs = 0;

    // Mouse packet ring buffer
    static constexpr int kMaxPackets = 128;
    DrMousePollPacket mousePackets[kMaxPackets] = {};
    int mouseHead = 0;
    int mouseTail = 0;
    int mouseCount = 0;

    // Keyboard state (DirectInput DIK_* 0..255)
    uint8_t keyRawState[256] = {};
    static constexpr int kMaxKeyEvents = 128;
    DrKeyEvent keyEvents[kMaxKeyEvents] = {};
    int keyHead = 0;
    int keyTail = 0;
    int keyCount = 0;

    // Scripted input actions for deterministic testing
    std::vector<ScriptAction> script;
};

SdlInputState g_in;

extern "C" {
uint32_t timeGetTime(void);
void *Game_AllocateZeroed(unsigned count, unsigned size);
void Game_FreeSlot(void *slot);
extern int g_tacticsWindowActive;
void dr_sdl_video_capture_now(const char *path);
void dr_sdl_video_request_quit(void);
}

static int clampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static uint32_t readKeyModifiers() {
    uint32_t mod = 0;
    if (g_in.keyRawState[0x2a] & 0x80) mod |= 0x02u; // LShift
    if (g_in.keyRawState[0x36] & 0x80) mod |= 0x01u; // RShift
    if ((g_in.keyRawState[0x1d] & 0x80) || (g_in.keyRawState[0x9d] & 0x80)) mod |= 0x04u; // Ctrl
    if ((g_in.keyRawState[0x38] & 0x80) || (g_in.keyRawState[0xb8] & 0x80)) mod |= 0x08u; // Alt
    if (g_in.keyRawState[0x0f] & 0x80) mod |= 0x10u; // Tab
    return mod;
}

static void pushMousePacket(uint32_t kind) {
    // High polling rates can fill a frame's queue with motion. Keep the
    // latest point and leave space for button transitions ending a drag.
    constexpr int capacity = SdlInputState::kMaxPackets;
    if (kind == 0x200u && g_in.mouseCount >= capacity - 6) {
        const int last = (g_in.mouseTail + capacity - 1) % capacity;
        if (g_in.mousePackets[last].kind != kind) return;
        g_in.mouseTail = last;
        --g_in.mouseCount;
    }
    if (g_in.mouseCount >= capacity) return;
    DrMousePollPacket pkt{};
    pkt.kind = kind;
    pkt.time = timeGetTime();
    pkt.x = g_in.mouseX;
    pkt.y = g_in.mouseY;
    pkt.unknown = 0;
    pkt.buttons = g_in.buttons;
    pkt.modifiers = static_cast<uint8_t>(readKeyModifiers());
    g_in.mousePackets[g_in.mouseTail] = pkt;
    g_in.mouseTail = (g_in.mouseTail + 1) % SdlInputState::kMaxPackets;
    ++g_in.mouseCount;
}

static void releaseMouseButton(int button, uint32_t kind) {
    if (!(g_in.buttons & button)) return;
    g_in.buttons &= ~button;
    pushMousePacket(kind);
}

static void pushKeyEvent(int dik, uint8_t ascii) {
    if (g_in.keyCount >= SdlInputState::kMaxKeyEvents) return;
    DrKeyEvent ev{};
    ev.scanCode = dik;
    ev.ascii = ascii;
    ev.modifiers = static_cast<uint8_t>(readKeyModifiers());
    g_in.keyEvents[g_in.keyTail] = ev;
    g_in.keyTail = (g_in.keyTail + 1) % SdlInputState::kMaxKeyEvents;
    ++g_in.keyCount;
}

// Map SDL_Scancode to DirectInput DIK_* scancode
static int sdlScancodeToDik(SDL_Scancode sc) {
    switch (sc) {
    case SDL_SCANCODE_ESCAPE: return 0x01;
    case SDL_SCANCODE_1: return 0x02;
    case SDL_SCANCODE_2: return 0x03;
    case SDL_SCANCODE_3: return 0x04;
    case SDL_SCANCODE_4: return 0x05;
    case SDL_SCANCODE_5: return 0x06;
    case SDL_SCANCODE_6: return 0x07;
    case SDL_SCANCODE_7: return 0x08;
    case SDL_SCANCODE_8: return 0x09;
    case SDL_SCANCODE_9: return 0x0A;
    case SDL_SCANCODE_0: return 0x0B;
    case SDL_SCANCODE_MINUS: return 0x0C;
    case SDL_SCANCODE_EQUALS: return 0x0D;
    case SDL_SCANCODE_BACKSPACE: return 0x0E;
    case SDL_SCANCODE_TAB: return 0x0F;
    case SDL_SCANCODE_Q: return 0x10;
    case SDL_SCANCODE_W: return 0x11;
    case SDL_SCANCODE_E: return 0x12;
    case SDL_SCANCODE_R: return 0x13;
    case SDL_SCANCODE_T: return 0x14;
    case SDL_SCANCODE_Y: return 0x15;
    case SDL_SCANCODE_U: return 0x16;
    case SDL_SCANCODE_I: return 0x17;
    case SDL_SCANCODE_O: return 0x18;
    case SDL_SCANCODE_P: return 0x19;
    case SDL_SCANCODE_LEFTBRACKET: return 0x1A;
    case SDL_SCANCODE_RIGHTBRACKET: return 0x1B;
    case SDL_SCANCODE_RETURN: return 0x1C;
    case SDL_SCANCODE_LCTRL: return 0x1D;
    case SDL_SCANCODE_A: return 0x1E;
    case SDL_SCANCODE_S: return 0x1F;
    case SDL_SCANCODE_D: return 0x20;
    case SDL_SCANCODE_F: return 0x21;
    case SDL_SCANCODE_G: return 0x22;
    case SDL_SCANCODE_H: return 0x23;
    case SDL_SCANCODE_J: return 0x24;
    case SDL_SCANCODE_K: return 0x25;
    case SDL_SCANCODE_L: return 0x26;
    case SDL_SCANCODE_SEMICOLON: return 0x27;
    case SDL_SCANCODE_APOSTROPHE: return 0x28;
    case SDL_SCANCODE_GRAVE: return 0x29;
    case SDL_SCANCODE_LSHIFT: return 0x2A;
    case SDL_SCANCODE_BACKSLASH: return 0x2B;
    case SDL_SCANCODE_Z: return 0x2C;
    case SDL_SCANCODE_X: return 0x2D;
    case SDL_SCANCODE_C: return 0x2E;
    case SDL_SCANCODE_V: return 0x2F;
    case SDL_SCANCODE_B: return 0x30;
    case SDL_SCANCODE_N: return 0x31;
    case SDL_SCANCODE_M: return 0x32;
    case SDL_SCANCODE_COMMA: return 0x33;
    case SDL_SCANCODE_PERIOD: return 0x34;
    case SDL_SCANCODE_SLASH: return 0x35;
    case SDL_SCANCODE_RSHIFT: return 0x36;
    case SDL_SCANCODE_KP_MULTIPLY: return 0x37;
    case SDL_SCANCODE_LALT: return 0x38;
    case SDL_SCANCODE_SPACE: return 0x39;
    case SDL_SCANCODE_CAPSLOCK: return 0x3A;
    case SDL_SCANCODE_F1: return 0x3B;
    case SDL_SCANCODE_F2: return 0x3C;
    case SDL_SCANCODE_F3: return 0x3D;
    case SDL_SCANCODE_F4: return 0x3E;
    case SDL_SCANCODE_F5: return 0x3F;
    case SDL_SCANCODE_F6: return 0x40;
    case SDL_SCANCODE_F7: return 0x41;
    case SDL_SCANCODE_F8: return 0x42;
    case SDL_SCANCODE_F9: return 0x43;
    case SDL_SCANCODE_F10: return 0x44;
    case SDL_SCANCODE_PAUSE: return 0x45;
    case SDL_SCANCODE_F11: return 0x57;
    case SDL_SCANCODE_F12: return 0x58;
    case SDL_SCANCODE_RCTRL: return 0x9D;
    case SDL_SCANCODE_RALT: return 0xB8;
    case SDL_SCANCODE_HOME: return 0xC7;
    case SDL_SCANCODE_UP: return 0xC8;
    case SDL_SCANCODE_PAGEUP: return 0xC9;
    case SDL_SCANCODE_LEFT: return 0xCB;
    case SDL_SCANCODE_RIGHT: return 0xCD;
    case SDL_SCANCODE_END: return 0xCF;
    case SDL_SCANCODE_DOWN: return 0xD0;
    case SDL_SCANCODE_PAGEDOWN: return 0xD1;
    case SDL_SCANCODE_INSERT: return 0xD2;
    case SDL_SCANCODE_DELETE: return 0xD3;
    default: return 0;
    }
}

static uint8_t sdlKeyToAscii(SDL_Keycode key, bool shift) {
    if (key == SDLK_RETURN) return '\r';
    if (key == SDLK_ESCAPE) return 27;
    if (key == SDLK_BACKSPACE) return '\b';
    if (key == SDLK_TAB) return '\t';
    if (key == SDLK_SPACE) return ' ';
    if (key >= SDLK_A && key <= SDLK_Z) {
        char base = static_cast<char>('a' + (key - SDLK_A));
        return static_cast<uint8_t>(shift ? std::toupper(static_cast<unsigned char>(base)) : base);
    }
    if (key >= SDLK_0 && key <= SDLK_9) {
        static const char kShiftDigits[] = ")!@#$%^&*(";
        int idx = static_cast<int>(key - SDLK_0);
        return static_cast<uint8_t>(shift ? kShiftDigits[idx] : ('0' + idx));
    }
    switch (key) {
    case SDLK_MINUS: return static_cast<uint8_t>(shift ? '_' : '-');
    case SDLK_EQUALS: return static_cast<uint8_t>(shift ? '+' : '=');
    case SDLK_LEFTBRACKET: return static_cast<uint8_t>(shift ? '{' : '[');
    case SDLK_RIGHTBRACKET: return static_cast<uint8_t>(shift ? '}' : ']');
    case SDLK_SEMICOLON: return static_cast<uint8_t>(shift ? ':' : ';');
    case SDLK_APOSTROPHE: return static_cast<uint8_t>(shift ? '"' : '\'');
    case SDLK_COMMA: return static_cast<uint8_t>(shift ? '<' : ',');
    case SDLK_PERIOD: return static_cast<uint8_t>(shift ? '>' : '.');
    case SDLK_SLASH: return static_cast<uint8_t>(shift ? '?' : '/');
    case SDLK_BACKSLASH: return static_cast<uint8_t>(shift ? '|' : '\\');
    case SDLK_GRAVE: return static_cast<uint8_t>(shift ? '~' : '`');
    default: return 0;
    }
}

static inline void setRawKeyState(int dik, uint8_t value) {
    if (dik > 0 && dik < 256) {
        g_in.keyRawState[dik] = value;
        g_keyRawState[dik] = value;
    }
}

static inline void clearRawKeyState() {
    std::memset(g_in.keyRawState, 0, sizeof(g_in.keyRawState));
    std::memset(g_keyRawState, 0, sizeof(g_keyRawState));
}

static void logicalPosition(float &lx, float &ly) {
    const float winX = lx, winY = ly;
    if (g_in.renderer) {
        SDL_RenderCoordinatesFromWindow(g_in.renderer, winX, winY, &lx, &ly);
        display::correctMouse(lx, ly);
    }
}

static void updateMouseLogicalPos(float lx, float ly) {
    logicalPosition(lx, ly);
    g_in.mouseX = clampInt(static_cast<int>(lx + 0.5f), g_in.clipMinX, g_in.clipMaxX);
    g_in.mouseY = clampInt(static_cast<int>(ly + 0.5f), g_in.clipMinY, g_in.clipMaxY);
}

static void updateOsCursorVisibility() {
    if (!g_in.window) return;
    if (g_in.cursorVisible) {
        SDL_HideCursor();
    } else {
        SDL_ShowCursor();
    }
}

static SDL_Scancode parseNamedKey(const std::string &name) {
    if (name == "comma") return SDL_SCANCODE_COMMA;
    if (name == "period") return SDL_SCANCODE_PERIOD;
    if (name == "ctrl") return SDL_SCANCODE_LCTRL;
    if (name == "shift") return SDL_SCANCODE_LSHIFT;
    if (name == "pause") return SDL_SCANCODE_PAUSE;
    if (name == "up") return SDL_SCANCODE_UP;
    if (name == "down") return SDL_SCANCODE_DOWN;
    if (name == "left") return SDL_SCANCODE_LEFT;
    if (name == "right") return SDL_SCANCODE_RIGHT;
    if (name == "esc" || name == "escape") return SDL_SCANCODE_ESCAPE;
    if (name == "enter" || name == "return") return SDL_SCANCODE_RETURN;
    if (name == "space") return SDL_SCANCODE_SPACE;
    if (name == "tab") return SDL_SCANCODE_TAB;
    if (name == "minus" || name == "-") return SDL_SCANCODE_MINUS;
    if (name == "equals" || name == "=") return SDL_SCANCODE_EQUALS;
    if (name.size() >= 2 && (name[0] == 'f' || name[0] == 'F')) {
        int fn = std::atoi(name.c_str() + 1);
        if (fn >= 1 && fn <= 12) return static_cast<SDL_Scancode>(SDL_SCANCODE_F1 + (fn - 1));
    }
    if (name == "h") return SDL_SCANCODE_H;
    if (name == "b") return SDL_SCANCODE_B;
    if (name == "o") return SDL_SCANCODE_O;
    if (name == "p") return SDL_SCANCODE_P;
    if (name.size() == 1) {
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(name[0])));
        if (c >= 'a' && c <= 'z') return static_cast<SDL_Scancode>(SDL_SCANCODE_A + (c - 'a'));
        if (c >= '1' && c <= '9') return static_cast<SDL_Scancode>(SDL_SCANCODE_1 + (c - '1'));
        if (c == '0') return SDL_SCANCODE_0;
    }
    return SDL_SCANCODE_UNKNOWN;
}

}  // namespace

extern "C" {

bool dr_range_focused() { return rangeFocused; }
bool dr_range_key() { return g_in.keyRawState[0x22] != 0; }

void dr_sdl_input_set_zoom_handler(ZoomHandler handler) {
    zoomHandler = handler;
}

void dr_sdl_input_set_pan_handler(PanHandler handler) {
    if (!handler) {
        g_in.middlePanDeferred = false;
        g_in.lastTrackpadScrollNs = 0;
    }
    panHandler = handler;
}

void dr_sdl_input_set_hotkey_handler(HotkeyHandler handler) {
    hotkeyHandler = handler;
}

void dr_sdl_input_set_renderer(SDL_Window *window, SDL_Renderer *renderer, int logicalW, int logicalH) {
    g_in.window = window;
    g_in.renderer = renderer;
    g_in.logicalW = logicalW > 0 ? logicalW : 640;
    g_in.logicalH = logicalH > 0 ? logicalH : 480;
    g_in.clipMinX = 0;
    g_in.clipMinY = 0;
    g_in.clipMaxX = g_in.logicalW - 1;
    g_in.clipMaxY = g_in.logicalH - 1;
    g_in.mouseX = clampInt(g_in.mouseX, g_in.clipMinX, g_in.clipMaxX);
    g_in.mouseY = clampInt(g_in.mouseY, g_in.clipMinY, g_in.clipMaxY);
    updateOsCursorVisibility();
}

void dr_sdl_input_process_event(const SDL_Event *ev) {
    if (!ev) return;
    switch (ev->type) {
    case SDL_EVENT_MOUSE_WHEEL:
        if (ev->wheel.x != 0.0f || ev->wheel.y != 0.0f) {
            int x = g_in.mouseX, y = g_in.mouseY;
            // A physical wheel event can arrive without a preceding motion
            // event after a resize. Reject letterbox coordinates before clipping.
            if (ev->wheel.windowID) {
                float lx = ev->wheel.mouse_x, ly = ev->wheel.mouse_y;
                logicalPosition(lx, ly);
                if (lx < 0 || ly < 0 || lx >= g_in.logicalW || ly >= g_in.logicalH) break;
                x = int(lx + .5f);
                y = int(ly + .5f);
            }
            const auto scrollMode = display::current().scroll;
            const bool hasX = ev->wheel.x != 0.0f;
            const bool hasFrac = std::fabs(ev->wheel.x - std::round(ev->wheel.x)) > 1e-4f ||
                                 std::fabs(ev->wheel.y - std::round(ev->wheel.y)) > 1e-4f;
            const Uint64 nowNs = ev->wheel.timestamp ? ev->wheel.timestamp : SDL_GetTicksNS();
            bool usePan = false;
            if (scrollMode == display::Scroll::Pan) {
                usePan = true;
            } else if (scrollMode == display::Scroll::Auto) {
                constexpr Uint64 trackpadLatchNs = 400000000ULL;
                if (hasX || hasFrac) {
                    g_in.lastTrackpadScrollNs = nowNs;
                    usePan = true;
                } else if (g_in.lastTrackpadScrollNs && nowNs >= g_in.lastTrackpadScrollNs &&
                           (nowNs - g_in.lastTrackpadScrollNs) <= trackpadLatchNs) {
                    usePan = true;
                }
            }
            if (usePan) {
                if (panHandler) {
                    // SDL already applies OS natural-scroll direction to wheel.x/y.
                    panHandler(PanAction::Scroll, ev->wheel.x, -ev->wheel.y, x, y);
                }
            } else if (zoomHandler && ev->wheel.y != 0.0f) {
                float steps = ev->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -ev->wheel.y : ev->wheel.y;
                zoomHandler(std::exp2(std::clamp(steps, -12.f, 12.f) / 6.), x, y);
            }
        }
        break;
#if SDL_VERSION_ATLEAST(3, 4, 0)
    case SDL_EVENT_PINCH_UPDATE:
        if (zoomHandler && ev->pinch.scale > 0)
            zoomHandler(ev->pinch.scale, g_in.mouseX, g_in.mouseY);
        break;
#endif
    case SDL_EVENT_MOUSE_MOTION:
        updateMouseLogicalPos(ev->motion.x, ev->motion.y);
        if (g_in.middlePanDeferred && panHandler) {
            panHandler(PanAction::MiddleMove, 0, 0, g_in.mouseX, g_in.mouseY);
        }
        pushMousePacket(0x200u);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
        updateMouseLogicalPos(ev->button.x, ev->button.y);
        uint32_t now = timeGetTime();
        if (ev->button.button == SDL_BUTTON_LEFT) {
            if (panHandler) panHandler(PanAction::StopInertia, 0, 0, g_in.mouseX, g_in.mouseY);
            g_in.buttons |= 1;
            bool dbl = (now - g_in.lastLeftDownMs <= 350u) &&
                       (std::abs(g_in.mouseX - g_in.lastLeftDownX) <= 4) &&
                       (std::abs(g_in.mouseY - g_in.lastLeftDownY) <= 4);
            g_in.lastLeftDownMs = now;
            g_in.lastLeftDownX = g_in.mouseX;
            g_in.lastLeftDownY = g_in.mouseY;
            pushMousePacket(dbl ? 0x022u : 0x002u);
        } else if (ev->button.button == SDL_BUTTON_RIGHT) {
            if (panHandler) panHandler(PanAction::StopInertia, 0, 0, g_in.mouseX, g_in.mouseY);
            g_in.buttons |= 2;
            bool dbl = (now - g_in.lastRightDownMs <= 350u) &&
                       (std::abs(g_in.mouseX - g_in.lastRightDownX) <= 4) &&
                       (std::abs(g_in.mouseY - g_in.lastRightDownY) <= 4);
            g_in.lastRightDownMs = now;
            g_in.lastRightDownX = g_in.mouseX;
            g_in.lastRightDownY = g_in.mouseY;
            pushMousePacket(dbl ? 0x048u : 0x008u);
        } else if (ev->button.button == SDL_BUTTON_MIDDLE) {
            if (panHandler && panHandler(PanAction::MiddleDown, 0, 0, g_in.mouseX, g_in.mouseY)) {
                g_in.middlePanDeferred = true;
            } else {
                g_in.buttons |= 4;
                pushMousePacket(0x080u);
            }
        }
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_UP:
        updateMouseLogicalPos(ev->button.x, ev->button.y);
        if (ev->button.button == SDL_BUTTON_LEFT) {
            releaseMouseButton(1, 0x004u);
        } else if (ev->button.button == SDL_BUTTON_RIGHT) {
            releaseMouseButton(2, 0x010u);
        } else if (ev->button.button == SDL_BUTTON_MIDDLE) {
            if (g_in.middlePanDeferred) {
                g_in.middlePanDeferred = false;
                const bool consumed =
                    panHandler && panHandler(PanAction::MiddleUp, 0, 0, g_in.mouseX, g_in.mouseY);
                if (!consumed) {
                    g_in.buttons |= 4;
                    pushMousePacket(0x080u);
                    releaseMouseButton(4, 0x100u);
                }
            } else {
                releaseMouseButton(4, 0x100u);
            }
        }
        break;
    case SDL_EVENT_KEY_DOWN: {
        bool hasGui = (ev->key.mod & SDL_KMOD_GUI) != 0;
        bool hasAlt = (ev->key.mod & SDL_KMOD_ALT) != 0;
        bool hasCtrl = (ev->key.mod & SDL_KMOD_CTRL) != 0;
        bool hasShift = (ev->key.mod & SDL_KMOD_SHIFT) != 0;
        auto code = ev->key.scancode;
        if (hasCtrl && hasShift) {
            if (zoomHandler && (code == SDL_SCANCODE_MINUS || code == SDL_SCANCODE_EQUALS ||
                                code == SDL_SCANCODE_0)) {
                const double factor = code == SDL_SCANCODE_0 ? 0 :
                    std::exp2((code == SDL_SCANCODE_MINUS ? -1. : 1.) / 6.);
                if (zoomHandler(factor, BattleWidth() / 2, 256)) break;
            }
            if (code == SDL_SCANCODE_F7 || code == SDL_SCANCODE_F8 || code == SDL_SCANCODE_F9) {
                if (!ev->key.repeat) {
                    if (code == SDL_SCANCODE_F9) display::capture("display.png");
                    else display::shortcut(code == SDL_SCANCODE_F8);
                }
                break;
            }
        }
        // Mac-native Cmd+=/Cmd+-/Cmd+0 zoom aliases.
        if (hasGui && !hasCtrl && !hasAlt && zoomHandler &&
            (code == SDL_SCANCODE_MINUS || code == SDL_SCANCODE_EQUALS || code == SDL_SCANCODE_0)) {
            const double factor = code == SDL_SCANCODE_0 ? 0 :
                std::exp2((code == SDL_SCANCODE_MINUS ? -1. : 1.) / 6.);
            if (zoomHandler(factor, BattleWidth() / 2, 256)) break;
        }
        if (hasGui && (ev->key.key == SDLK_Q)) {
            dr_sdl_video_request_quit();
            break;
        }
        if ((hasGui || hasAlt) &&
            (ev->key.key == SDLK_RETURN || ev->key.key == SDLK_KP_ENTER)) {
            if (!ev->key.repeat) {
                if (panHandler) panHandler(PanAction::Cancel, 0, 0, g_in.mouseX, g_in.mouseY);
                g_in.middlePanDeferred = false;
                dr_sdl_video_toggle_fullscreen();
                display::commit();
            }
            break;
        }
        int dik = sdlScancodeToDik(code);
        if (hotkeyHandler) {
            // Primary Mac-friendly bookmarks: Option/Alt+1..4 (jump) & Option/Alt+Shift+1..4 (save).
            if (hasAlt && !hasCtrl && !hasGui &&
                code >= SDL_SCANCODE_1 && code <= SDL_SCANCODE_4) {
                const int slot = int(code - SDL_SCANCODE_1);
                const auto action = hasShift ? HotkeyAction::SaveBookmark : HotkeyAction::JumpBookmark;
                if (ev->key.repeat || hotkeyHandler(action, slot)) break;
                // Even if slot is empty on jump, swallow Option+1..4 so it does not assign a control group.
                if (!hasShift) break;
            }
            // Secondary desktop / remappable bookmarks (default F5..F8 / Shift+F5..F8).
            if (!hasCtrl && !hasAlt && !hasGui && dik > 0) {
                const auto &hk = display::current().hotkeys;
                bool handled = false;
                for (int slot = 0; slot < 4; ++slot) {
                    if (dik == hk.bookmark[slot]) {
                        const auto action = hasShift ? HotkeyAction::SaveBookmark : HotkeyAction::JumpBookmark;
                        if (ev->key.repeat || hotkeyHandler(action, slot)) handled = true;
                        break;
                    }
                }
                if (handled) break;
                if (!hasShift && dik == hk.alertJump && !ev->key.repeat &&
                    hotkeyHandler(HotkeyAction::JumpAlert, 0)) {
                    break;
                }
            }
        }
        if ((code == SDL_SCANCODE_PAUSE || code == SDL_SCANCODE_F10 || (dik >= 2 && dik <= 11)) && ev->key.repeat) break;
        if (dik > 0 && dik < 256) {
            setRawKeyState(dik, 0x80u);
            uint8_t ascii = sdlKeyToAscii(ev->key.key, hasShift);
            pushKeyEvent(dik, ascii);
        }
        break;
    }
    case SDL_EVENT_KEY_UP: {
        int dik = sdlScancodeToDik(ev->key.scancode);
        setRawKeyState(dik, 0);
        break;
    }
    case SDL_EVENT_RENDER_TARGETS_RESET:
    case SDL_EVENT_RENDER_DEVICE_RESET:
        dr_sdl_video_reset_targets();
        break;
    case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
    case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
    case SDL_EVENT_WINDOW_RESIZED:
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        dr_sdl_video_on_window_resized();
        break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        rangeFocused = true;
        g_tacticsWindowActive = 1;
        updateOsCursorVisibility();
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        rangeFocused = false;
        if (panHandler) panHandler(PanAction::Cancel, 0, 0, g_in.mouseX, g_in.mouseY);
        g_in.middlePanDeferred = false;
        g_in.lastTrackpadScrollNs = 0;
        clearRawKeyState();
        // The game consumes queued releases as well as the polled mask.
        // SDL can lose capture before the physical button is released.
        releaseMouseButton(1, 0x004u);
        releaseMouseButton(2, 0x010u);
        releaseMouseButton(4, 0x100u);
        g_in.lastLeftDownX = g_in.lastRightDownX = -100;
        break;
    default:
        break;
    }
}

void dr_sdl_input_load_script(const char *scriptSpec) {
    g_in.script.clear();
    if (!scriptSpec || !*scriptSpec) return;
    std::string spec(scriptSpec);
    size_t pos = 0;
    while (pos < spec.size()) {
        size_t semi = spec.find(';', pos);
        if (semi == std::string::npos) semi = spec.size();
        std::string item = spec.substr(pos, semi - pos);
        pos = semi + 1;
        if (item.empty()) continue;

        // Format: tick:N:op[:arg]
        size_t c1 = item.find(':');
        if (c1 == std::string::npos) continue;
        size_t c2 = item.find(':', c1 + 1);
        if (c2 == std::string::npos) continue;
        std::string tickStr = item.substr(0, c1);
        std::string opStr = item.substr(c1 + 1, c2 - c1 - 1);
        std::string argStr = item.substr(c2 + 1);
        bool byFlip = false;
        if (tickStr == "tick" || tickStr == "flip") {
            byFlip = (tickStr == "flip");
            size_t c3 = argStr.find(':');
            if (c3 == std::string::npos) {
                tickStr = opStr;
                opStr = argStr;
                argStr.clear();
            } else {
                tickStr = opStr;
                opStr = argStr.substr(0, c3);
                argStr = argStr.substr(c3 + 1);
            }
        }
        ScriptAction act;
        act.tick = static_cast<unsigned>(std::strtoul(tickStr.c_str(), nullptr, 10));
        act.byFlip = byFlip;
        act.op = opStr;
        act.arg = argStr;
        size_t comma = argStr.find(',');
        if (comma != std::string::npos) {
            act.x = std::atoi(argStr.substr(0, comma).c_str());
            act.y = std::atoi(argStr.substr(comma + 1).c_str());
        }
        g_in.script.push_back(act);
    }
}

void dr_sdl_input_run_script_for_tick(unsigned tick) {
    dr_sdl_input_run_script_for_frame(tick, 0);
}

void dr_sdl_input_run_script_for_frame(unsigned tick, unsigned flip) {
    if (dr_ai_campaign_on_tick) dr_ai_campaign_on_tick(tick);
    if (dr_gameplay_test_on_tick) dr_gameplay_test_on_tick(tick);
    for (auto &act : g_in.script) {
        if (act.fired) continue;
        unsigned cur = act.byFlip ? flip : tick;
        if (cur < act.tick) continue;
        act.fired = true;
        if (act.op == "move") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            if (g_in.middlePanDeferred && panHandler) {
                panHandler(PanAction::MiddleMove, 0, 0, g_in.mouseX, g_in.mouseY);
            }
            pushMousePacket(0x200u);
        } else if (act.op == "mdown") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            if (panHandler && panHandler(PanAction::MiddleDown, 0, 0, g_in.mouseX, g_in.mouseY)) {
                g_in.middlePanDeferred = true;
            } else {
                g_in.buttons |= 4;
                pushMousePacket(0x080u);
            }
        } else if (act.op == "mup") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            if (g_in.middlePanDeferred) {
                g_in.middlePanDeferred = false;
                const bool consumed =
                    panHandler && panHandler(PanAction::MiddleUp, 0, 0, g_in.mouseX, g_in.mouseY);
                if (!consumed) {
                    g_in.buttons |= 4;
                    pushMousePacket(0x080u);
                    releaseMouseButton(4, 0x100u);
                }
            } else {
                releaseMouseButton(4, 0x100u);
            }
        } else if (act.op == "pan") {
            SDL_Event event{};
            event.type = SDL_EVENT_MOUSE_WHEEL;
            size_t comma = act.arg.find(',');
            if (comma != std::string::npos) {
                event.wheel.x = std::strtof(act.arg.substr(0, comma).c_str(), nullptr);
                event.wheel.y = std::strtof(act.arg.substr(comma + 1).c_str(), nullptr);
            } else {
                event.wheel.y = std::strtof(act.arg.c_str(), nullptr);
            }
            dr_sdl_input_process_event(&event);
        } else if (act.op == "mousedown") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            g_in.buttons |= 1;
            pushMousePacket(0x002u);
        } else if (act.op == "mouseup") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            g_in.buttons &= ~1;
            pushMousePacket(0x004u);
        } else if (act.op == "click") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            g_in.buttons |= 1;
            pushMousePacket(0x002u);
            g_in.buttons &= ~1;
            pushMousePacket(0x004u);
        } else if (act.op == "rclick") {
            g_in.mouseX = clampInt(act.x, g_in.clipMinX, g_in.clipMaxX);
            g_in.mouseY = clampInt(act.y, g_in.clipMinY, g_in.clipMaxY);
            g_in.buttons |= 2;
            pushMousePacket(0x008u);
            g_in.buttons &= ~2;
            pushMousePacket(0x010u);
        } else if (act.op == "keydown" || act.op == "keyup") {
            SDL_Event event{};
            event.type = act.op == "keydown" ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
            event.key.scancode = parseNamedKey(act.arg);
            event.key.key = SDL_GetKeyFromScancode(event.key.scancode, SDL_KMOD_NONE, false);
            dr_sdl_input_process_event(&event);
        } else if (act.op == "key") {
            SDL_Scancode sc = parseNamedKey(act.arg);
            int dik = sdlScancodeToDik(sc);
            if (dik > 0 && dik < 256) {
                g_in.keyRawState[dik] = 0x80u;
                SDL_Keycode kc = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
                pushKeyEvent(dik, sdlKeyToAscii(kc, false));
                g_in.keyRawState[dik] = 0;
            }
        } else if (act.op == "wheel") {
            SDL_Event event{};
            event.type = SDL_EVENT_MOUSE_WHEEL;
            event.wheel.y = std::strtof(act.arg.c_str(), nullptr);
            dr_sdl_input_process_event(&event);
#if SDL_VERSION_ATLEAST(3, 4, 0)
        } else if (act.op == "pinch") {
            SDL_Event event{};
            event.type = SDL_EVENT_PINCH_UPDATE;
            event.pinch.scale = std::strtof(act.arg.c_str(), nullptr);
            dr_sdl_input_process_event(&event);
#endif
        } else if (act.op == "hotkey") {
            SDL_Event event{};
            event.type = SDL_EVENT_KEY_DOWN;
            SDL_Keymod mod = SDL_KMOD_NONE;
            std::string rest = act.arg;
            for (size_t plus = rest.find('+'); plus != std::string::npos; plus = rest.find('+')) {
                std::string tok = rest.substr(0, plus);
                rest = rest.substr(plus + 1);
                if (tok == "alt" || tok == "opt") mod = static_cast<SDL_Keymod>(mod | SDL_KMOD_LALT);
                else if (tok == "shift") mod = static_cast<SDL_Keymod>(mod | SDL_KMOD_LSHIFT);
                else if (tok == "ctrl") mod = static_cast<SDL_Keymod>(mod | SDL_KMOD_LCTRL);
                else if (tok == "cmd" || tok == "gui") mod = static_cast<SDL_Keymod>(mod | SDL_KMOD_LGUI);
            }
            event.key.mod = mod;
            event.key.scancode = parseNamedKey(rest);
            event.key.key = SDL_GetKeyFromScancode(event.key.scancode, mod, false);
            dr_sdl_input_process_event(&event);
            event.type = SDL_EVENT_KEY_UP;
            dr_sdl_input_process_event(&event);
        } else if (act.op == "zoomreset") {
            SDL_Event event{};
            event.type = SDL_EVENT_KEY_DOWN;
            event.key.mod = SDL_KMOD_CTRL | SDL_KMOD_SHIFT;
            event.key.scancode = SDL_SCANCODE_0;
            dr_sdl_input_process_event(&event);
        } else if (act.op == "present") {
            display::capture(act.arg);
        } else if (act.op == "shot") {
            dr_sdl_video_capture_now(act.arg.c_str());
        } else if (act.op == "save") {
            extern int provisional_Save_c_routine_at_0x8f6b0(const char *path, int argument) __attribute__((weak));
            if (provisional_Save_c_routine_at_0x8f6b0) {
                const char *p = act.arg.empty() ? "quick.sav" : act.arg.c_str();
                int ok = provisional_Save_c_routine_at_0x8f6b0(p, 0);
                std::fprintf(stderr, "[script] save(%s) -> %d\n", p, ok);
            }
        } else if (act.op == "load") {
            extern int Save_LoadGame(const char *path, int loadData) __attribute__((weak));
            extern void Save_SetLastPath(const char *path) __attribute__((weak));
            extern int g_runMode __attribute__((weak));
            if (Save_LoadGame) {
                const char *p = act.arg.empty() ? "quick.sav" : act.arg.c_str();
                int res = Save_LoadGame(p, 0);
                std::fprintf(stderr, "[script] load(%s, 0) -> %d\n", p, res);
                if (res == 2 && Save_SetLastPath && &g_runMode) {
                    g_runMode = 7;
                    Save_SetLastPath(p);
                }
            }
        } else if (act.op == "quit") {
            dr_sdl_video_request_quit();
        }
    }
}

// =========================================================================
// Input / Key / Mouse / Event C API implementations
// =========================================================================
int Input_Initialize(void) { return 1; }
void Input_Shutdown(void) {}

int Key_Initialize(void) {
    clearRawKeyState();
    g_in.keyHead = g_in.keyTail = g_in.keyCount = 0;
    return 1;
}
void Key_ResetInput(void) { Key_Initialize(); }
void Key_Acquire(void) { clearRawKeyState(); }
void Key_Unacquire(void) {}
void Key_ClearEvents(void) { g_in.keyHead = g_in.keyTail = g_in.keyCount = 0; }
int Key_GetModifiers(void) { return static_cast<int>(readKeyModifiers()); }
void Key_PollState(void) { dr_platform_poll_events(); }

int Key_PeekEvent(void *outVoid) {
    if (!outVoid || g_in.keyCount <= 0) return 0;
    *static_cast<DrKeyEvent *>(outVoid) = g_in.keyEvents[g_in.keyHead];
    return 1;
}

int Key_PopEvent(void *outVoid) {
    if (!outVoid || g_in.keyCount <= 0) return 0;
    *static_cast<DrKeyEvent *>(outVoid) = g_in.keyEvents[g_in.keyHead];
    g_in.keyHead = (g_in.keyHead + 1) % SdlInputState::kMaxKeyEvents;
    --g_in.keyCount;
    return 1;
}

int Mouse_SetupEvents(void) {
    g_in.mouseHead = g_in.mouseTail = g_in.mouseCount = 0;
    g_in.buttons = 0;
    return 1;
}
void Mouse_ClearPacketQueue(void) { g_in.mouseHead = g_in.mouseTail = g_in.mouseCount = 0; }
void Mouse_ShutdownEvents(void) { Mouse_ClearPacketQueue(); }
void Mouse_Acquire(void) {}
void Mouse_Unacquire(void) {}
void Mouse_PollEvents(void) { dr_platform_poll_events(); }

void Mouse_SetClipBounds(int minX, int minY, int maxX, int maxY) {
    // Widget zones use legacy coordinates. Map drags already supply
    // their actual field boundary, which can itself be 639.
    if (minX >= BattleLayout::classic - BattleLayout::dock) {
        minX += battleLayout.extra();
        maxX += battleLayout.extra();
    } else if (minX == 0 && minY == 0 && maxX == 639) {
        maxX = battleLayout.width - 1;
    }
    g_in.clipMinX = minX;
    g_in.clipMinY = minY;
    g_in.clipMaxX = (maxX > minX) ? maxX : (minX + 1);
    g_in.clipMaxY = (maxY > minY) ? maxY : (minY + 1);
    g_in.mouseX = clampInt(g_in.mouseX, g_in.clipMinX, g_in.clipMaxX);
    g_in.mouseY = clampInt(g_in.mouseY, g_in.clipMinY, g_in.clipMaxY);
}

void Mouse_SetPosition(int x, int y) {
    g_in.mouseX = clampInt(x, g_in.clipMinX, g_in.clipMaxX);
    g_in.mouseY = clampInt(y, g_in.clipMinY, g_in.clipMaxY);
}

void Mouse_FreezeCursor(void) {
    g_in.frozenX = g_in.mouseX;
    g_in.frozenY = g_in.mouseY;
    g_in.cursorFrozen = true;
}

void Mouse_UnfreezeCursor(void) {
    g_in.cursorFrozen = false;
}

void Mouse_SetCursorBitmap(unsigned char *pixels, int width, int hotSpotX, int hotSpotY) {
    g_in.cursorBitmap.pixels = pixels;
    g_in.cursorBitmap.externalPixels = 1;
    g_in.cursorBitmap.width = width > 0 ? width : 32;
    g_in.cursorBitmap.height = 32;
    g_in.hotSpotX = hotSpotX;
    g_in.hotSpotY = hotSpotY;
}

void Mouse_GetCursor(void **cursorOut, int *xOut, int *yOut) {
    int cx = g_in.cursorFrozen ? g_in.frozenX : g_in.mouseX;
    int cy = g_in.cursorFrozen ? g_in.frozenY : g_in.mouseY;
    if (cursorOut) *cursorOut = &g_in.cursorBitmap;
    if (xOut) *xOut = cx - g_in.hotSpotX;
    if (yOut) *yOut = cy - g_in.hotSpotY;
}

int Mouse_ShowCursor(void) {
    int prev = g_in.cursorVisible ? 1 : 0;
    g_in.cursorVisible = true;
    updateOsCursorVisibility();
    return prev;
}

int Mouse_HideCursor(void) {
    int prev = g_in.cursorVisible ? 1 : 0;
    g_in.cursorVisible = false;
    updateOsCursorVisibility();
    return prev;
}

int Mouse_SetCursorVisible(int visible) {
    return visible ? Mouse_ShowCursor() : Mouse_HideCursor();
}

int Mouse_IsCursorVisible(void) {
    return (g_in.cursorVisible && g_in.cursorBitmap.pixels != nullptr) ? 1 : 0;
}

void Mouse_SamplePollPoint(int *xOut, int *yOut, int *buttonsOut) {
    if (xOut) *xOut = g_in.mouseX;
    if (yOut) *yOut = g_in.mouseY;
    if (buttonsOut) *buttonsOut = g_in.buttons;
}

static int popMousePacket(DrMousePollPacket *out) {
    if (!out || g_in.mouseCount <= 0) return 0;
    *out = g_in.mousePackets[g_in.mouseHead];
    g_in.mouseHead = (g_in.mouseHead + 1) % SdlInputState::kMaxPackets;
    --g_in.mouseCount;
    return 1;
}

PendingEvent *g_eventQueueHead = nullptr;
PendingEvent *g_eventQueueTail = nullptr;

void Event_ClearQueue(void) {
    Mouse_ClearPacketQueue();
    Key_ClearEvents();
    PendingEvent tmp{};
    while (Event_Dequeue(&g_eventQueueTail, &g_eventQueueHead, &tmp)) {
    }
}

void sub_64490(void) {
    Event_ClearQueue();
}

void Event_CollectPending(PendingEvent **tail, PendingEvent **head) {
    if (!tail || !head) return;

    dr_platform_poll_events();

    DrMousePollPacket pkt{};
    while (popMousePacket(&pkt)) {
        uint32_t remaining = pkt.kind;
        uint32_t mask = 1u;
        while (remaining) {
            if (remaining & 1u) {
                auto *ev = static_cast<PendingEvent *>(Game_AllocateZeroed(1, sizeof(PendingEvent)));
                if (ev) {
                    ev->x = pkt.x;
                    ev->y = pkt.y;
                    ev->modifiers = pkt.modifiers;
                    ev->mouseWord = pkt.unknown;
                    if (mask & 0x002u) ev->flags |= 0x0040u;
                    if (mask & 0x004u) ev->flags |= 0x0200u;
                    if (mask & 0x008u) ev->flags |= 0x0020u;
                    if (mask & 0x010u) ev->flags |= 0x0400u;
                    if (mask & 0x020u) { ev->flags |= 0x0800u; ev->mouseButtonEvent = 1; }
                    if (mask & 0x040u) { ev->flags |= 0x1000u; ev->mouseButtonEvent = 1; }
                    if (mask & 0x080u) ev->flags |= 0x2000u;
                    if (mask & 0x100u) ev->flags |= 0x4000u;
                    if (mask & 0x200u) ev->flags |= 0x8000u;
                    ev->next = nullptr;
                    if (!*tail) {
                        *head = ev;
                        *tail = ev;
                    } else {
                        (*tail)->next = ev;
                        *tail = ev;
                    }
                }
            }
            remaining >>= 1;
            mask <<= 1;
        }
    }

    DrKeyEvent key{};
    while (Key_PopEvent(&key)) {
        auto *ev = static_cast<PendingEvent *>(Game_AllocateZeroed(1, sizeof(PendingEvent)));
        if (ev) {
            ev->x = g_in.mouseX;
            ev->y = g_in.mouseY;
            ev->flags = 0x80u;
            ev->ascii = key.ascii;
            ev->scanCode = key.scanCode;
            ev->modifiers = key.modifiers;
            ev->next = nullptr;
            if (!*tail) {
                *head = ev;
                *tail = ev;
            } else {
                (*tail)->next = ev;
                *tail = ev;
            }
        }
    }
}

}  // extern "C"
