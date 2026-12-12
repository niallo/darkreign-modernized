#include "state_views.h"
#include <stddef.h>

#include "building_full.h"
#include "retail_strings.h"
#include "team_data_full.h"
#include "unit_type.h"

// Reconstruction of Build_UpdateAll (Build.c, GOG 2.1.0.46 RVA 0xc7d80, 4880 B).
// Updates the per-unit-type production progress table for g_viewTeam, advances a
// rate-limited slice of g_buildingList through each building's state machine
// (idle/resources/auto-upgrade/queue, construction, build-in-progress, sell/recycle,
// pack-up, unpack, unit construction, upgrade, power-on, power-off, cancel build,
// cancel upgrade), and finally steps animations for all active buildings.

namespace {

struct BuildTeamIterator {
    unsigned char raw[0x40];
};

struct UnitListIterator {
    unsigned char raw[0x40];
};

struct BuildingIdCursor {
    Building *building;
    int id;
};

struct UnitIdView {
    void *unknown00;
    int id; // +0x04
};

static inline unsigned char &Building_FogInitialized(Building *b) {
    return b->unknown144[0x150 - 0x144];
}

static inline int &Building_ApSlot(Building *b) {
    return *reinterpret_cast<int *>(b->unknown278 + (0x284 - 0x278));
}

static inline int &Building_HasQueuedUnits(Building *b) {
    return *reinterpret_cast<int *>(b->unknown278 + (0x288 - 0x278));
}

static inline UnitType *Building_ConstructingUnitType(Building *b) {
    return *reinterpret_cast<UnitType **>(&b->unknown40);
}

static inline BuildingType *BuildingType_PrevUpgradeType(BuildingType *bt) {
    return bt->upgradesFrom;
}

static inline void *BuildingType_CompleteSfx(BuildingType *bt) {
    return bt->msgCharged;
}

} // namespace

extern "C" {

// Existing bound globals (config/bindings.json)
BuildingIdCursor g_buildingUpdateCursor = {nullptr, -1};    // 0x1fa908
extern int g_buildingUpdateRemainder;              // 0x1fa910
extern int g_gridBuildingTypeCount;                               // 0x31791c (building type count)
extern int g_buildingCount;                            // 0x317920 (active building count)
extern Building *g_buildingList;                   // 0x31792c
extern BuildingType *g_gridBuildingTypes;          // 0x31793c
extern void *g_msgNewFacilAvail;                     // 0x3182d8
extern void *g_msgNewUnitsAvail;                     // 0x3182dc
extern void *g_msgUpgradeAvail;                      // 0x3182e0
extern void *g_msgSfxPackUp;                         // 0x3182ec
extern void *g_msgSfxUnpack;                         // 0x3182f0
extern void *g_msgSfxPowerDown;                      // 0x3182f4
extern void *g_msgSfxPowerUp;                        // 0x3182f8
extern const char *g_reportFile;                       // 0x327608 (Game_Report file)
extern int g_reportLine;                               // 0x32772c (Game_Report line)
extern unsigned char g_apEnabledFlag;              // 0x34f161

// Existing bound assert/report strings (config/bindings.json)
extern char g_buildGetStateAssertCond[];           // 0x1faa30 ("b")
extern char g_buildGetStateAssertFile[];           // 0x1faa34 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildSetOrderAssertCond[];           // 0x1fab3c ("b")
extern char g_buildSetOrderAssertFile[];           // 0x1fab40 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildUnknownOrderFile[];             // 0x1fab64 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildUnknownOrderMsg[];              // 0x1fab88 ("Unknown building order")
extern char g_buildSetTimerAssertCond[];           // 0x1faba0 ("b")
extern char g_buildSetTimerAssertFile[];           // 0x1faba4 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char condition_cd510_1fba48[];              // 0x1fba48 ("b")
extern char file_cd510_1fba4c[];                   // 0x1fba4c ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildDestroyAllAssertCond[];         // 0x1fb534 ("bhold")
extern char g_buildDestroyAllAssertFile[];         // 0x1fb53c ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildUnloadAllAssertCond[];          // 0x1fb560 ("bhold")
extern char g_buildUnloadAllAssertFile[];          // 0x1fb568 ("D:\\Dev\\Projects\\DarkReign\\Build.c")

// Proposed new bindings (build/extra_bindings.json)
extern char g_buildUpdateResourcesAssertCond[];    // 0x1fabf0 ("b")
extern char retail_source_path_001fabf4[];    // 0x1fabf4 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildInitTypeAssertCond[];           // 0x1faf10 ("bt")
extern char retail_source_path_001faf14[];           // 0x1faf14 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildUpgradeNewbAssertCond[];        // 0x1fb304 ("newb")
extern char retail_source_path_001fb30c[];        // 0x1fb30c ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildCancelUpgradeNewbAssertCond[];  // 0x1fb330 ("st_newb")
extern char retail_source_path_001fb338[];  // 0x1fb338 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildActivateAssertCond[];           // 0x1fbb18 ("b")
extern char retail_source_path_001fbb1c[];           // 0x1fbb1c ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern char g_buildActivateOrderAssertCond[];      // 0x1fbb40 ("b->order == BLD_NONE")
extern char retail_source_path_001fbb58[];      // 0x1fbb58 ("D:\\Dev\\Projects\\DarkReign\\Build.c")
extern int g_buildUnitProgressTable[200];          // 0x30e608

// Existing bound callees
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int rel); // 0x1a80
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);         // 0x1ca0
void __fastcall provisional_sub_11180(int team, int flag);                         // 0x11180
void __fastcall Fog_AddBuildingCoverage(Building *b);                              // 0x1b6a0
void __fastcall Fog_RemoveBuildingCoverage(Building *b);                           // 0x1cfb0
void __fastcall Game_Assert(int line, const char *file, const char *cond);         // 0x28740
void __fastcall Ap_AssignPrimaryBuilding(Building *b, int slot, int flag);         // 0x363e0
void __fastcall BuildQueue_StartNextConstructOrder(Building *b);                                              // 0x36630
void __cdecl Game_Report(int level, const char *msg);                              // 0x61c90
void __fastcall Gamemsg_Play(void *msgId);                                           // 0x63940
void __fastcall Effect_PlayAt(void *effectId, int tileX, int tileY);                 // 0x639c0
void __fastcall provisional_sub_64070(BuildingIdCursor *cursor, Building *b);      // 0x64070
int __fastcall provisional_sub_64100(BuildingIdCursor *cursor);                    // 0x64100
Building *__fastcall BuildId_Get(BuildingIdCursor *cursor);                        // 0x64160
void __fastcall provisional_sub_6b7d0(UnitListIterator *it, UnitList *list);       // 0x6b7d0
UnitIdView *__fastcall provisional_Iterate_06b7e0(UnitListIterator *it);           // 0x6b7e0
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *it, int team, int flag);// 0x6bf30
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *it);                // 0x6c0a0
int __fastcall BuildQueue_PopNextForBuilding(Building *b);                         // 0x6de20
void __fastcall Unit_RefreshMotion(void *unit);                                    // 0x6fc00
int __fastcall provisional_701b0(void *unit, int tileX, int tileY);                // 0x701b0
void __fastcall Unit_Destroy(void *unit);                                          // 0x735e0
UnitType *__fastcall Units_GetUnitType(int index);                             // 0x73680
int __fastcall Units_UnitTypeCount(void);                                          // 0x736c0
void __fastcall Ovl_SetPaletteMode(Overlay *ovl, int mode, unsigned palette);      // 0x754e0
void __fastcall Ai_RegisterUnitParticipation(void *unit);                          // 0x89050
void __fastcall Ai_ClearUnitBuilding(void *unit);                                  // 0x89690
void __fastcall Ai_SpendBuildingCredits(int team, Building *b, int amount);        // 0x89ba0
void __fastcall Igievnt_ReplaceBuilding(int oldId, Building *newBuilding);         // 0xac520
void __fastcall Prereq_AddUnit(unsigned short prereqId, int team);                 // 0xc2070
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team);       // 0xc22d0
void __fastcall Build_UpdateOverlaySetting(Building *b);                           // 0xc3c70
void __fastcall Build_StepAnimation(Building *b);                                  // 0xc3d20
void __fastcall Build_LaunchResource(Building *b, int resIndex);                   // 0xc4070
void __fastcall Build_UpdateResources(Building *b);                                // 0xc4170
void __fastcall UpdateBuilding(Building *b, int addFlag);                          // 0xc44c0
void __fastcall Build_UpdateTileUnitInteractions(Building *b);                     // 0xc6680
void __fastcall Build_ProcessRepair(Building *b);                                  // 0xc6ad0
int __fastcall Build_ProcessConstruction(Building *b);                             // 0xc7550
void __fastcall Build_ProcessUnitConstruction(Building *b);                        // 0xc7950
void __fastcall Build_RemoveInstance(Building *b, int freeFlag);                   // 0xc9750
void __fastcall Build_UnloadGarrisonUnit(Building *b, int unitId);                 // 0xc9df0
int __fastcall buildingRate(Building *b);                                          // 0xcae20
void __fastcall Build_CleanupUnitQueue(Building *b);                               // 0xccdc0
void __fastcall provisional_sub_cd510(Building *b);                                // 0xcd510
void __fastcall Build_DisablePower(Building *b);                                   // 0xcd670
void __fastcall Orders_QueueConstructUnit(int team, int unitTypeId, Building *b);  // 0xd4310

// Proposed new callee bindings (build/extra_bindings.json)
void __fastcall Build_ToggleStatusOverride(Building *b);                           // 0xc3fd0
int __fastcall Build_ProcessPackUp(Building *b);                                   // 0xc73d0

} // extern "C"

static inline int Build_CheckUpgradeStatus(Building *b) {
    if (!b || !b->type->upgradeType) {
        return 1;
    }
    int prereqOk = 0;
    if (b && b->type->upgradeType &&
        Prereq_IsEnabled(b->type->upgradeType->prereqId, b->team)) {
        prereqOk = Prereq_IsAvailable(b->type->upgradeType->prereqId, b->team) ? 1 : 0;
    }
    if (!prereqOk) {
        return 4;
    }
    if (b->type->upgradeType->cost > g_teamData[b->team].funds) {
        return 3;
    }
    if (!b) {
        DR_ASSERT_AT(518, g_buildGetStateAssertFile, g_buildGetStateAssertCond, "b");
    }
    return (b->state != 0) ? 2 : 0;
}

static inline void Build_SetOrderInline(Building *b, int order, int toggleOverride) {
    if (!b) {
        DR_ASSERT_AT(788, g_buildSetOrderAssertFile, g_buildSetOrderAssertCond, "b");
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
            if (toggleOverride) {
                Build_ToggleStatusOverride(b);
            } else {
                b->statusOverride = 0;
                Build_UpdateStatusOverlay(b);
            }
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

static inline void Build_RefreshOverlaysAndUnitsInline(Building *b, int useHelperForElse) {
    if (!b) {
        DR_ASSERT_AT(6453, file_cd510_1fba4c, condition_cd510_1fba48, "b");
    }
    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        if (b->state >= 9 && b->state <= 10) {
            Ovl_SetPaletteMode(b->primaryOverlay, 1, 10);
            Ovl_SetPaletteMode(b->secondaryOverlay, 1, 10);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 1, 10);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 1, 10);
            }
        } else {
            unsigned pal = g_teamData[b->team].palette;
            Ovl_SetPaletteMode(b->primaryOverlay, 0, pal);
            Ovl_SetPaletteMode(b->secondaryOverlay, 0, pal);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 0, pal);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 0, pal);
            }
        }
    } else {
        unsigned pal = g_teamData[b->team].palette;
        if (useHelperForElse) {
            Build_SetOverlayPalette(b, 0, pal);
        } else {
            Ovl_SetPaletteMode(b->primaryOverlay, 0, pal);
            Ovl_SetPaletteMode(b->secondaryOverlay, 0, pal);
            if (b->animOverlay) {
                Ovl_SetPaletteMode(b->animOverlay, 0, pal);
            }
            if (b->statusOverlay) {
                Ovl_SetPaletteMode(b->statusOverlay, 0, pal);
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        void *u = UnitId_GetUnit(&b->attachedUnits[i]);
        if (u) {
            Unit_RefreshMotion(u);
        }
    }
    void *assoc = UnitId_GetUnit(&b->attachedUnits[4]);
    if (assoc) {
        Unit_RefreshMotion(assoc);
    }
}

static inline void Build_EvacuateAndClearGarrison(Building *b) {
    if (!b) {
        DR_ASSERT_AT(4299, g_buildUnloadAllAssertFile, g_buildUnloadAllAssertCond, "bhold");
    }
    if (g_buildingStateCanUnload[b->state]) {
        UnitListIterator it;
        provisional_sub_6b7d0(&it, &b->unitList);
        UnitIdView *u;
        while ((u = provisional_Iterate_06b7e0(&it)) != NULL) {
            Build_UnloadGarrisonUnit(b, u->id);
        }
    }
    if (UnitList_GetCount(&b->unitList) != 0) {
        if (!b) {
            DR_ASSERT_AT(4277, g_buildDestroyAllAssertFile, g_buildDestroyAllAssertCond, "bhold");
        }
        UnitListIterator it;
        provisional_sub_6b7d0(&it, &b->unitList);
        UnitIdView *u;
        while ((u = provisional_Iterate_06b7e0(&it)) != NULL) {
            Unit_Destroy(u);
        }
    }
    Build_CancelBuildingOrders(b);
}

static inline int Build_CountBuildableFacilities(int team) {
    int count = 0;
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (Prereq_CanBuild(g_gridBuildingTypes[i].prereqId, team)) {
            ++count;
        }
    }
    return count;
}

static inline int Build_CountBuildableUnits(int team) {
    int count = 0;
    int total = Units_UnitTypeCount();
    for (int i = 0; i < total; ++i) {
        if (Prereq_CanBuild(Units_GetUnitType(i)->prereqId, team)) {
            ++count;
        }
    }
    return count;
}

static inline int Build_CountUpgradeableBuildings(int team) {
    int count = 0;
    BuildTeamIterator it;
    BuildTeamIterator_Start(&it, team, 0);
    Building *iterB;
    while ((iterB = BuildTeamIterator_Next(&it)) != NULL) {
        if (Build_CheckUpgradeStatus(iterB) == 0) {
            ++count;
        }
    }
    return count;
}

extern "C" void __fastcall Build_UpdateAll(void) {
    for (int i = 0; i < 200; ++i) {
        g_buildUnitProgressTable[i] = -1;
    }

    BuildTeamIterator viewIter;
    BuildTeamIterator_Start(&viewIter, g_viewTeam, 0);
    Building *viewB;
    while ((viewB = BuildTeamIterator_Next(&viewIter)) != NULL) {
        if (viewB->state == 6) {
            int progress = (viewB->timerRemaining - viewB->timerTotal) >> 16;
            UnitType *ut = Building_ConstructingUnitType(viewB);
            if (ut) {
                int unitTypeId = ut->index;
                if (unitTypeId >= 0 && unitTypeId < 200 &&
                    (g_buildUnitProgressTable[unitTypeId] == -1 ||
                     progress > g_buildUnitProgressTable[unitTypeId])) {
                    g_buildUnitProgressTable[unitTypeId] = progress;
                }
            }
        }
    }

    g_buildingUpdateRemainder += g_buildingCount % 20;
    int toUpdate = g_buildingCount / 20;
    while (g_buildingUpdateRemainder >= 20) {
        ++toUpdate;
        g_buildingUpdateRemainder -= 20;
    }
    if (toUpdate >= g_buildingCount) {
        toUpdate = g_buildingCount;
    }
    if (toUpdate == 0) {
        return;
    }

    if (!provisional_sub_64100(&g_buildingUpdateCursor)) {
        provisional_sub_64070(&g_buildingUpdateCursor, g_buildingList);
    }

    while (toUpdate > 0) {
        Building *b = BuildId_Get(&g_buildingUpdateCursor);
        if (!b) {
            break;
        }

        if (!Building_FogInitialized(b)) {
            Fog_RemoveBuildingCoverage(b);
            Fog_AddBuildingCoverage(b);
            Building_FogInitialized(b) = 1;
        }

        Building *nextGlobal = b->nextGlobal;
        BuildingType *bt = b->type;

        Build_ProcessRepair(b);
        if (Building_HasQueuedUnits(b)) {
            Build_CleanupUnitQueue(b);
        }

        int state = b->state;
        switch (state) {
        case 0: {
            if (!b) {
                DR_ASSERT_AT(
                    924,
                    retail_source_path_001fabf4,
                    g_buildUpdateResourcesAssertCond,
                    "b");
            }
            for (int r = 0; r < 5; ++r) {
                if (b->type->resources[r].unknown08[1] > 0 &&
                    b->type->resources[r].unknown08[0] == b->resources[r].amount) {
                    Build_LaunchResource(b, r);
                }
            }
            Build_UpdateResources(b);

            if (bt->flags & 0xb8) {
                Build_UpdateTileUnitInteractions(b);
            }

            if (b->flags & 0x4) {
                if (Build_CheckUpgradeStatus(b) == 0) {
                    b->upgradePaid = 0;
                    Build_SetOrderInline(b, 7, 1);
                    provisional_sub_cd510(b);
                    Build_UpdateAnimation(b, 3, 1);
                    Build_UpdateOverlaySetting(b);

                    int upgradeTime = b->type->upgradeType->buildTime;
                    if (!b) {
                        DR_ASSERT_AT(
                            861,
                            g_buildSetTimerAssertFile,
                            g_buildSetTimerAssertCond,
                            "b");
                    }
                    b->timerTotal = upgradeTime;
                    b->timerRemaining = upgradeTime;
                    b->pendingCost = b->type->upgradeType->cost;
                }
                b->flags &= ~0x4u;
            }

            if (b->type->flags & 0x40) {
                if (g_apEnabledFlag) {
                    BuildQueue_StartNextConstructOrder(b);
                } else if (b->team == g_viewTeam && b->unknown28c == 0) {
                    if (!b) {
                        DR_ASSERT_AT(
                            518,
                            g_buildGetStateAssertFile,
                            g_buildGetStateAssertCond,
                            "b");
                    }
                    if (b->state == 0) {
                        int nextUnitType = BuildQueue_PopNextForBuilding(b);
                        if (nextUnitType != -1) {
                            Orders_QueueConstructUnit(g_viewTeam, nextUnitType, b);
                        }
                    }
                }
            }
            break;
        }

        case 1: {
            if (b->timerTotal > 0) {
                b->timerTotal += (buildingRate(b) << 16) / -100;
            } else {
                Build_SetOrderInline(b, 0, 0);
                Build_RefreshOverlaysAndUnitsInline(b, 0);
                b->timerTotal = 0;
                if (b->team == g_viewTeam && BuildingType_CompleteSfx(b->type) != 0) {
                    Effect_PlayAt(BuildingType_CompleteSfx(b->type), b->tileX, b->tileY);
                }
            }
            break;
        }

        case 2:
            Build_ProcessConstruction(b);
            break;

        case 3: {
            if (b->timerTotal > 0) {
                --b->timerTotal;
            } else {
                BuildingType *curType = b->type;
                int hpPct = 0;
                if (curType->maxHealth != 0) {
                    hpPct = (b->health * 100) / curType->maxHealth;
                }
                while (curType != NULL) {
                    int refund = (((curType->unknown150 * (hpPct + 100)) * 3) / 200) / 4;
                    provisional_Team_c_routine_at_0x1ca0(b->team, refund);
                    curType = BuildingType_PrevUpgradeType(curType);
                }

                if (b->builderUnit != NULL) {
                    if (provisional_701b0(
                            b->builderUnit,
                            b->tileX + bt->assocOffsetX,
                            b->tileY + bt->assocOffsetY)) {
                        Ai_ClearUnitBuilding(b->builderUnit);
                        Ai_RegisterUnitParticipation(b->builderUnit);
                    }
                    b->builderUnit = NULL;
                }

                Build_EvacuateAndClearGarrison(b);
                Build_RemoveInstance(b, 1);
            }
            break;
        }

        case 4: {
            int tx = b->tileX;
            int ty = b->tileY;
            if (Build_ProcessPackUp(b)) {
                Effect_PlayAt(g_msgSfxPackUp, tx, ty);
            }
            break;
        }

        case 5: {
            if (Build_ProcessConstruction(b)) {
                Effect_PlayAt(g_msgSfxUnpack, b->tileX, b->tileY);
            }
            break;
        }

        case 6:
            Build_ProcessUnitConstruction(b);
            break;

        case 7: {
            if (b->timerTotal > 0) {
                if (b->pendingCost > 0 && b->timerRemaining != 0) {
                    int stepCost = b->type->upgradeType->cost / b->timerRemaining;
                    if (stepCost >= b->pendingCost) {
                        stepCost = b->pendingCost;
                    }
                    if (g_teamData[b->team].funds < stepCost) {
                        break;
                    }
                    provisional_Team_c_routine_at_0x1ca0(b->team, -stepCost);
                    Ai_SpendBuildingCredits(b->team, b, stepCost);
                    b->pendingCost -= stepCost;
                }
                --b->timerTotal;
            } else {
                if (b->pendingCost > 0) {
                    provisional_Team_c_routine_at_0x1ca0(b->team, -b->pendingCost);
                    Ai_SpendBuildingCredits(b->team, b, b->pendingCost);
                    b->pendingCost = 0;
                }

                int prevFacilCount = 0;
                int prevUnitCount = 0;
                int prevUpgradeCount = 0;
                if (b->team == g_viewTeam) {
                    prevFacilCount = Build_CountBuildableFacilities(g_viewTeam);
                    prevUnitCount = Build_CountBuildableUnits(g_viewTeam);
                    prevUpgradeCount = Build_CountUpgradeableBuildings(g_viewTeam);
                }

                Build_EvacuateAndClearGarrison(b);

                void *savedBuilder = b->builderUnit;
                b->builderUnit = NULL;
                int savedTeam = b->team;
                BuildingType *upgradeType = b->type->upgradeType;
                int savedTileX = b->tileX;
                int savedTileY = b->tileY;
                int savedRallyX = b->rallyX;
                int savedRallyY = b->rallyY;
                int savedId = b->id;
                int savedIsPrimary = b->isPrimary;
                int savedApSlot = Building_ApSlot(b);

                b->upgradePaid = 1;
                Build_RemoveInstance(b, 0);

                if (!upgradeType) {
                    DR_ASSERT_AT(
                        1738,
                        retail_source_path_001faf14,
                        g_buildInitTypeAssertCond,
                        "bt");
                }
                Build_InitInstance(
                    b, upgradeType, savedTeam, savedId, savedTileX, savedTileY, 1);

                if (!b) {
                    DR_ASSERT_AT(
                        3151,
                        retail_source_path_001fb30c,
                        g_buildUpgradeNewbAssertCond,
                        "newb");
                }
                if (g_apEnabledFlag && savedIsPrimary) {
                    Ap_AssignPrimaryBuilding(b, savedApSlot, 0);
                }
                Igievnt_ReplaceBuilding(savedId, b);

                b->builderUnit = savedBuilder;
                b->rallyX = savedRallyX;
                b->rallyY = savedRallyY;

                if (b->team == g_viewTeam) {
                    if (Build_CountBuildableFacilities(g_viewTeam) > prevFacilCount) {
                        Gamemsg_Play(g_msgNewFacilAvail);
                    }
                    if (Build_CountBuildableUnits(g_viewTeam) > prevUnitCount) {
                        Gamemsg_Play(g_msgNewUnitsAvail);
                    }
                    if (Build_CountUpgradeableBuildings(g_viewTeam) > prevUpgradeCount) {
                        Gamemsg_Play(g_msgUpgradeAvail);
                    }
                }
            }
            break;
        }

        case 8:
        case 9:
            break;

        case 10: {
            if (b->timerTotal > 0) {
                --b->timerTotal;
            } else {
                b->state = 0;
                if (!b) {
                    DR_ASSERT_AT(
                        6563,
                        retail_source_path_001fbb1c,
                        g_buildActivateAssertCond,
                        "b");
                }
                if (b->state != 0) {
                    DR_ASSERT_AT(
                        6564,
                        retail_source_path_001fbb58,
                        g_buildActivateOrderAssertCond,
                        "b->order == BLD_NONE");
                }

                BuildingType *curType = b->type;
                UpdateBuilding(b, 1);
                Prereq_AddUnit(curType->prereqId, b->team);
                if (curType->flags & 0x800) {
                    provisional_sub_11180(b->team, 1);
                }
                if (b->type->flags & 0x1000) {
                    b->visionRange = b->type->visionRange;
                    Fog_RemoveBuildingCoverage(b);
                    Fog_AddBuildingCoverage(b);
                }
                b->flags &= ~0x2u;

                Build_SetOrderInline(b, 0, 0);
                Build_RefreshOverlayPalette(b);

                for (int i = 0; i < 4; ++i) {
                    void *u = UnitId_GetUnit(&b->attachedUnits[i]);
                    if (u) {
                        Unit_RefreshMotion(u);
                    }
                }
                void *assoc = UnitId_GetUnit(&b->attachedUnits[4]);
                if (assoc) {
                    Unit_RefreshMotion(assoc);
                }

                Build_RefreshOverlaysAndUnitsInline(b, 1);

                if (b->team == g_viewTeam) {
                    Effect_PlayAt(g_msgSfxPowerUp, b->tileX, b->tileY);
                }
            }
            break;
        }

        case 11: {
            if (b->timerTotal > 0) {
                --b->timerTotal;
            } else {
                b->state = 0;
                Build_DisablePower(b);
                if (b->team == g_viewTeam) {
                    Effect_PlayAt(g_msgSfxPowerDown, b->tileX, b->tileY);
                }
            }
            break;
        }

        case 12:
        case 13: {
            if (b->timerTotal > 0) {
                --b->timerTotal;
            } else {
                int paid;
                if (state == 12) {
                    paid = b->type->cost - b->pendingCost;
                } else {
                    paid = b->type->upgradeType->cost - b->pendingCost;
                }
                provisional_Team_c_routine_at_0x1ca0(b->team, paid);

                void *savedBuilder = NULL;
                int savedTeam = 0;
                BuildingType *savedUpgradeType = NULL;
                int savedTileX = 0;
                int savedTileY = 0;
                int savedRallyX = 0;
                int savedRallyY = 0;
                int savedId = 0;
                int savedIsPrimary = 0;
                int savedApSlot = 0;

                if (state == 13) {
                    savedBuilder = b->builderUnit;
                    b->builderUnit = NULL;
                    savedTeam = b->team;
                    savedUpgradeType = b->type->upgradeType;
                    savedTileX = b->tileX;
                    savedTileY = b->tileY;
                    savedRallyX = b->rallyX;
                    savedRallyY = b->rallyY;
                    savedId = b->id;
                    savedIsPrimary = b->isPrimary;
                    savedApSlot = Building_ApSlot(b);
                } else if (b->builderUnit != NULL) {
                    if (provisional_701b0(
                            b->builderUnit,
                            b->tileX + bt->assocOffsetX,
                            b->tileY + bt->assocOffsetY)) {
                        Ai_ClearUnitBuilding(b->builderUnit);
                        Ai_RegisterUnitParticipation(b->builderUnit);
                    }
                    b->builderUnit = NULL;
                }

                Build_EvacuateAndClearGarrison(b);

                if (state == 12) {
                    Build_RemoveInstance(b, 1);
                } else {
                    Build_RemoveInstance(b, 0);
                    BuildingType *prevType = BuildingType_PrevUpgradeType(savedUpgradeType);
                    if (!prevType) {
                        DR_ASSERT_AT(
                            1738,
                            retail_source_path_001faf14,
                            g_buildInitTypeAssertCond,
                            "bt");
                    }
                    Build_InitInstance(
                        b, prevType, savedTeam, savedId, savedTileX, savedTileY, 1);

                    if (!b) {
                        DR_ASSERT_AT(
                            3365,
                            retail_source_path_001fb338,
                            g_buildCancelUpgradeNewbAssertCond,
                            "st_newb");
                    }
                    if (g_apEnabledFlag && savedIsPrimary) {
                        Ap_AssignPrimaryBuilding(b, savedApSlot, 0);
                    }
                    Igievnt_ReplaceBuilding(savedId, b);

                    b->builderUnit = savedBuilder;
                    b->rallyX = savedRallyX;
                    b->rallyY = savedRallyY;
                }
            }
            break;
        }

        default:
            break;
        }

        --toUpdate;
        provisional_sub_64070(&g_buildingUpdateCursor, nextGlobal);
        if (!provisional_sub_64100(&g_buildingUpdateCursor)) {
            provisional_sub_64070(&g_buildingUpdateCursor, g_buildingList);
        }
    }

    Building *animB = g_buildingList;
    while (animB != NULL) {
        Building *nextAnim = animB->nextGlobal;
        Build_StepAnimation(animB);
        animB = nextAnim;
    }
}
