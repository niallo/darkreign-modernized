// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x755a0..0x75663 (195 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (provisional_sub_755a0).
// Semantic name: Ovl_ShowDisplay (original symbol name unresolved).

#include "retail_strings.h"
#include "sortdisp.h"

struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
    SortDisplayElement *secondaryDisplay;
    unsigned unknown0c[16];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[32];
#endif
    int typeIndex;
    unsigned unknown50[5];
    int frame;
    unsigned unknown68[6];
    unsigned char hiddenByFog;
    unsigned char markedForRemoval;
    unsigned short unknown82;
    Overlay *next;
    Overlay *previous;
    Overlay *cellNext;
};

extern "C" {
extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
}

static inline void Ovl_ApplyFrame(Overlay *ovl, int frame) {
    if (!ovl) {
        DR_ASSERT_AT(462, ovl_file_462, ovl_condition_462, "ovl");
    }
    if (!ovl->display) {
        DR_ASSERT_AT(463, ovl_file_463, ovl_condition_463, "ovl->display");
    }
    if (!ovl->markedForRemoval && !ovl->hiddenByFog) {
        SortDisplay_SetFrame(ovl->display, (unsigned)frame);
    }
}

extern "C" void __fastcall Ovl_ShowDisplay(Overlay *overlay) {
    SortDisplay_Show(overlay->display);
    Ovl_ApplyFrame(overlay, overlay->frame);
    if (overlay->secondaryDisplay) {
        SortDisplay_Show(overlay->secondaryDisplay);
        Ovl_ApplyFrame(overlay, overlay->frame);
    }
}
