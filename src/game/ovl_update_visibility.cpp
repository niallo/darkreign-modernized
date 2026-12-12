// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x75860..0x75b18 (696 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (provisional_sub_75860).
// Semantic name: Ovl_UpdateVisibility (original symbol name unresolved).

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

struct MiniBuilding {
    MiniBuilding *prev;
    MiniBuilding *next;
    MiniBuilding *gridPrev;
    MiniBuilding *cellNext;
};

struct MapgridCell {
    unsigned char unknown00[216];
    MiniBuilding *miniBuildings;
    Overlay *overlays;
    unsigned char unknown98[4096 - 232];
};

extern "C" {
extern int g_mapgridHeight;
extern int g_mapgridWidth;
extern MapgridCell **g_mapgridRows;
extern int g_viewTeam;
// Bound in config/bindings.json as _statsEntryHead (RVA 0x1e8158);
// Ovl.c line 72 asserts 'overlays' on this list head.
extern Overlay *statsEntryHead;
extern OverlayType g_overlayTypes[];

extern const char ovl_condition_71[];
extern const char ovl_file_71[];
extern const char ovl_condition_72[];
extern const char ovl_file_72[];
extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];

int __fastcall Mapgrid_NextChangedCell(int *outX, int *outY, int team);
void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *left, int *top, int *right, int *bottom);
int __fastcall Fog_IsRectVisible(int left, int top, int right, int bottom, int team);
void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
void __fastcall Build_UpdateMiniBuildingVisibility(MiniBuilding *miniBuilding);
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

extern "C" void __fastcall Ovl_UpdateVisibility() {
    int count = (g_mapgridHeight * g_mapgridWidth) / 8;
    if (count <= 1) {
        count = 1;
    }
    while (count > 0) {
        int x, y;
        if (!Mapgrid_NextChangedCell(&x, &y, g_viewTeam)) {
            break;
        }
        MapgridCell *row = g_mapgridRows[y];
        Overlay *overlay = row[x].overlays;
        while (overlay) {
            Overlay *next = overlay->cellNext;
            int left, top, right, bottom;
            SortDisplay_GetBounds(overlay->display, &left, &top, &right, &bottom);
            if (Fog_IsRectVisible(left, top, right, bottom, g_viewTeam)) {
                if (overlay->markedForRemoval) {
                    Ovl_Remove(overlay);
                    overlay = next;
                    continue;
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
            overlay = next;
        }
        row = g_mapgridRows[y];
        MiniBuilding *miniBuilding = row[x].miniBuildings;
        while (miniBuilding) {
            MiniBuilding *next = miniBuilding->cellNext;
            Build_UpdateMiniBuildingVisibility(miniBuilding);
            miniBuilding = next;
        }
        --count;
    }
}
