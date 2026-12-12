#pragma once
#include "aibuild_team_lp64.h"
#include <stddef.h>

// LP64 override for include/save_team_record.h (save tag 0x89).
// Aligns all LinkLists, grassfire/grid pointers, aiBuild (+240), AiSquadPlan
// pointers (+4000..+4024), and squad_grid (+6456) with canonical LP64 AiTeam.
struct SaveTeamRecord {
    unsigned char scalarPrefix[12];
    void *unitHead;                  // 16 (units.cachedCell)
    unsigned scalarUnitCount;        // 24
    void *unitCurrent;               // 32 (units.head)
    void *unitTail;                  // 40 (units.tail)
    unsigned scalarUnitFlags;        // 48
    void *squadPrimaryHead;          // 56
    unsigned scalarPrimaryCount;     // 64
    void *squadPrimaryCurrent;       // 72
    void *squadPrimaryTail;          // 80
    unsigned scalarSecondaryCount;   // 88
    void *squadSecondaryHead;        // 96
    unsigned scalarSecondaryFlags;   // 104
    void *squadSecondaryCurrent;     // 112
    void *squadSecondaryTail;        // 120
    unsigned scalarAiState;          // 128
    void *aiPlayer;                  // 136
    unsigned char pad144[152 - 144];
    void *opaqueContext;             // 152 (baseMask)
    void *opaqueHead;                // 160 (baseDistance)
    unsigned scalarContextCount;     // 168 (maxBaseDistance)
    void *opaqueCurrent;             // 176 (coverage)
    void *opaqueTail;                // 184 (coverageDistance)
    unsigned char pad192[216 - 192];
    void *opaqueOwner;               // 216 (grid)
    unsigned char pad224[AITEAM_LP64_ACCOUNTS - 224];
    unsigned char aiBuild[AITEAM_LP64_PRIORITY_LIST - AITEAM_LP64_ACCOUNTS]; // 240..3999
    void *mapGridSortList;           // 4000 (priorityList)
    void *squadMatchingSortList;     // 4008 (matchTable)
    void *validGoals;                // 4016 (targetList)
    void *goodMatches;               // 4024 (selectedMatches)
    unsigned char pad4032[AITEAM_LP64_SQUAD_GRID - 4032];
    void *opaqueExtension;           // 6456 (squad_grid)
    unsigned scalarSuffix;           // 6464
};

#ifdef DR_PORT_LP64
static_assert(offsetof(SaveTeamRecord, aiPlayer) == AITEAM_LP64_OPTIONS, "LP64 aiPlayer");
static_assert(offsetof(SaveTeamRecord, aiBuild) == AITEAM_LP64_ACCOUNTS, "LP64 aiBuild");
static_assert(offsetof(SaveTeamRecord, mapGridSortList) == AITEAM_LP64_PRIORITY_LIST, "LP64 mapGridSortList");
static_assert(offsetof(SaveTeamRecord, squadMatchingSortList) == AITEAM_LP64_MATCH_TABLE, "LP64 squadMatchingSortList");
static_assert(offsetof(SaveTeamRecord, validGoals) == AITEAM_LP64_TARGET_LIST, "LP64 validGoals");
static_assert(offsetof(SaveTeamRecord, goodMatches) == AITEAM_LP64_SELECTED_MATCHES, "LP64 goodMatches");
static_assert(offsetof(SaveTeamRecord, opaqueExtension) == AITEAM_LP64_SQUAD_GRID, "LP64 opaqueExtension");
static_assert(sizeof(SaveTeamRecord) == AITEAM_LP64_SIZE, "LP64 sizeof(SaveTeamRecord)");
#endif
