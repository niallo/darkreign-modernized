// LP64 override for src/ovl_set_setting.cpp (Ovl_SetSetting & getter).
// Matches canonical LP64 Overlay layout (two 48-byte AnimIterators, typeIndex @ 120,
// frame @ 144, hiddenByFog @ 172, markedForRemoval @ 173).
#include "genllist_types.h"
#include "sortdisp.h"

struct Overlay75500 {
    unsigned unknown00;
    SortDisplayElement *display;
    SortDisplayElement *secondaryDisplay;
    unsigned unknown0c[16];
    unsigned char _dr_lp64_align_76_0[32];
    int selector;                // LP64: 120 (i386 +0x4c)
    unsigned unknown50_60[5];
    int setting;                 // LP64: 144 (i386 +0x64)
    unsigned unknown68_7c[6];
    unsigned char flag80;        // LP64: 172 (i386 +0x80)
    unsigned char flag81;        // LP64: 173 (i386 +0x81)
};

extern "C" {
extern const char ovl_condition_286[], ovl_file_286[];
extern const char ovl_condition_462[], ovl_file_462[];
extern const char ovl_condition_463[], ovl_file_463[];

void __fastcall Ovl_SetSetting(Overlay75500 *overlay, int setting)
{
    if (!overlay) Game_Assert(286, ovl_file_286, ovl_condition_286);
    int selector = overlay->selector;
    overlay->setting = setting;
    if (selector == -1) {
        if (!overlay) Game_Assert(462, ovl_file_462, ovl_condition_462);
        if (!overlay->display) Game_Assert(463, ovl_file_463, ovl_condition_463);
        if (!overlay->flag81 && !overlay->flag80)
            SortDisplay_SetFrame(overlay->display, setting);
    }
}

extern const char ovl_condition_300[], ovl_file_300[];
int __fastcall provisional_Ovl_c_routine_at_0x75580(Overlay75500 *overlay)
{
    if (!overlay) Game_Assert(300, ovl_file_300, ovl_condition_300);
    return overlay->setting;
}
}
