#include <stdint.h>
#include "dr_types.h"
#include "redwin_control.h"
#include "retail_strings.h"

// Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x18aa80..0x18ad10 (656 bytes).
// Provisional symbol: provisional_sub_18aa80 (existing entry binding @sub_18aa80@0).
// Initializes RedWin palette fade state, clears the 20-entry font table, loads
// scrollbar .FLT graphics and PIXL dimensions, and registers the 8 built-in
// RedWin UI control classes.

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(RedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

struct RedwinPixelChunk {
    uint32_t tag;
    uint32_t size;
    uint32_t reserved;
    unsigned short width;
    unsigned short height;
};

extern "C" {
// Claimed / existing bindings:
void * __fastcall Game_Allocate(unsigned int size);                // RVA 0x26220 (@Game_Allocate@4)
extern RedwinFont g_redwinFonts[20];                               // RVA 0x362810 (_g_redwinFonts)

// External callees requiring semantic bindings:
void * __fastcall Redwin_LoadResource(const char *name,            // RVA 0x18c210 (legacy @sub_18c210@12)
                                      unsigned long extTag,
                                      void *existing);
void * __fastcall Redwin_FindChunk(void *resource,                 // RVA 0x18c360 (unbound)
                                   unsigned long chunkTag);

// Built-in RedWin control handlers:
int __fastcall Redwin_RectControlProc(void *control, unsigned long message,
                                      unsigned long param1, unsigned long param2,
                                      unsigned long param3, unsigned long param4);      // RVA 0x189380
int __fastcall Redwin_ButtonControlProc(void *control, unsigned long message,
                                        unsigned long param1, unsigned long param2,
                                        unsigned long param3, unsigned long param4);    // RVA 0x189410
int __fastcall Redwin_GrabControlProc(void *control, unsigned long message,
                                      unsigned long param1, unsigned long param2,
                                      unsigned long param3, unsigned long param4);      // RVA 0x189640
int __fastcall Redwin_ScrollControlProc(void *control, unsigned long message,
                                        unsigned long param1, unsigned long param2,
                                        unsigned long param3, unsigned long param4);    // RVA 0x189900
int __fastcall Redwin_TextControlProc(void *control, unsigned long message,
                                      unsigned long param1, unsigned long param2,
                                      unsigned long param3, unsigned long param4);      // RVA 0x189db0
int __fastcall Redwin_ListControlProc(void *control, unsigned long message,
                                      unsigned long param1, unsigned long param2,
                                      unsigned long param3, unsigned long param4);      // RVA 0x18a140
int __fastcall Redwin_ScrollBoxControlProc(void *control, unsigned long message,
                                           unsigned long param1, unsigned long param2,
                                           unsigned long param3, unsigned long param4); // RVA 0x18a6a0
int __fastcall Redwin_ListBoxControlProc(void *control, unsigned long message,
                                         unsigned long param1, unsigned long param2,
                                         unsigned long param3, unsigned long param4);   // RVA 0x18a8c0

// External .data globals:
extern RedwinControlClass *g_redwinControlClasses;                 // RVA 0x20f06c (unbound)
extern int g_redwinPaletteScale;                                   // RVA 0x20f07c (legacy _provisional_scale_20f07c)
extern int g_redwinPaletteFadeStep;                                // RVA 0x20f080 (unbound)
extern int g_redwinScrollWidth;                                    // RVA 0x20f084 (unbound)
extern int g_redwinScrollStepHeight;                               // RVA 0x20f088 (unbound)
extern void *g_redwinScrollGraphic;                                // RVA 0x20f08c (unbound)
extern void *g_redwinScrollBarGraphic;                             // RVA 0x20f090 (unbound)
extern void *g_redwinScrollBtnXGraphic;                            // RVA 0x20f094 (unbound)
extern void *g_redwinScrollBtnSGraphic;                            // RVA 0x20f098 (unbound)

// External .data string literals:
extern const char g_redwinScrollName[];                            // RVA 0x20f118 ("scroll")
extern const char g_redwinScrollBarName[];                         // RVA 0x20f120 ("scrollb")
extern const char g_redwinScrollBtnXName[];                        // RVA 0x20f128 ("scrbnx")
extern const char g_redwinScrollBtnSName[];                        // RVA 0x20f130 ("scrbns")
}

static inline void Redwin_RegisterControlClass(unsigned long tag,
                                               RedwinControlProc handler,
                                               unsigned int instanceSize) {
    if (handler != 0) {
        RedwinControlClass *node =
            (RedwinControlClass *)Game_Allocate(sizeof(RedwinControlClass));
        if (node != 0) {
            node->next = g_redwinControlClasses;
            node->tag = tag;
            node->handler = handler;
            node->instanceSize = instanceSize;
            g_redwinControlClasses = node;
        }
    }
}

extern "C" int __fastcall Redwin_Initialize() {
    g_redwinPaletteScale = 0;
    g_redwinPaletteFadeStep = 0;

    for (int i = 0; i < 20; ++i) {
        g_redwinFonts[i].loaded = 0;
    }

    g_redwinScrollGraphic = Redwin_LoadResource(
        DR_STR(g_redwinScrollName, "scroll"), '.FLT', g_redwinScrollGraphic);
    if (g_redwinScrollGraphic != 0) {
        RedwinPixelChunk *pixelChunk =
            (RedwinPixelChunk *)Redwin_FindChunk(g_redwinScrollGraphic, 'PIXL');
        if (pixelChunk != 0) {
            g_redwinScrollWidth = pixelChunk->width;
            g_redwinScrollStepHeight = (unsigned short)(pixelChunk->height / (unsigned short)5);
        }
    }

    g_redwinScrollBarGraphic = Redwin_LoadResource(
        DR_STR(g_redwinScrollBarName, "scrollb"), '.FLT', g_redwinScrollBarGraphic);
    g_redwinScrollBtnXGraphic = Redwin_LoadResource(
        DR_STR(g_redwinScrollBtnXName, "scrbnx"), '.FLT', g_redwinScrollBtnXGraphic);
    g_redwinScrollBtnSGraphic = Redwin_LoadResource(
        DR_STR(g_redwinScrollBtnSName, "scrbns"), '.FLT', g_redwinScrollBtnSGraphic);

    Redwin_RegisterControlClass('RECT', Redwin_RectControlProc, 0x68);
    Redwin_RegisterControlClass('BTTN', Redwin_ButtonControlProc, 0x6c);
    Redwin_RegisterControlClass('GRAB', Redwin_GrabControlProc, 0x84);
    Redwin_RegisterControlClass('SCRL', Redwin_ScrollControlProc, 0x78);
    Redwin_RegisterControlClass('TEXT', Redwin_TextControlProc, 0x16c);
    Redwin_RegisterControlClass('LIST', Redwin_ListControlProc, 0x84);
    Redwin_RegisterControlClass('SBOX', Redwin_ScrollBoxControlProc, 0x70);
    Redwin_RegisterControlClass('LBOX', Redwin_ListBoxControlProc, 0x70);

    return 0;
}
