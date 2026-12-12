// Clean-room preservation reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xcaac0, 0xcadb2) (754 bytes), queue symbol: @sub_caac0@4
// Source unit: Build.c (Game_Assert lines 518, 788, 861, 6453; Game_Report line 833)
// Shared Building/BuildingType fields use include/building_full.h.
// Pinned VC4.2 arithmetic preserves retail 32-bit signed multiply behavior.
// Semantic symbol: Build_StartUpgrade (@Build_StartUpgrade@4)
//
// Starts an upgrade on a building if eligible: validates the building pointer,
// upgrade target type, prerequisite enablement/availability, team funds, and
// idle state; resets upgrade progress, transitions building state to 7
// (upgrading), refreshes overlays/palette/attached units/animation/settings,
// and initializes upgrade duration and remaining cost from the upgrade type.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

#include "building_full.h"

extern "C" {

extern int g_viewTeam;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;

// Retail .data strings in Build.c (externally bound):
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
unsigned char __fastcall Prereq_IsEnabled(unsigned short prereqId, int team);
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team);
void __fastcall Build_UpdateStatusOverlay(Building *b);
void __fastcall Build_CancelBuildingOrders(Building *b);
void __fastcall Build_SetOverlayPalette(Building *b, unsigned mode, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
int __fastcall Build_UpdateAnimation(Building *b, int animType, int mode);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);

static inline int Build_IsUpgradeAvailable(Building *b) {
    int ok;
    if (b && b->type->upgradeType &&
        Prereq_IsEnabled(b->type->upgradeType->prereqId, b->team)) {
        ok = (Prereq_IsAvailable(b->type->upgradeType->prereqId, b->team) != 0);
    } else {
        ok = 0;
    }
    return ok;
}

static inline int Build_GetState(Building *b) {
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

static inline int Build_CanUpgrade(Building *b) {
    if (!b || !b->type->upgradeType) {
        return 1;
    }
    if (!Build_IsUpgradeAvailable(b)) {
        return 4;
    }
    if (b->type->upgradeType->cost > g_teamData[b->team].funds) {
        return 3;
    }
    if (Build_GetState(b) != 0) {
        return 2;
    }
    return 0;
}

static inline void Build_RefreshPaletteAndUnits(Building *b) {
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

    UnitId *attached = b->attachedUnits;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) {
            Unit_RefreshMotion(unit);
        }
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) {
        Unit_RefreshMotion(unit);
    }
}

static inline void Build_UpdateOverlaySettingInline(Building *b) {
    int maxHealth = b->type->maxHealth;
    int health = b->health;
    int healthLevel;

    if (maxHealth > 0 && (maxHealth * g_healthLevelMedium) / 100 >= health) {
        healthLevel = ((maxHealth * g_healthLevelLow) / 100 >= health) ? 2 : 1;
    } else {
        healthLevel = 0;
    }

    int state = b->state;
    int setting;
    if (state == 2 || state == 12) {
        setting = 0;
    } else if (state == 7 || state == 13) {
        setting = 3;
    } else if (healthLevel == 2) {
        setting = 2;
    } else {
        setting = (state != 3) ? 1 : 0;
    }

    Ovl_SetSetting(b->primaryOverlay, setting);
    Ovl_SetSetting(b->secondaryOverlay, setting);
    if (b->extraOverlay) {
        Ovl_SetSetting(b->extraOverlay, setting);
    }
}

static inline void Build_SetState(Building *b, int newState) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            788,
            g_buildSetOrderAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetOrderAssertCond,
            "b");
    }

    switch (newState) {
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

    b->state = newState;
    Build_UpdateStatusOverlay(b);
    Build_RefreshPaletteAndUnits(b);
    Build_UpdateAnimation(b, 3, 1);
    Build_UpdateOverlaySettingInline(b);
}

static inline void Build_SetUpgradeTime(Building *b, int upgradeTime) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b");
    }
    b->timerTotal = upgradeTime;
    b->timerRemaining = upgradeTime;
}

void __fastcall Build_StartUpgrade(Building *b) {
    if (Build_CanUpgrade(b) == 0) {
        b->upgradePaid = 0;
        Build_SetState(b, 7);
        Build_SetUpgradeTime(b, b->type->upgradeType->buildTime);
        b->pendingCost = b->type->upgradeType->cost;
    }
}

}  // extern "C"
