// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc7950, 0xc7d7e) (1070 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Build.c
//   - Inlined Build_SetOrder: Game_Assert line 788 (0x1fab40 / 0x1fab3c "b"),
//     Game_Report line 833 (0x1fab64 / 0x1fab88 "Unknown building order").
//   - Inlined Build_RefreshOverlaysAndAttached (0xcd510): Game_Assert line 6453
//     (0x1fba4c / 0x1fba48 "b").
// Queue provenance: sub_c7950.
// Proposed semantic name: Build_ProcessUnitConstruction.
// Caller: Build.c per-tick building update dispatch at RVA 0xc8593 (ECX = building).

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

struct BuildOverlay;
struct BuildInstance;

struct BuildRef {
    BuildInstance *building;
    int id;
};

struct BuildDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[620]; // arm64: assocOffsetX/Y at 620 (building_full.h)
#else
    unsigned char unknown00[0x22c];
#endif
    int spawnOffsetX : 4;
    int spawnOffsetY : 4;
};

struct BuildUnitType {
    unsigned char unknown00[0xf4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_244_0[16];
#endif
    int moveLevel;
    unsigned char unknownf8[0x190 - 0xf8];
    int completeMessage;
    unsigned char unknown194[0x1a8 - 0x194];
    unsigned short cost;
    unsigned char unknown1aa[0xce4 - 0x1aa];
    unsigned int flags;
};

struct BuildUnit {
    BuildUnitType *type;
    unsigned char unknown04[0x2d0 - 0x04];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_0[80];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_1[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_4[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_5[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_720_8[8];
#endif
    BuildRef homeBuilding;
};

struct BuildInstance {
    BuildDefinition *definition;
    BuildOverlay *groundOverlay;
    BuildOverlay *baseOverlay;
    BuildOverlay *animOverlay;
    unsigned char unknown10[0x04];
    BuildOverlay *statusOverlay;
    UnitId attached[5];
    BuildUnitType *buildUnitType;
    unsigned char unknown44[0x0c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[4];
#endif
    int team;
    int state;
    int buildTotalTime;
    int buildTimeRemaining;
    unsigned char unknown60[0x04];
    int buildCostRemaining;
    unsigned char unknown68[0x08];
    int tileX;
    int tileY;
    int rallyX;
    int rallyY;
    unsigned char unknown80[0x10c - 0x80];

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
    unsigned char buildPaused;
};

extern "C" {

extern int g_viewTeam;
extern unsigned char g_apEnabledFlag;
extern void *g_msgUnitComplete;
extern void *g_msgVehicleComplete;

extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relation);
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);
void __fastcall Ai_SpendBuildingCredits(int team, BuildInstance *building, int credits);
int __fastcall UnitInit_CanPlaceAtTile(BuildUnitType *unitType, int x, int y);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
void __fastcall Unit_TryLocalPath(SquadMember *unit, int mode);
BuildUnit *__fastcall provisional_Unitinit_c_routine_at_0x730c0(BuildUnitType *unitType, int team, int id, int x, int y);
void __fastcall provisional_sub_64070(BuildRef *ref, BuildInstance *building);
int __fastcall provisional_sub_6d5f0(BuildUnit *unit, int x, int y, int *outX, int *outY, int radius);
void __fastcall Unit_MoveTo(BuildUnit *unit, int x, int y);
void __fastcall Ai_NotifyUnitBuilt(BuildUnit *unit);
void __fastcall Ap_RemoveBuildingReferences(BuildInstance *building, BuildUnitType *unitType);
void __fastcall Build_UpdateStatusOverlay(BuildInstance *building);
void __fastcall Build_CancelBuildingOrders(BuildInstance *building);
void __fastcall Ovl_SetPaletteMode(BuildOverlay *overlay, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Effect_PlayAt(void *message, int x, int y);
int __fastcall Ap_BuildingRate(BuildInstance *building);
int __fastcall buildingRate(BuildInstance *building);

}  // extern "C"

static __inline void Build_SetOverlayPalette(BuildInstance *b, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(b->groundOverlay, mode, palette);
    Ovl_SetPaletteMode(b->baseOverlay, mode, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

static __inline void Build_RefreshOverlaysAndAttached(BuildInstance *b) {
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
            Build_SetOverlayPalette(b, 1, 10);
            break;
        default:
            Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_SetOverlayPalette(b, 0, g_teamData[b->team].palette);
    }

    UnitId *attached = b->attached;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attached[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static __inline void Build_SetOrder(BuildInstance *b, int order) {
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
    Build_RefreshOverlaysAndAttached(b);
}

extern "C" int __fastcall Build_ProcessUnitConstruction(BuildInstance *b) {
    if (b->buildTimeRemaining <= 0) {
        if (b->buildCostRemaining > 0) {
            if (g_teamData[b->team].funds < b->buildCostRemaining) {
                return 0;
            }
            provisional_Team_c_routine_at_0x1ca0(b->team, -b->buildCostRemaining);
            Ai_SpendBuildingCredits(b->team, b, b->buildCostRemaining);
            b->buildCostRemaining = 0;
        }

        int spawnX = b->definition->spawnOffsetX + b->tileX;
        int spawnY = b->definition->spawnOffsetY + b->tileY;
        if (!UnitInit_CanPlaceAtTile(b->buildUnitType, spawnX, spawnY)) {
            SquadMember *blocker = Unit_AtTile(b->buildUnitType->moveLevel, spawnX, spawnY);
            if (blocker) {
                Unit_TryLocalPath(blocker, 0);
            }
            return 0;
        }

        BuildUnit *unit = provisional_Unitinit_c_routine_at_0x730c0(b->buildUnitType, b->team, -1, spawnX, spawnY);
        if (unit) {
            provisional_sub_64070(&unit->homeBuilding, b);

            int destX;
            int destY;
            if (provisional_sub_6d5f0(unit, b->rallyX, b->rallyY, &destX, &destY, 30)) {
                Unit_MoveTo(unit, destX, destY);
            }

            Ai_NotifyUnitBuilt(unit);

            if (g_apEnabledFlag) {
                Ap_RemoveBuildingReferences(b, b->buildUnitType);
            }

            Build_SetOrder(b, 0);

            if (b->team == g_viewTeam) {
                void *msg = (unit->type->flags & 0x400) ? g_msgUnitComplete : g_msgVehicleComplete;
                if (msg) {
                    Effect_PlayAt(msg, spawnX, spawnY);
                }
            }

            return 1;
        }
        return 0;
    }

    if (b->buildPaused) {
        return 0;
    }

    int rate = g_apEnabledFlag ? Ap_BuildingRate(b) : buildingRate(b);
    int maxStep = (rate << 16) / 100;
    int step = b->buildTimeRemaining;
    if (step >= maxStep) {
        step = maxStep;
    }

    int ticks = b->buildTotalTime / step;
    if (b->buildCostRemaining > 0 && ticks > 0) {
        int charge = b->buildUnitType->cost / ticks;
        if (charge >= b->buildCostRemaining) {
            charge = b->buildCostRemaining;
        }
        if (g_teamData[b->team].funds < charge) {
            return 0;
        }
        provisional_Team_c_routine_at_0x1ca0(b->team, -charge);
        Ai_SpendBuildingCredits(b->team, b, charge);
        b->buildCostRemaining -= charge;
    }

    b->buildTimeRemaining -= step;
    return 0;
}
