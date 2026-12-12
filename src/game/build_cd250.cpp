// LP64 override for src/build_cd250.cpp (Build_RefreshOverlayPalette).
// Uses canonical LP64 Building from building_full.h instead of 32-bit BuildOverlayPaletteView.
#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stdint.h>

extern "C" {
extern int g_viewTeam;
extern const char g_buildRefreshAssertFile[];
extern const char g_buildRefreshAssertCond[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette);
}

static inline void refreshBuildingOverlays(Building *b, unsigned state, unsigned palette) {
    if (b->primaryOverlay) Ovl_SetPaletteMode(b->primaryOverlay, state, palette);
    if (b->secondaryOverlay) Ovl_SetPaletteMode(b->secondaryOverlay, state, palette);
    if (b->animOverlay) Ovl_SetPaletteMode(b->animOverlay, state, palette);
    if (b->statusOverlay &&
        reinterpret_cast<uintptr_t>(b->statusOverlay) != ~static_cast<uintptr_t>(0) &&
        reinterpret_cast<uintptr_t>(b->statusOverlay) != 0xffffffffu) {
        Ovl_SetPaletteMode(b->statusOverlay, state, palette);
    }
}

extern "C" void __fastcall Build_RefreshOverlayPalette(Building *b) {
    if (!b)
        DR_ASSERT_FILE_AT(6453, g_buildRefreshAssertFile,
                          "D:\\Dev\\Projects\\DarkReign\\Build.c",
                          g_buildRefreshAssertCond, "b");

    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        switch (b->state) {
        case 9:
        case 10:
            refreshBuildingOverlays(b, 1, 10);
            break;
        default:
            refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
    }
}
