// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xca250, 0xca52a) (730 bytes).
// Source unit: Build.c (Game_Assert at line 518, plus inlined helpers at lines 861, 788/833, and 6453).
// Queue provenance: sub_ca250. Semantic symbol: Build_TriggerTemporalGate (@Build_TriggerTemporalGate@12).
//
// Triggers a Temporal Gate building's teleport ability targeting (tileX, tileY):
// - Validates non-null building pointer (Build.c line 518).
// - Requires building state == 0 (ready), target tile inside the map, and target tile
//   explored by the building's team (Fog_IsTileExplored).
// - Iterates the building's garrison UnitList (+0x118) and teleports each unit to
//   (tileX, tileY) via Build_TeleportUnitToTile.
// - Resets the building's recharge timer (+0x5c and +0x58) to (definition->rechargeTime << 16)
//   (inlined helper, Build.c line 861).
// - Transitions building state to 1 (recharging) via inlined Build_SetOrder(b, 1)
//   (Build.c lines 788 / 833) and updates status overlay.
// - Refreshes building overlay palettes and attached units' motion via inlined
//   Build_RefreshDisplay(b) (Build.c line 6453).
// - Plays g_msgSfxTempGate (MSG_SFXTEMPGATE) at (tileX, tileY) when the building belongs
//   to g_viewTeam.
// - Returns 1 if the garrison list is now empty, 0 otherwise.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct Overlay;

struct UnitListNode {
    void *unit;
    unsigned unitId;
};

struct UnitListIterator {
    unsigned state[16];
};

struct TemporalGateDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[432]; // LP64: teleportRange @ 432 (building_full.h)
#else
    unsigned char unknown00[0x170];
#endif
    int rechargeTime;
};

struct TemporalGateBuilding {
    TemporalGateDefinition *definition;
    Overlay *groundOverlay;
    Overlay *baseOverlay;
    Overlay *animOverlay;
    unsigned char unknown10[0x04];
    Overlay *statusOverlay;
    UnitId attached[5];
    unsigned char unknown40[0x10];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[8];
#endif
    int team;
    int state;
    int timer;
    int timerMax;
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
    unsigned char unknown110[0x08];
    UnitList garrisonList;
};

extern "C" {

extern int g_viewTeam;
extern void *g_msgSfxTempGate;

extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];
extern const char g_buildSetTimerAssertCond[];
extern const char g_buildSetTimerAssertFile[];
extern const char g_buildSetOrderAssertCond[];
extern const char g_buildSetOrderAssertFile[];
extern const char g_buildUnknownOrderFile[];
extern const char g_buildUnknownOrderMsg[];
extern const char g_buildRefreshAssertCond[];
extern const char g_buildRefreshAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
int __fastcall Fog_IsTileExplored(int tileX, int tileY, int team);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iterator, UnitList *list);
UnitListNode *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iterator);
int __fastcall Build_TeleportUnitToTile(TemporalGateBuilding *b, unsigned unitId, int tileX, int tileY);
void __fastcall Build_UpdateStatusOverlay(TemporalGateBuilding *b);
void __fastcall Build_CancelBuildingOrders(TemporalGateBuilding *b);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Effect_PlayAt(void *effect, int tileX, int tileY);

}  // extern "C"

static inline void Build_SetTimer(TemporalGateBuilding *b, int timerValue) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->timerMax = timerValue;
    b->timer = timerValue;
}

static inline void Build_SetOrder(TemporalGateBuilding *b, int order) {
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
}

static inline void Build_RefreshOverlays(TemporalGateBuilding *b, unsigned state, unsigned palette) {
    Ovl_SetPaletteMode(b->groundOverlay, state, palette);
    Ovl_SetPaletteMode(b->baseOverlay, state, palette);
    if (b->animOverlay) {
        Ovl_SetPaletteMode(b->animOverlay, state, palette);
    }
    if (b->statusOverlay) {
        Ovl_SetPaletteMode(b->statusOverlay, state, palette);
    }
}

static inline void Build_RefreshDisplay(TemporalGateBuilding *b) {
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
            Build_RefreshOverlays(b, 1, 10);
            break;
        default:
            Build_RefreshOverlays(b, 0, g_teamData[b->team].palette);
            break;
        }
    } else {
        Build_RefreshOverlays(b, 0, g_teamData[b->team].palette);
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

extern "C" int __fastcall Build_TriggerTemporalGate(TemporalGateBuilding *b, int tileX, int tileY) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }

    if (b->state == 0 &&
        Map_IsInteriorTile(tileX, tileY) &&
        Fog_IsTileExplored(tileX, tileY, b->team)) {
        UnitListIterator iterator;
        provisional_sub_6b7d0(&iterator, &b->garrisonList);
        UnitListNode *node;
        while ((node = provisional_Iterate_06b7e0(&iterator)) != 0) {
            Build_TeleportUnitToTile(b, node->unitId, tileX, tileY);
        }

        Build_SetTimer(b, b->definition->rechargeTime << 16);
        Build_SetOrder(b, 1);
        Build_RefreshDisplay(b);

        if (b->team == g_viewTeam) {
            Effect_PlayAt(g_msgSfxTempGate, tileX, tileY);
        }
    }

    return UnitList_GetCount(&b->garrisonList) == 0;
}
