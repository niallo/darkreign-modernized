// GOG 2.1.0.46 DKREIGN.EXE RVA 0xcdd20, 316 retail bytes ([0xcdd20, 0xcde5c)).
// Source unit: Build.c (Game_Assert at line 6453).
// Queue provisional symbol: provisional_sub_cdd20.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall provisional_sub_a0e40(SquadMember *unit);

extern const char g_buildRefreshAssertCond[];  // RVA 0x1fba48 ("b")
extern const char g_buildRefreshAssertFile[];  // RVA 0x1fba4c ("D:\\Dev\\Projects\\DarkReign\\Build.c")

}  // extern "C"

static inline void Build_SetAllOverlayPalettes(Building *building, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(building->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(building->secondaryOverlay, mode, palette);
    if (building->animOverlay) {
        Ovl_SetPaletteMode(building->animOverlay, mode, palette);
    }
    if (building->statusOverlay) {
        Ovl_SetPaletteMode(building->statusOverlay, mode, palette);
    }
}

extern "C" void __fastcall Build_RefreshOverlaysAndTurrets(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6453,
            g_buildRefreshAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildRefreshAssertCond,
            "b");
    }

    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        switch (b->state) {
        case 9:
        case 10:
            Build_SetAllOverlayPalettes(b, 1, 10);
            break;
        default:
            Build_SetAllOverlayPalettes(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetAllOverlayPalettes(b, 0, g_teamData[b->team].palette);
    }

    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[slot]);
        if (unit) {
            provisional_sub_a0e40(unit);
        }
    }
}
