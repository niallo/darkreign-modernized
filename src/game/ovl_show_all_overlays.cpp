// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x75b20..0x75ca3 (387 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (provisional_sub_75b20).
// Semantic name: Ovl_ShowAllOverlays (original symbol name unresolved).

#include "genllist_types.h"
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

struct MapgridCell {
    unsigned unknown00[36];
    Overlay *overlays;
    unsigned unknown94[434];
};

extern "C" {
extern int g_mapgridHeight;
extern int g_mapgridWidth;
extern MapgridCell **g_mapgridRows;

extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];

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

extern "C" void __fastcall Ovl_ShowAllOverlays() {
    for (int y = 0; y < g_mapgridHeight; ++y) {
        for (int x = 0; x < g_mapgridWidth; ++x) {
            Overlay *overlay = g_mapgridRows[y][x].overlays;
            while (overlay) {
                Overlay *next = overlay->cellNext;
                if (overlay->typeIndex >= 0) {
                    SortDisplay_Show(overlay->display);
                    Ovl_ApplyFrame(overlay, overlay->frame);
                    if (overlay->secondaryDisplay) {
                        SortDisplay_Show(overlay->secondaryDisplay);
                        Ovl_ApplyFrame(overlay, overlay->frame);
                    }
                }
                overlay = next;
            }
        }
    }
}
