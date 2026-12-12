// GOG 2.1.0.46 DKREIGN.EXE RVA [0x75d20, 0x75d7a) (90 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (lines 462-463).
// Queue provenance: provisional_sub_75d20.
// Semantic name: Ovl_SetFrame (original symbol name unresolved).

#include "retail_strings.h"
#include "sortdisp.h"

struct Overlay {
    unsigned flags;                      // +0x00
    SortDisplayElement *display;         // +0x04
    unsigned char pad08[0x78];           // +0x08 .. +0x7f
    unsigned char hiddenByFog;           // +0x80
    unsigned char paused;                // +0x81
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char ovl_condition_462[];   // RVA 0x1e8278 ("ovl")
extern const char ovl_file_462[];        // RVA 0x1e827c ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")
extern const char ovl_condition_463[];   // RVA 0x1e829c ("ovl->display")
extern const char ovl_file_463[];        // RVA 0x1e82ac ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")

void __fastcall Ovl_SetFrame(Overlay *ovl, unsigned frame)
{
    if (!ovl) {
        Game_Assert(462,
                    DR_STR(ovl_file_462, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                    DR_STR(ovl_condition_462, "ovl"));
    }
    if (!ovl->display) {
        Game_Assert(463,
                    DR_STR(ovl_file_463, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                    DR_STR(ovl_condition_463, "ovl->display"));
    }
    if (!ovl->paused && !ovl->hiddenByFog) {
        SortDisplay_SetFrame(ovl->display, frame);
    }
}
}
