// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc6e00, 0xc704e) (590 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Build.c
//   - Game_Assert line 518 ("b"): inline building-state getter
//   - Game_Assert line 788 ("b") and Game_Report line 833 ("Unknown building order"):
//     inline building-order setter
//   - Game_Assert line 6453 ("b"): inline visual/palette refresh (matches 0xcd510)
//   - Game_Assert line 861 ("b"): inline pack-timer setter
// Queue provenance: sub_c6e00. Semantic name: Build_StartPack.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

struct Overlay;
struct UnitType;

struct BuildingPackDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[408];   // BuildingType::packTime on LP64
#else
    unsigned char unknown00[0x15c];
#endif
    int packTime;                   // i386 +0x15c, LP64 +408
    int unpackTime;                 // i386 +0x160, LP64 +412
    UnitType *transportType;        // i386 +0x164, LP64 +416
};

struct BuildingPackView {
    BuildingPackDefinition *definition;
    Overlay *overlays04[3];
    unsigned char unknown10[0x04];
    Overlay *statusOverlay;
    UnitId attached[5];
    unsigned char unknown40[0x10];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[8];
#endif
    int team;
    int state;
    int timerRemaining;
    int timerTotal;
    unsigned char unknown60[0xac];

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

// Externally bound retail .data strings (proposed bindings beyond config/bindings.json):
//   0x1faa30: "b"
//   0x1faa34: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab3c: "b"
//   0x1fab40: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab64: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fab88: "Unknown building order"
//   0x1fba48: "b"
//   0x1fba4c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1faba0: "b"
//   0x1faba4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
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
void __fastcall Build_UpdateStatusOverlay(BuildingPackView *b);
void __fastcall Build_CancelBuildingOrders(BuildingPackView *b);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

static inline void refreshBuildingOverlays(BuildingPackView *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->overlays04[0], mode, palette);
    Ovl_SetPaletteMode(b->overlays04[1], mode, palette);
    if (b->overlays04[2]) {
        Ovl_SetPaletteMode(b->overlays04[2], mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

static inline void refreshBuildingVisuals(BuildingPackView *b) {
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

static inline int getBuildingState(BuildingPackView *b) {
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

static inline void setBuildingOrder(BuildingPackView *b, int order) {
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
    refreshBuildingVisuals(b);
}

static inline void setBuildingTimer(BuildingPackView *b, int duration) {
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

void __fastcall Build_StartPack(BuildingPackView *b) {
    if (getBuildingState(b) == 0 && b->definition->transportType) {
        setBuildingOrder(b, 4);
        setBuildingTimer(b, b->definition->packTime);
    }
}

}  // extern "C"
