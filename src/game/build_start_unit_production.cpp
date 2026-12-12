// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc55a0, 0xc587d) (733 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Build.c
//   - Game_Assert line 1754 ("b"), line 1755 ("ut"): entry argument checks
//   - Game_Assert line 518 ("b"): inline building-state getter
//   - Game_Assert line 788 ("b") and Game_Report line 833 ("Unknown building order"):
//     inline building-order setter
//   - Game_Assert line 6453 ("b"): inline visual/palette refresh (matches 0xcd510)
//   - Game_Assert line 861 ("b"): inline production timer setter
// Queue provenance: @sub_c55a0@8. Semantic name: Build_StartUnitProduction.

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"
#include "unit_type.h"

struct BuildingProductionView {
    BuildingType *type;
    Overlay *overlays04[3];
    unsigned char unknown10[0x04];
    Overlay *statusOverlay;
    UnitId attached[5];
    UnitType *producingUnitType;
    unsigned char unknown44[0x0c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[4];
#endif
    int team;
    int state;
    int timerRemaining;
    int timerTotal;
    unsigned char unknown60[0x04];
    int pendingCost;
    unsigned char unknown68[0xa4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_3[8];
#endif
    int statusOverride;
};

extern "C" {

extern int g_viewTeam;
extern unsigned char g_apEnabledFlag;

// Externally bound retail .data strings:
//   0x1faf38: "b" (proposed: _g_buildStartProdBAssertCond)
//   0x1faf3c: "D:\\Dev\\Projects\\DarkReign\\Build.c" (proposed: _g_buildStartProdBAssertFile)
//   0x1faf60: "ut" (proposed: _g_buildStartProdUtAssertCond)
//   0x1faf64: "D:\\Dev\\Projects\\DarkReign\\Build.c" (proposed: _g_buildStartProdUtAssertFile)
//   0x1faa30: "b" (_g_buildGetStateAssertCond)
//   0x1faa34: "D:\\Dev\\Projects\\DarkReign\\Build.c" (_g_buildGetStateAssertFile)
//   0x1fab3c: "b" (_g_buildSetOrderAssertCond)
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c" (_g_buildSetOrderAssertFile)
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c" (_g_buildUnknownOrderFile)
//   0x1fab88: "Unknown building order" (_g_buildUnknownOrderMsg)
//   0x1fba48: "b" (_g_buildRefreshAssertCond)
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c" (_g_buildRefreshAssertFile)
//   0x1faba0: "b" (_g_buildSetTimerAssertCond)
//   0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c" (_g_buildSetTimerAssertFile)
extern const char g_buildStartProdBAssertCond[];
extern const char retail_source_path_001faf3c[];
extern const char g_buildStartProdUtAssertCond[];
extern const char retail_source_path_001faf64[];
extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Building_CanProduceUnitType(
    unsigned short buildingPrereqId,
    unsigned short unitPrereqId,
    int team);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Ap_AddBuildingReferences(BuildingProductionView *b, UnitType *ut);

static inline void refreshBuildingOverlays(
    BuildingProductionView *b,
    unsigned mode,
    unsigned palette) {
    Ovl_SetPaletteMode(b->overlays04[0], mode, palette);
    Ovl_SetPaletteMode(b->overlays04[1], mode, palette);
    if (b->overlays04[2]) {
        Ovl_SetPaletteMode(b->overlays04[2], mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

static inline void refreshBuildingVisuals(BuildingProductionView *b) {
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
            refreshBuildingOverlays(b, 1, 10);
            break;
        default:
            refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        refreshBuildingOverlays(b, 0, g_teamData[b->team].palette);
    }

    UnitId *attached = b->attached;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *extraUnit = UnitId_GetUnit(&b->attached[4]);
    if (extraUnit) {
        Unit_RefreshMotion(extraUnit);
    }
}

static inline int getBuildingState(BuildingProductionView *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }
    return b->state;
}

static inline void setBuildingOrder(BuildingProductionView *b, int order) {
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
            Build_UpdateStatusOverlay(reinterpret_cast<Building *>(b));
        }
        Build_CancelBuildingOrders(reinterpret_cast<Building *>(b));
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
    Build_UpdateStatusOverlay(reinterpret_cast<Building *>(b));
    refreshBuildingVisuals(b);
}

static inline void setBuildingTimer(BuildingProductionView *b, int duration) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->timerTotal = duration;
    b->timerRemaining = duration;
}

int __fastcall Build_StartUnitProduction(BuildingProductionView *b, UnitType *ut) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            1754,
            retail_source_path_001faf3c,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildStartProdBAssertCond,
            "b");
    }
    if (!ut) {
        DR_ASSERT_FILE_AT(
            1755,
            retail_source_path_001faf64,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildStartProdUtAssertCond,
            "ut");
    }

    BuildingType *bt = b->type;
    if (getBuildingState(b) == 0 &&
        Building_CanProduceUnitType(bt->prereqId, ut->prereqId, b->team)) {
        int cost = *reinterpret_cast<const unsigned short *>(ut->unknown1a0 + (0x1a8 - 0x1a0));
        int buildTime = *reinterpret_cast<const unsigned short *>(ut->unknown1a0 + (0x1aa - 0x1a0));
        if (g_teamData[b->team].funds >= cost) {
            b->pendingCost = cost;
            b->producingUnitType = ut;
            setBuildingOrder(b, 6);
            setBuildingTimer(b, buildTime << 16);

            if (g_apEnabledFlag) {
                Ap_AddBuildingReferences(b, ut);
            }

            return 1;
        }
    }

    return 0;
}

}  // extern "C"
