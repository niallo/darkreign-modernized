#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0xcc540..0xcc751 (529 bytes)
// Queue provenance: @f_cc540@4 (Build.c).
// Semantic name: Build_CancelProduction.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

struct ProductionUnitType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[440];
#else
    unsigned char unknown00[0x1a8];
#endif
    unsigned short cost;
};

extern "C" {
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];

extern const char *g_reportFile;
extern int g_reportLine;
extern int g_viewTeam;
extern TeamData g_teamData[9];

void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int amount);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relation);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Report(int level, const char *fmt, ...);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
}

static inline void Build_SetOverlaysPaletteMode(Building *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(b->secondaryOverlay, mode, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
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
            Build_SetOverlaysPaletteMode(b, 1, 10);
            break;
        default:
            Build_SetOverlaysPaletteMode(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetOverlaysPaletteMode(b, 0, g_teamData[b->team].palette);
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

static inline void Build_SetStateInline(Building *b, int order) {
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
    Build_RefreshOverlayPaletteInline(b);
}

extern "C" void __fastcall Build_CancelProduction(Building *b) {
    if (b->state == 6) {
        const ProductionUnitType *unitType = (const ProductionUnitType *)(dr_iptr)b->unknown40;
        provisional_Team_c_routine_at_0x1ca0(b->team, (int)unitType->cost - b->pendingCost);
        b->timerTotal = 0;
        b->pendingCost = 0;
        Build_SetStateInline(b, 0);
        b->unknown110 = 0;
    }
}
