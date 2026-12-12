// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc3de0, 0xc3fb0) (464 bytes), queue symbol: provisional_sub_c3de0
// Source unit: Build.c (Game_Assert at lines 788, 6453; Game_Report at line 833)
// Semantic symbol: Build_SetOrder (@Build_SetOrder@8)

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

extern "C" {

extern TeamData g_teamData[9]; // RVA 0x3611a0 (palette at +0x114 -> 0x3612b4)

// Externally bound retail .data string symbols (Build.c):
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
//   0x1fba48: "b"
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int rel);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

static inline void Build_SetAllOverlayPalettes(Building *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(b->secondaryOverlay, mode, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

void __fastcall Build_SetOrder(Building *b, int order) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            788,
            g_buildSetOrderAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetOrderAssertCond,
            "b");
    }

    switch (order) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (b->statusOverride) {
            b->statusOverride = 0;
            Build_UpdateStatusOverlay(b);
        }
        Build_CancelBuildingOrders(b);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        g_reportFile = DR_STR(g_buildUnknownOrderFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 833;
        Game_Report(1, DR_STR(g_buildUnknownOrderMsg, "Unknown building order"));
        break;
    }

    b->state = order;
    Build_UpdateStatusOverlay(b);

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
            Ovl_SetPaletteMode(b->primaryOverlay, 1, 10);
            Ovl_SetPaletteMode(b->secondaryOverlay, 1, 10);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 1, 10);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 1, 10);
            }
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
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

} // extern "C"
