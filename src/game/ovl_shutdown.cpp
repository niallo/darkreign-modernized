// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x75110, 0x75252) (322 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (inlined Ovl_Delete asserts at lines 71 and 72).
// Queue symbol: @Ovl_Shutdown@0.

#include <string.h>
#include "overlay.h"
#include "retail_strings.h"

extern "C" {
extern const char ovl_condition_71[];
extern const char ovl_file_71[];
extern const char ovl_condition_72[];
extern const char ovl_file_72[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
void __fastcall Game_FreeSlot(void *slot);
}

static inline void Ovl_Delete(Overlay *overlay) {
    if (!overlay) {
        DR_ASSERT_AT(71, ovl_file_71, ovl_condition_71, "overlay");
    }
    if (!statsEntryHead) {
        DR_ASSERT_AT(72, ovl_file_72, ovl_condition_72, "overlays");
    }
    Mapgrid_UnlinkOverlay(overlay);
    if (overlay->typeIndex >= 0) {
        --g_overlayTypes[overlay->typeIndex].liveCount;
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

extern "C" void __fastcall Ovl_Shutdown(void) {
    int index;
    OverlayType *type;

    while (statsEntryHead) {
        Ovl_Delete(statsEntryHead);
    }

    for (index = 0; index < g_overlayTypeCount; ++index) {
        type = &g_overlayTypes[index];
        GraphBitmap *bitmap = &type->bitmap;
        if (bitmap->pixels) {
            Graph_FreeBitmap(bitmap);
        }
        HealthExplosions_Clear(&type->explosions);
    }

    g_overlayTypeCount = 0;
    memset(g_overlayCraterBySize, 0, sizeof(OverlayType *) * 150);
}
