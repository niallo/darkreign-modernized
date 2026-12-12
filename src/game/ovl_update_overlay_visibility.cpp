// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x75670..0x7585d (493 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (provisional_sub_75670).
// Semantic name: Ovl_UpdateOverlayVisibility (original symbol name unresolved).

#include "genllist_types.h"
#include "overlay_type.h"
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
extern int g_viewTeam;
// Bound in config/bindings.json as _statsEntryHead (RVA 0x1e8158);
// Ovl.c line 72 asserts 'overlays' on this list head.
Overlay *statsEntryHead = {};
extern OverlayType g_overlayTypes[];

extern const char ovl_condition_71[];
extern const char ovl_file_71[];
extern const char ovl_condition_72[];
extern const char ovl_file_72[];
extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];

void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *left, int *top, int *right, int *bottom);
int __fastcall Fog_IsRectVisible(int left, int top, int right, int bottom, int team);
void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
}

static inline void Ovl_Remove(Overlay *overlay) {
    if (!overlay) {
        DR_ASSERT_AT(71, ovl_file_71, ovl_condition_71, "overlay");
    }
    if (!statsEntryHead) {
        DR_ASSERT_AT(72, ovl_file_72, ovl_condition_72, "overlays");
    }
    Mapgrid_UnlinkOverlay(overlay);
    int typeIndex = overlay->typeIndex;
    if (typeIndex >= 0) {
        --g_overlayTypes[typeIndex].unknown168[4];
    }
    SortDisplay_RemoveAndFree(overlay->display);
    if (overlay->secondaryDisplay) {
        SortDisplay_RemoveAndFree(overlay->secondaryDisplay);
    }
    if (overlay->next) {
        overlay->next->previous = overlay->previous;
    }
    if (overlay->previous) {
        overlay->previous->next = overlay->next;
    } else {
        statsEntryHead = statsEntryHead->next;
    }
    Game_FreeSlot(&overlay);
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

static inline int Ovl_IsVisible(Overlay *overlay) {
    int left, top, right, bottom;
    SortDisplay_GetBounds(overlay->display, &left, &top, &right, &bottom);
    return Fog_IsRectVisible(left, top, right, bottom, g_viewTeam);
}

extern "C" void __fastcall Ovl_UpdateOverlayVisibility(Overlay *overlay) {
    if (Ovl_IsVisible(overlay)) {
        if (overlay->markedForRemoval) {
            Ovl_Remove(overlay);
            return;
        }
        overlay->hiddenByFog = 0;
    } else {
        overlay->hiddenByFog = 1;
    }
    if (!overlay->hiddenByFog) {
        SortDisplay_Show(overlay->display);
        Ovl_ApplyFrame(overlay, overlay->frame);
        if (overlay->secondaryDisplay) {
            SortDisplay_Show(overlay->secondaryDisplay);
            Ovl_ApplyFrame(overlay, overlay->frame);
        }
    }
}
