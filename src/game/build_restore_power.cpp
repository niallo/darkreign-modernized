// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcd9e0, 0xcdcf8) (792 bytes).
// Source unit: Build.c (lines 6563-6564; inlined Build_SetOrder at line 788
// and Build_RefreshOverlayPalette at line 6453).
// Existing binding reused: @Build_RestorePower@4.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"

struct SquadMember;

extern "C" {
extern const char *g_reportFile;              // RVA 0x327608
extern int g_reportLine;                      // RVA 0x32772c

extern const char g_buildActivateAssertCond[];      // RVA 0x1fbb18 ("b")
extern const char retail_source_path_001fbb1c[];      // RVA 0x1fbb1c ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern const char g_buildActivateOrderAssertCond[]; // RVA 0x1fbb40 ("b->order == BLD_NONE")
extern const char retail_source_path_001fbb58[]; // RVA 0x1fbb58 ("D:\\Dev\\Projects\\DarkReign\\Build.c")

extern const char g_buildSetOrderAssertCond[];  // RVA 0x1fab3c ("b")
extern const char g_buildSetOrderAssertFile[];  // RVA 0x1fab40 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern const char g_buildUnknownOrderFile[];    // RVA 0x1fab64 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern const char g_buildUnknownOrderMsg[];     // RVA 0x1fab88 ("Unknown building order")

extern const char g_buildRefreshAssertCond[];   // RVA 0x1fba48 ("b")
extern const char g_buildRefreshAssertFile[];   // RVA 0x1fba4c ("D:\\Dev\\Projects\\DarkReign\\Build.c")

void __fastcall Game_Assert(int line, const char *file, const char *condition);       // RVA 0x28740
void __cdecl Game_Report(int level, const char *message, ...);                        // RVA 0x61c90
void __fastcall UpdateBuilding(Building *b, int active);                              // RVA 0xc44c0
void __fastcall Prereq_AddUnit(unsigned short prereqId, int team);                    // RVA 0xc2070
void __fastcall provisional_sub_11180(int team, int delta);                            // RVA 0x11180
void __fastcall Fog_RemoveBuildingCoverage(Building *b);                              // RVA 0x1cfb0
void __fastcall Fog_AddBuildingCoverage(Building *b);                                 // RVA 0x1b6a0
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette); // RVA 0x754e0
void __fastcall Unit_RefreshMotion(SquadMember *unit);                                // RVA 0x6fc00
}

static inline void Build_SetOverlayPaletteInline(Building *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(b->secondaryOverlay, mode, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

static inline void Build_RefreshOverlayPaletteOutOfLineSet(Building *b) {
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
        Build_SetOverlayPalette(b, 1, 10);
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
    }
}

static inline void Build_RefreshOverlayPaletteInline(Building *b) {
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
            Build_SetOverlayPaletteInline(b, 1, 10);
            break;
        default:
            Build_SetOverlayPaletteInline(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetOverlayPaletteInline(b, 0, g_teamData[b->team].palette);
    }
}

static inline void Build_RefreshAttachedUnits(Building *b) {
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = (SquadMember *)UnitId_GetUnit(&b->attachedUnits[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = (SquadMember *)UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static inline void Build_SetOrderInline(Building *b, int order) {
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
    Build_RefreshOverlayPaletteOutOfLineSet(b);
    Build_RefreshAttachedUnits(b);
}

extern "C" void __fastcall Build_RestorePower(Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            6563,
            retail_source_path_001fbb1c,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildActivateAssertCond,
            "b");
    }
    if (b->state != 0) {
        DR_ASSERT_FILE_AT(
            6564,
            retail_source_path_001fbb58,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildActivateOrderAssertCond,
            "b->order == BLD_NONE");
    }

    BuildingType *bt = b->type;
    UpdateBuilding(b, 1);
    Prereq_AddUnit(bt->prereqId, b->team);
    if (bt->flags & 0x800) {
        provisional_sub_11180(b->team, 1);
    }
    if (b->type->flags & 0x1000) {
        b->visionRange = b->type->visionRange;
        Fog_RemoveBuildingCoverage(b);
        Fog_AddBuildingCoverage(b);
    }

    b->flags &= ~2u;
    Build_SetOrderInline(b, 0);
    Build_RefreshOverlayPaletteInline(b);
    Build_RefreshAttachedUnits(b);
}
