// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xcd670, 0xcd9b1) (833 bytes), queue symbol: @Build_DisablePower@4
// Source unit: Build.c (Game_Assert at lines 6525, 6526, 6453, 788; Game_Report at line 833)
// Semantic symbol: Build_DisablePower (@Build_DisablePower@4)

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

extern "C" {

extern TeamData g_teamData[9]; // RVA 0x3611a0 (palette at +0x114 -> 0x3612b4)

// Externally bound retail .data string symbols (Build.c):
//   0x1fbab4: "b"
//   0x1fbab8: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fbadc: "b->order == BLD_NONE"
//   0x1fbaf4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fba48: "b"
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
extern const char g_buildDisablePowerAssertCond[];
extern const char retail_source_path_001fbab8[];
extern const char g_buildDisablePowerOrderAssertCond[];
extern const char retail_source_path_001fbaf4[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int rel);
void __fastcall provisional_sub_11180(int team, int delta);
void __fastcall Fog_RemoveBuildingCoverage(Building *b);
void __fastcall Fog_AddBuildingCoverage(Building *b);
void __fastcall UpdateBuilding(Building *b, int delta);
void __fastcall Prereq_RemoveUnit(unsigned short prereqId, int team);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

static inline void Build_ApplyPowerOverlayPalette(Building *b) {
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
            Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
    }
}

static inline void Build_SetState(Building *b, int order) {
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
    Build_RefreshOverlayPalette(b);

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

static inline void Build_RefreshPowerOverlayPalette(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6453,
            g_buildRefreshAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildRefreshAssertCond,
            "b");
    }

    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4) &&
        b->state >= 9 && b->state <= 10) {
        Ovl_SetPaletteMode(b->primaryOverlay, 1, 10);
        Ovl_SetPaletteMode(b->secondaryOverlay, 1, 10);
        if (b->animOverlay) {
            Ovl_SetPaletteMode(b->animOverlay, 1, 10);
        }
        if (b->statusOverlay) {
            Ovl_SetPaletteMode(b->statusOverlay, 1, 10);
        }
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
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

void __fastcall Build_DisablePower(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6525,
            retail_source_path_001fbab8,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildDisablePowerAssertCond,
            "b");
    }
    if (b->state != 0) {
        DR_ASSERT_FILE_AT(
            6526,
            retail_source_path_001fbaf4,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildDisablePowerOrderAssertCond,
            "b->order == BLD_NONE");
    }

    BuildingType *type = b->type;
    UpdateBuilding(b, -1);
    Prereq_RemoveUnit(type->prereqId, b->team);
    if (type->flags & 0x800) {
        provisional_sub_11180(b->team, -1);
    }

    if (b->type->flags & 0x1000) {
        int range = b->type->width / 2;
        if (range <= 3) {
            range = 3;
        }
        b->visionRange = (unsigned char)range;
        Fog_RemoveBuildingCoverage(b);
        Fog_AddBuildingCoverage(b);
    }

    b->flags |= 2;
    Build_ApplyPowerOverlayPalette(b);

    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[slot]);
        if (unit) {
            provisional_sub_a0e40(unit);
        }
    }

    Build_SetState(b, 9);
    Build_RefreshPowerOverlayPalette(b);
}

} // extern "C"
