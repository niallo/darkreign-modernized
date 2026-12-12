// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Span: [0x1aa190, 0x1aa6ac) (1308 B body; [0x1aa190, 0x1aa781) = 1521 B
// including the 213 B VC4.2 EH unwind tail) — UiCheckBox constructor
// (queue symbol: provisional_sub_1aa190).
//
// Identity and ABI evidence:
// - Two direct __thiscall callers in the map editor UI (RVA 0xe0163
//   "DrawAltitude"/"Altitude" and RVA 0xe0238 "DrawTerrain"/"Terrain")
//   allocate 0x1bc bytes, pass receiver in ECX and 11 stack dwords (ret 0x2c).
// - Calls base UiButtonBase constructor at RVA 0x1a92b0 (11 stack args) with
//   four temporary UiBitmap descriptors referencing 11x18 (0xb x 0x12) tiles
//   from "comsgbox.bmp" at x = 22, 33, 0, 11 and an empty base caption (""),
//   unwinding to ??1UiButtonBase@@QAE@XZ at RVA 0x14e110.
// - Default-constructs EditorString caption (+0x144), two UiBitmap members
//   (+0x150, +0x180), and UiPoint labelPosition (+0x1b0), installs primary and
//   secondary vtables at RVAs 0x1b3730 (+0x00) and 0x1b3728 (+0x10).
// - Computes labelPosition = (bounds->x + labelOffset->x, bounds->y + labelOffset->y),
//   stores valueTarget (+0x138), initializes buttonState0 (+0x48), buttonState1
//   (+0x4c), and controlFlags bit 0x1000 (+0x24) from (*valueTarget != offValue),
//   stores onValue (+0x13c) and offValue (+0x140), and assigns caption (+0x144).
// - Class, member, and unobserved parameter names remain provisional.

#include "retail_strings.h"

extern "C" {
extern const void *rectMethods[];               // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const void *g_uiBitmapVtable[];              // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *pointDispatch[];               // RVA 0x1b26a8 (bound: _editMemberTable)
extern unsigned char g_paletteRemaps[];             // RVA 0x36a000 (bound: _g_paletteRemaps)

extern const void *g_uiCheckBoxPrimaryVtable[];     // RVA 0x1b3730 (.rdata)
extern const void *g_uiCheckBoxSecondaryVtable[];   // RVA 0x1b3728 (.rdata)
extern const char g_uiCheckBoxEmptyCaption[];       // RVA 0x212f28 (.data, "")
extern const char g_uiCheckBoxSpritePathStateD[];   // RVA 0x212f2c (.data, "comsgbox.bmp")
extern const char g_uiCheckBoxSpritePathStateC[];   // RVA 0x212f3c (.data, "comsgbox.bmp")
extern const char g_uiCheckBoxSpritePathStateB[];   // RVA 0x212f4c (.data, "comsgbox.bmp")
extern const char g_uiCheckBoxSpritePathStateA[];   // RVA 0x212f5c (.data, "comsgbox.bmp")
}

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        text = 0;
        length = 0;
        capacity = 0;
    }

    EditorString(const char *source);                  // RVA 0x1a0280 (bound: ??0EditorString@@QAE@PBD@Z)
    ~EditorString();                                   // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
    EditorString operator=(const EditorString &other); // RVA 0x1a0380 (claimed: ??4EditorString@@QAE?AU0@ABU0@@Z)
    EditorString operator=(const char *source);        // RVA 0x1a04f0 (claimed: ??4EditorString@@QAE?AU0@PBD@Z)
};

struct UiPoint {
    const void **vtable;
    int x;
    int y;

    UiPoint() : vtable(pointDispatch) {}
};

struct UiBounds : public UiPoint {
    int width;
    int height;

    UiBounds() : UiPoint() {
        vtable = rectMethods;
    }

    UiBounds(int left, int top, int rectWidth, int rectHeight) : UiPoint() {
        vtable = rectMethods;
        x = left;
        y = top;
        width = rectWidth;
        height = rectHeight;
    }

    void operator=(const UiBounds &other); // RVA 0xe5c40 (bound: ??4UiBounds@@QAEXABU0@@Z)
};

struct UiPanelLink {
    unsigned char *paletteRemap;
    int remapState;

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public UiBounds {
    EditorString name;      // +0x14..+0x1f
    void *surface;          // +0x20
    unsigned int flag0 : 1; // +0x24 bit 0
    unsigned int flag1 : 1; // +0x24 bit 1
    UiPanelLink paletteLink; // +0x28..+0x2f

    UiBitmap() : UiBounds(), name(), paletteLink() {
        vtable = g_uiBitmapVtable;
        surface = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    UiBitmap(const EditorString &bitmapName, const UiBounds &bounds, int transparent)
        : UiBounds(), name(), paletteLink() {
        vtable = g_uiBitmapVtable;
        surface = 0;
        name = bitmapName;
        flag1 = 0;
        UiBounds::operator=(bounds);
        flag0 = transparent;
    }

    ~UiBitmap(); // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
};

struct UiButtonBase {
    const void **primaryVtable;      // +0x00
    unsigned int basePrefix04[3];    // +0x04..+0x0f
    const void **secondaryVtable;    // +0x10
    unsigned int baseBounds14[4];    // +0x14..+0x23
    unsigned int controlFlags;       // +0x24
    unsigned int baseMiddle28[8];    // +0x28..+0x47
    int buttonState0;                // +0x48
    int buttonState1;                // +0x4c
    unsigned int baseTail50[58];     // +0x50..+0x137

    UiButtonBase(const char *name,
                 void *callback,
                 const void *bounds,
                 const void *graphicA,
                 const void *graphicB,
                 const void *graphicC,
                 const void *graphicD,
                 const char *caption,
                 const void *styleSpec,
                 void *owner,
                 int flags); // RVA 0x1a92b0 (claimed: ??0UiButtonBase@@QAE@PBDPAXPBX2222021H@Z)
    ~UiButtonBase();         // RVA 0x14e110 (bound: ??1UiButtonBase@@QAE@XZ)
};

struct UiCheckBox : public UiButtonBase {
    int *valueTarget;          // +0x138
    int onValue;               // +0x13c
    int offValue;              // +0x140
    EditorString label;        // +0x144..+0x14f
    UiBitmap checkedBitmap;    // +0x150..+0x17f
    UiBitmap uncheckedBitmap;  // +0x180..+0x1af
    UiPoint labelPosition;     // +0x1b0..+0x1bb

    UiCheckBox(const char *name,
               void *callback,
               const void *bounds,
               const void *labelOffset,
               const char *caption,
               const void *styleSpec,
               void *owner,
               int flags,
               int *targetValue,
               int activeValue,
               int inactiveValue);
};


static inline UiBitmap *dr_tmp_bitmap(const UiBitmap &b) { return const_cast<UiBitmap *>(&b); }

UiCheckBox::UiCheckBox(const char *name,
                       void *callback,
                       const void *bounds,
                       const void *labelOffset,
                       const char *caption,
                       const void *styleSpec,
                       void *owner,
                       int flags,
                       int *targetValue,
                       int activeValue,
                       int inactiveValue)
    : UiButtonBase(
          name,
          callback,
          bounds,
          dr_tmp_bitmap(UiBitmap(EditorString(DR_STR(g_uiCheckBoxSpritePathStateA, "comsgbox.bmp")),
                    UiBounds(22, 0, 11, 18),
                    0)),
          dr_tmp_bitmap(UiBitmap(EditorString(DR_STR(g_uiCheckBoxSpritePathStateB, "comsgbox.bmp")),
                    UiBounds(33, 0, 11, 18),
                    0)),
          dr_tmp_bitmap(UiBitmap(EditorString(DR_STR(g_uiCheckBoxSpritePathStateC, "comsgbox.bmp")),
                    UiBounds(0, 0, 11, 18),
                    0)),
          dr_tmp_bitmap(UiBitmap(EditorString(DR_STR(g_uiCheckBoxSpritePathStateD, "comsgbox.bmp")),
                    UiBounds(11, 0, 11, 18),
                    0)),
          DR_STR(g_uiCheckBoxEmptyCaption, ""),
          styleSpec,
          owner,
          flags),
      label(),
      checkedBitmap(),
      uncheckedBitmap(),
      labelPosition()
{
    primaryVtable = g_uiCheckBoxPrimaryVtable;
    secondaryVtable = g_uiCheckBoxSecondaryVtable;

    const UiBounds *controlBounds = (const UiBounds *)bounds;
    const UiBounds *offsetBounds = (const UiBounds *)labelOffset;
    labelPosition.x = controlBounds->x;
    labelPosition.y = controlBounds->y;
    labelPosition.x += offsetBounds->x;
    labelPosition.y += offsetBounds->y;

    valueTarget = targetValue;
    if (*valueTarget == inactiveValue) {
        buttonState0 = 0;
        buttonState1 = 0;
        controlFlags &= ~0x1000u;
    } else {
        buttonState0 = 1;
        buttonState1 = 1;
        controlFlags |= 0x1000u;
    }

    onValue = activeValue;
    offValue = inactiveValue;
    label = caption;
}
