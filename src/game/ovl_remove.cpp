// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x74f30, 0x75014) (228 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (asserts at lines 71 and 72).
// Queue symbol: @Ovl_Remove@4.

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

extern "C" void __fastcall Ovl_Remove(Overlay *overlay) {
    if (overlay->hiddenByFog) {
        overlay->markedForRemoval = 1;
        return;
    }
    Ovl_Delete(overlay);
}
