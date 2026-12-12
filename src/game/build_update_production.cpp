#include "dr_types.h"
// Clean-room preservation reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc7550, 0xc794f) (1023 bytes)
// Queue symbol: provisional_sub_c7550
// Source unit: D:\Dev\Projects\DarkReign\Build.c
//   - Inlined Build_GetState: Game_Assert line 518 (0x1faa34 / 0x1faa30 "b")
//   - Inlined Build_SetHealth: Game_Assert line 1146 (0x1fade8 / 0x1fade4 "b")
//
// Per-tick construction update for a building under construction:
//   - When buildTimeRemaining <= 0:
//     * If b->team == g_viewTeam, snapshots counts of buildable buildings,
//       buildable units, and upgrade-ready team buildings before completion.
//     * Calls Build_CompleteConstruction(b) and Ai_BuildingCompleted(b).
//     * If b->team == g_viewTeam, plays g_msgFacComplete at (tileX, tileY),
//       plays g_msgNewFacilAvail / g_msgNewUnitsAvail / g_msgUpgradeAvail when
//       the corresponding post-completion count increased, and plays
//       b->type->completeMessage at (tileX, tileY) if non-null.
//     * Copies b->type->visionRange into b->visionRange, refreshes fog-of-war
//       coverage (Fog_RemoveBuildingCoverage / Fog_AddBuildingCoverage), and
//       returns 1.
//   - When buildTimeRemaining > 0:
//     * Deducts per-tick construction cost (cost / buildTotalTime, capped by
//       pendingCost) from team funds and AI building credits; stalls (returns 0)
//       if team funds are insufficient.
//     * Adds per-tick construction health (maxHealth / buildTotalTime, capped by
//       pendingHealth) via Build_SetHealth and decrements pendingHealth.
//     * Decrements buildTimeRemaining and returns 0.

#include <stddef.h>

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_type.h"

namespace BuildConstructionViews {

struct BuildTeamIterator {
    unsigned storage[16];             // 0x40 bytes
};

extern "C" {

extern int g_viewTeam;                        // RVA 0x34d664
extern int g_gridBuildingTypeCount;           // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;     // RVA 0x31793c
extern void *g_msgFacComplete;                // RVA 0x3182d4
extern void *g_msgNewFacilAvail;              // RVA 0x3182d8
extern void *g_msgNewUnitsAvail;              // RVA 0x3182dc
extern void *g_msgUpgradeAvail;               // RVA 0x3182e0

// Externally bound retail .data string symbols (Build.c):
//   0x1faa30: "b"
//   0x1faa34: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fade4: "b"
//   0x1fade8: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildGetStateAssertCond[];
extern const char g_buildGetStateAssertFile[];
extern const char g_buildSetHealthAssertCond[];
extern const char g_buildSetHealthAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);
void __fastcall Fog_AddBuildingCoverage(Building *b);
void __fastcall Fog_RemoveBuildingCoverage(Building *b);
void __fastcall Gamemsg_Play(void *msg);
void __fastcall Effect_PlayAt(void *msg, int tileX, int tileY);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
UnitType *__fastcall Units_GetUnitType(int index);
int __fastcall Units_UnitTypeCount(void);
void __fastcall Ai_BuildingCompleted(Building *b);  // Unbound retail RVA 0x89710 (Ai.c:996)
void __fastcall Ai_SpendBuildingCredits(int team, Building *b, int credits);
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team);
void __fastcall Build_CompleteConstruction(Building *b);
int __fastcall Building_CanUpgrade(Building *b);

}  // extern "C"

static __inline int Build_GetStateInline(Building *b) {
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

static __inline void Build_SetHealthInline(Building *b, int newHealth) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            1146,
            g_buildSetHealthAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetHealthAssertCond,
            "b");
    }
    int maxHealth = b->type->maxHealth;
    if (maxHealth < newHealth) {
        newHealth = maxHealth;
    }
    if (newHealth < 0) {
        newHealth = 0;
    }
    b->health = newHealth;
    b->healthDirty = -1;
}

static __inline int Build_CheckUpgradeStatusInline(Building *b) {
    if (!b || !b->type->upgradeType) {
        return 1;
    }
    if (!Building_CanUpgrade(b)) {
        return 4;
    }
    if (g_teamData[b->team].funds < b->type->upgradeType->cost) {
        return 3;
    }
    return (Build_GetStateInline(b) != 0) ? 2 : 0;
}

static __inline int Build_CountAvailableBuildings(int team) {
    int count = 0;
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (Prereq_CanBuild(g_gridBuildingTypes[i].prereqId, team)) {
            ++count;
        }
    }
    return count;
}

static __inline int Build_CountAvailableUnits(int team) {
    int count = 0;
    int total = Units_UnitTypeCount();
    for (int i = 0; i < total; ++i) {
        if (Prereq_CanBuild(Units_GetUnitType(i)->prereqId, team)) {
            ++count;
        }
    }
    return count;
}

static __inline int Build_CountAvailableUpgrades(int team) {
    BuildTeamIterator iter;
    int count = 0;
    BuildTeamIterator_Start(&iter, team, 0);
    Building *cur;
    while ((cur = BuildTeamIterator_Next(&iter)) != 0) {
        if (Build_CheckUpgradeStatusInline(cur) == 0) {
            ++count;
        }
    }
    return count;
}

extern "C" int __fastcall Build_ProcessConstruction(Building *b) {
    if (b->timerTotal <= 0) {
        int beforeBuildings;
        int beforeUnits;
        int beforeUpgrades;

        if (b->team == g_viewTeam) {
            beforeBuildings = Build_CountAvailableBuildings(g_viewTeam);
            beforeUnits = Build_CountAvailableUnits(g_viewTeam);
            beforeUpgrades = Build_CountAvailableUpgrades(g_viewTeam);
        }

        Build_CompleteConstruction(b);
        Ai_BuildingCompleted(b);

        if (b->team == g_viewTeam) {
            Effect_PlayAt(g_msgFacComplete, b->tileX, b->tileY);

            if (Build_CountAvailableBuildings(g_viewTeam) > beforeBuildings) {
                Gamemsg_Play(g_msgNewFacilAvail);
            }
            if (Build_CountAvailableUnits(g_viewTeam) > beforeUnits) {
                Gamemsg_Play(g_msgNewUnitsAvail);
            }
            if (Build_CountAvailableUpgrades(g_viewTeam) > beforeUpgrades) {
                Gamemsg_Play(g_msgUpgradeAvail);
            }
            if (b->type->msgConstruct != 0) {
                Effect_PlayAt(b->type->msgConstruct, b->tileX, b->tileY);
            }
        }

        b->visionRange = b->type->visionRange;
        Fog_RemoveBuildingCoverage(b);
        Fog_AddBuildingCoverage(b);
        return 1;
    }

    if (b->pendingCost > 0 && b->timerRemaining != 0) {
        int charge = b->type->cost / b->timerRemaining;
        if (charge >= b->pendingCost) {
            charge = b->pendingCost;
        }
        if (g_teamData[b->team].funds < charge) {
            return 0;
        }
        provisional_Team_c_routine_at_0x1ca0(b->team, -charge);
        Ai_SpendBuildingCredits(b->team, b, charge);
        b->pendingCost -= charge;
    }

    if (b->pendingHealth > 0 && b->timerRemaining != 0) {
        int healthGain = b->type->maxHealth / b->timerRemaining;
        if (healthGain >= b->pendingHealth) {
            healthGain = b->pendingHealth;
        }
        Build_SetHealthInline(b, b->health + healthGain);
        b->pendingHealth -= healthGain;
    }

    b->timerTotal--;
    return 0;
}

}  // namespace BuildConstructionViews
