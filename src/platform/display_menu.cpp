#include "display_menu.h"
#include "display.h"
#include "redwin_ui.h"
#include "pending_event.h"
#include "font_draw.h"
#include "igizone.h"
#include "igievnt_button_callbacks.h"
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace {
using namespace display;
using namespace redwin;

enum Item { Scaling, Filter, Scan, Curve, Bloom, Fullscreen, Vsync, Defaults, Cancel, Ok, Count };
constexpr const char *labels[] = {"Scaling",    "CRT",   "Scanlines", "Curvature", "Bloom",
                                  "Fullscreen", "VSync", "Defaults",  "Cancel",    "OK"};
void change(int item) {
    Settings s = current();
    auto step = [](float v) { return float((int(std::round(v * 20)) + 1) % 21) / 20; };
    switch (item) {
    case Scaling:
        s.scale = Scale((int(s.scale) + 1) % 4);
        break;
    case Filter:
        s.preset(CRT((int(s.crt) + 1) % 4));
        break;
    case Scan:
        s.scan = step(s.scan);
        break;
    case Curve:
        s.curve = step(s.curve);
        break;
    case Bloom:
        s.bloom = s.bloom >= .25f ? 0.f : std::min(.25f, step(s.bloom));
        break;
    case Fullscreen:
        s.fullscreen = !s.fullscreen;
        break;
    case Vsync:
        s.vsync = !s.vsync;
        break;
    case Defaults:
        s = {};
        break;
    default:
        return;
    }
    apply(s);
}

const char *value(int item) {
    const auto &s = current();
    switch (item) {
    case Scaling:
        return scaleNames[int(s.scale)];
    case Filter:
        return crtNames[int(s.crt)];
    case Fullscreen:
        return s.fullscreen ? "On" : "Off";
    case Vsync:
        return s.vsync ? "On" : "Off";
    default:
        static char buf[16];
        float v = item == Scan ? s.scan : item == Curve ? s.curve : s.bloom;
        std::snprintf(buf, sizeof(buf), "%d%%", int(std::round(100 * v)));
        return buf;
    }
}

void *controls[Defaults], *info;
char lastInfo[120];
Settings last;
void refresh(bool force) {
    char text[120];
    describe(text, sizeof(text));
    if (force || std::strcmp(lastInfo, text)) {
        std::strcpy(lastInfo, text);
        setNativeText(info, lastInfo);
    }
    if (!force && last == current()) return;
    last = current();
    for (int i = 0; i < Defaults; ++i) {
        char buf[80];
        std::snprintf(buf, sizeof(buf), "%s:  %s", labels[i], value(i));
        setNativeText(controls[i], buf);
    }
}

constexpr int baseId = 400;
int __fastcall dialog(DrShellDialogWindow *win, dr_uptr msg, dr_iptr a, dr_iptr b, dr_iptr c, dr_iptr d) {
    switch (msg & 0xffffffffUL) {
    case DR_RW_MSG_CREATE:
        createNativeText(win, 60, 28, 520, 28, "DISPLAY OPTIONS", 0xa3, 3);
        info = createNativeText(win, 76, 114, 456, 24, "", 0xa3, 2);
        for (int i = 0; i < Defaults; ++i) {
            bool left = i < Fullscreen;
            createNativeButton(win, left ? 80 : 380, left ? 151 + 36 * i : 151 + 36 * (i - Fullscreen),
                               left ? 262 : 152, 28, baseId + i, "", &controls[i]);
        }
        createNativeButton(win, 62, 344, 144, 30, baseId + Defaults, "DEFAULTS");
        createNativeButton(win, 215, 344, 144, 30, baseId + Cancel, "CANCEL");
        createNativeButton(win, 367, 344, 144, 30, baseId + Ok, "OK");
        refresh(true);
        return 0;
    case DR_RW_MSG_COMMAND:
        if (a == baseId + Cancel || a == baseId + Ok)
            win->modalResult = a == baseId + Ok ? 1 : 2;
        else
            change(int(a) - baseId);
        refresh(false);
        return 0;
    case DR_RW_MSG_KEYPRESS:
        if (a == 27) win->modalResult = 2;
        if (a == 13) win->modalResult = 1;
        return 0;
    case DR_RW_MSG_IDLE:
        refresh(false);
        break;
    }
    return Shell_BaseWindowProc(win, msg, a, b, c, d);
}

// A running match owns the font slots and palette. Use its original
// interface panel and event queue without entering a blocking modal loop.
extern "C" {
void __fastcall Igidisp_DrawPanelFrame(int, int, int, int, int);
extern unsigned char g_paletteRemaps[];
extern void *g_msgSfxButtonClick;
extern int g_igiMouseX, g_igiMouseY;
}

// Zone visibility survives tab changes. Only the Options panel has the
// Load/Save button in the active list, even when that button is disabled.
bool optionsVisible() {
    const Zone &button = zones[0x4f];
    return button.flag17 && (button.prevactive || button.nextactive) && !zones[12].flag17;
}
bool matchOpen = false;
int pressed = -1;
struct Box {
    int x, y, w, h;
    bool hit(int mx, int my) const { return mx >= x && mx < x + w && my >= y && my < y + h; }
};
constexpr Box launch{534, 72, 100, 20};
Box row(int i) {
    if (i >= Defaults) return {65 + 106 * (i - Defaults), 330, 100, 26};
    return {65, 120 + i * 29, 310, 26};
}
void text(int x, int y, const char *str, int font = 1) {
    provisional_sub_5a900(x, y, str, 0, 1, g_paletteRemaps + (font == 2 ? 512 : 0), nullptr, nullptr);
}
void closeMatch(bool accept) {
    matchOpen = false;
    pressed = -1;
    endPreview(accept);
}
} // namespace

int dr_display_shell() {
    beginPreview();
    void *root =
        RedWin_CreateControl(DR_RW_TAG_DIAL, nullptr, 0, 0, 0, 640, 480, reinterpret_cast<dr_iptr>("options"),
                             reinterpret_cast<dr_iptr>(&dialog), 0, 0);
    int result = 2;
    if (root) {
        Redwin_RestorePalette();
        result = Redwin_RunModalLoop(root);
        Redwin_SendMessage(root, DR_RW_MSG_DESTROY, 0, 0, 0, 0);
    }
    endPreview(result == 1);
    return result == 0xff ? 0xff : 3;
}

void dr_display_draw() {
    if (!optionsVisible()) {
        if (matchOpen) closeMatch(false);
        return;
    }
    text(launch.x, launch.y + 5, "[ Display ]", launch.hit(g_igiMouseX, g_igiMouseY) ? 1 : 2);
    if (!matchOpen) return;
    Igidisp_DrawPanelFrame(40, 48, 400, 384, 3);
    text(66, 66, "DISPLAY OPTIONS", 2);
    char line[120];
    describe(line, sizeof(line));
    text(66, 91, line);
    for (int i = 0; i < Count; ++i) {
        auto box = row(i);
        int font = box.hit(g_igiMouseX, g_igiMouseY) ? 2 : 1;
        text(box.x, box.y + 5, labels[i], font);
        if (i < Defaults) {
            std::snprintf(line, sizeof(line), "%s   >", value(i));
            text(204, box.y + 5, line, font);
        }
    }
}

bool dr_display_event(const PendingEvent &ev) {
    if (!optionsVisible()) return false;
    if (matchOpen && ev.flags == 0x80) {
        if (ev.ascii == 27 || ev.scanCode == 1)
            closeMatch(false);
        else if (ev.ascii == 13 || ev.scanCode == 28)
            closeMatch(true);
        return true;
    }
    int hit = -1;
    if (matchOpen) {
        for (int i = 0; i < Count; ++i)
            if (row(i).hit(ev.x, ev.y)) hit = i;
    } else if (launch.hit(ev.x, ev.y))
        hit = Count;
    else if (pressed < 0)
        return false;
    if (ev.flags & 0x40) pressed = hit;
    if (ev.flags & 0x200) {
        bool click = pressed >= 0 && pressed == hit;
        pressed = -1;
        if (click) {
            Gamemsg_Play(g_msgSfxButtonClick);
            if (hit == Count) {
                matchOpen = true;
                beginPreview();
            } else if (hit == Cancel || hit == Ok)
                closeMatch(hit == Ok);
            else
                change(hit);
        }
    }
    return true;
}
