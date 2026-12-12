#include "dr_types.h"
// Clean-room preservation recovery for GOG 2.1.0.46 DKREIGN.EXE.
// Span: [0x7ee50, 0x7f6fc) (2220 bytes), queue symbol: @Endcond_EvaluateCondition@12.
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (lines 1053, 1087, 1395, 1851).
// Profile: vc42-squad.

#include "building_full.h"
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"
#include "team_data_full.h"
#include <stddef.h>

static inline int endcondEvalTeamUnitCount(int team) {
    return *reinterpret_cast<int *>(g_teamData[team].unknownE0 + 68);
}

namespace EndcondEvalViews {

struct BuildingResourceSlot {
    int amount;
    unsigned char reserved[0x1c];
};

struct BuildingDefinition {
#ifdef DR_PORT_LP64
    unsigned char reservedHeader[0x1c4];
#else
    unsigned char reservedHeader[0x184];
#endif
    BuildingResourceSlot resourceSlots[5];
};

using ::Building;

struct BuildTeamIterator {
    unsigned char opaque[0x40];
};

struct RegionTracker {
    unsigned char reservedHeader[0x18];
    int teamCounts[9];
};

struct CriteriaNode;

struct CriteriaNode {
    short kind;
    short reserved02;
    union {
        struct {
            GenList *children;
        } listCond;
        struct {
            CriteriaNode *child;
            int triggered;
            int overrideTeam;
        } unaryCond;
        struct {
            unsigned char reserved04[0x08];
            RegionTracker *region;
            int requiredCount;
            int flags;
            int accumulated;
        } regionHold;
        struct {
            int requiredCount;
            int buildType;
        } countCond;
        struct {
            int targetTeam;
            int percentage;
        } percentCond;
        struct {
            unsigned char reserved04[0x08];
            const char *typeName;
            int cachedTypeId;
            int reserved14;
            int slotTeam;
        } prereqCond;
        struct {
            int reserved04;
            int percentage;
        } strengthCond;
        struct {
            unsigned int targetTick04;
            unsigned int targetTick08;
        } timerCond;
        struct {
            const char *typeName;
            unsigned short cachedTypeId;
            unsigned char targetTeam;
            unsigned char reserved0b;
        } stealPlansCond;
        struct {
            int requiredFunds;
        } fundsCond;
        struct {
            int reserved04;
            int flagIndex;
        } flagCond;
    } data;
};

DR_I386_SIZE_CHECK(CheckCriteriaSize, sizeof(CriteriaNode) == 0x1c);

} // namespace EndcondEvalViews

extern "C" {

// Existing bound globals (config/bindings.json)
extern Building *g_buildingList;                            // RVA 0x31792c
extern int g_endcondTeamBuildingCounts[9];                  // RVA 0x318ad0
extern int g_endcondTeamUnitCounts[9];                      // RVA 0x318b30
extern unsigned char g_endcondFlags_319258[];               // RVA 0x319258
extern unsigned int g_endcondBitMasks_1ea3b0[8];            // RVA 0x1ea3b0
extern unsigned int g_gameTick;                             // RVA 0x3275bc

// Existing bound retail strings (config/bindings.json)
extern const char g_endcondAssertThisCantHappen[];          // RVA 0x1ea998: "this_cant_happen"
extern const char retail_source_path_001ea9ac[];            // RVA 0x1ea9ac: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
extern const char retail_source_path_001ea804[];            // RVA 0x1ea804: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
extern const char g_endcondNoSuchBuildingTypeFormat_7e4f0[]; // RVA 0x1ea828: "No such building type [%s]"
extern const char retail_source_path_001ea944[];            // RVA 0x1ea944: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
extern const char g_endcondStealPlansUnknownTypeFormat[];   // RVA 0x1ea968: "Unknown unit or building type %s in Steal Plans"
extern const char retail_source_path_001ea844[];            // RVA 0x1ea844: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
extern const char g_endcondNoSuchBuildingTypeFormat_7e560[]; // RVA 0x1ea868: "No such building type [%s]"

// Existing claimed/bound callees
extern int __fastcall Team_GetRelationship(int teamA, int teamB); // RVA 0x1a20
extern void *__fastcall GLL_GetCurrentReference(GenList *list);   // RVA 0x6ab30
extern void __fastcall provisional_sub_6ac30(GenList *list);            // RVA 0x6ac30
extern void __fastcall provisional_sub_6ae90(GenList *list);               // RVA 0x6ae90
extern void __fastcall BuildTeamIterator_Start(EndcondEvalViews::BuildTeamIterator *iter, int team, int filter); // RVA 0x6bf30
extern EndcondEvalViews::Building *__fastcall BuildTeamIterator_Next(EndcondEvalViews::BuildTeamIterator *iter); // RVA 0x6c0a0

extern int __fastcall Endcond_BuildingProducesResource(EndcondEvalViews::Building *building); // RVA 0x7d9b0
extern int __fastcall Endcond_CheckEnemyInRegion(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7da30
extern int __fastcall Endcond_ValidateRegionCondition(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7db90
extern int __fastcall Endcond_CheckTeamInRegion(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7dd00
extern int __fastcall Endcond_EvalRegionCondition(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7de00
extern int __fastcall Endcond_HasBuildingCount(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7df70
extern int __fastcall Endcond_CheckBuildingThreshold(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e0b0
extern int __fastcall Endcond_CheckUnitCount(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e210
extern int __fastcall Endcond_CheckMoveUnitsToRegion(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e2c0
extern int __fastcall Endcond_CheckDestroyBuilding(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e380
extern int __fastcall Endcond_CheckDestroyBuildingByTeam(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e420
extern int __fastcall Endcond_CheckUnitsDestroyed(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e640
extern int __fastcall Endcond_CheckDestroyUnit(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e6f0
extern int __fastcall Endcond_CheckCaptureUnit(int team, EndcondEvalViews::CriteriaNode *criteria); // RVA 0x7e7c0

extern int __fastcall AI_StrengthGreater(int team, int percentage); // RVA 0x8b320
extern int __fastcall AI_StrengthWeaker(int team, int percentage);  // RVA 0x8b4f0

extern int __fastcall Prereq_GetSlotValue(int typeId, int slotTeam); // RVA 0xc2330
extern unsigned char __fastcall Prereq_GetTeamState(unsigned short typeId, unsigned char team); // RVA 0xc23e0
extern unsigned short __fastcall Prereq_FindTypeId(const char *typeName); // RVA 0xc2f50
extern int __fastcall Build_GetTeamTypeCount(int team, int buildType); // RVA 0xc9cd0

int __fastcall Endcond_EvaluateCondition(int team, EndcondEvalViews::CriteriaNode *criteria, int context)
{
    switch (criteria->kind) {
    case 0: {
        provisional_sub_6ac30(criteria->data.listCond.children);
        while (!GLL_OffRight(criteria->data.listCond.children)) {
            if (Endcond_EvaluateCondition(
                    team,
                    (EndcondEvalViews::CriteriaNode *)GLL_GetCurrentReference(criteria->data.listCond.children),
                    context) == 1) {
                return 1;
            }
            provisional_sub_6ae90(criteria->data.listCond.children);
        }
        return 0;
    }

    case 1: {
        provisional_sub_6ac30(criteria->data.listCond.children);
        while (!GLL_OffRight(criteria->data.listCond.children)) {
            if (!Endcond_EvaluateCondition(
                    team,
                    (EndcondEvalViews::CriteriaNode *)GLL_GetCurrentReference(criteria->data.listCond.children),
                    context)) {
                return 0;
            }
            provisional_sub_6ae90(criteria->data.listCond.children);
        }
        return 1;
    }

    case 2:
        return Endcond_EvaluateCondition(team, criteria->data.unaryCond.child, context) != 1;

    case 3:
        return Endcond_EvalRegionCondition(team, criteria);

    case 4: {
        int count = criteria->data.regionHold.region->teamCounts[team];
        if (count != 0) {
            if (criteria->data.regionHold.flags & 2) {
                criteria->data.regionHold.accumulated += count;
            } else {
                criteria->data.regionHold.accumulated++;
            }
            criteria->data.regionHold.region->teamCounts[team] = 0;
        } else if (!(criteria->data.regionHold.flags & 1)) {
            criteria->data.regionHold.accumulated = 0;
        }
        return criteria->data.regionHold.accumulated >= criteria->data.regionHold.requiredCount;
    }

    case 5:
        return Endcond_HasBuildingCount(team, criteria);

    case 6:
        return Endcond_CheckUnitCount(team, criteria);

    case 7:
        return Endcond_CheckMoveUnitsToRegion(team, criteria);

    case 8:
        return Endcond_CheckDestroyBuilding(team, criteria);

    case 9:
        return Endcond_CheckUnitsDestroyed(team, criteria);

    case 10:
        return Endcond_CheckCaptureUnit(team, criteria);

    case 11:
        return Build_GetTeamTypeCount(team, 1) >= criteria->data.countCond.requiredCount;

    case 12:
        return Build_GetTeamTypeCount(team, 0) >= criteria->data.countCond.requiredCount;

    case 13: {
        int targetTeam = criteria->data.percentCond.targetTeam;
        int threshold = (g_endcondTeamUnitCounts[targetTeam] * criteria->data.percentCond.percentage) / 100;
        return threshold >= endcondEvalTeamUnitCount(targetTeam);
    }

    case 14: {
        int initialTotal = 0;
        int otherTeam;
        for (otherTeam = 0; otherTeam < 9; ++otherTeam) {
            if (g_teamData[team].relationships[otherTeam] == 1) {
                initialTotal += g_endcondTeamUnitCounts[otherTeam];
            }
        }
        int threshold = initialTotal - (criteria->data.percentCond.percentage * initialTotal) / 100;
        int currentTotal = 0;
        for (otherTeam = 0; otherTeam < 9; ++otherTeam) {
            if (g_teamData[team].relationships[otherTeam] == 1) {
                currentTotal += endcondEvalTeamUnitCount(otherTeam);
            }
        }
        return currentTotal <= threshold;
    }

    case 15: {
        int count = 0;
        int targetTeam = criteria->data.percentCond.targetTeam;
        int threshold = (g_endcondTeamBuildingCounts[targetTeam] * criteria->data.percentCond.percentage) / 100;
        Building *building;
        for (building = g_buildingList; building != 0; building = building->nextGlobal) {
            if (building->team == targetTeam) {
                EndcondEvalViews::BuildingDefinition *def =
                    reinterpret_cast<EndcondEvalViews::BuildingDefinition *>(building->type);
                int slotIndex = 0;
                while (slotIndex < 5) {
                    if (def->resourceSlots[slotIndex].amount > 0) {
                        goto skipBuilding15;
                    }
                    ++slotIndex;
                }
                ++count;
            }
        skipBuilding15:;
        }
        return count <= threshold;
    }

    case 16: {
        int initialTotal = 0;
        int otherTeam;
        for (otherTeam = 0; otherTeam < 9; ++otherTeam) {
            if (g_teamData[team].relationships[otherTeam] == 1) {
                initialTotal += g_endcondTeamBuildingCounts[otherTeam];
            }
        }
        int threshold = initialTotal - (criteria->data.percentCond.percentage * initialTotal) / 100;
        int count = 0;
        Building *building;
        for (building = g_buildingList; building != 0; building = building->nextGlobal) {
            if (g_teamData[team].relationships[building->team] == 1) {
                ++count;
            }
        }
        return count <= threshold;
    }

    case 17: {
        int allMet = 1;
        int otherTeam;
        for (otherTeam = 0; otherTeam < 8; ++otherTeam) {
            int activeCount = 0;
            if (Team_GetRelationship(otherTeam, team) == 4 &&
                Team_GetRelationship(team, otherTeam) == 4) {
                continue;
            }
            EndcondEvalViews::BuildTeamIterator iter;
            BuildTeamIterator_Start(&iter, otherTeam, 0);
            Building *building;
            while ((building = BuildTeamIterator_Next(&iter)) != 0) {
                if (Endcond_BuildingProducesResource(building) != 0) {
                    if (building->builderUnit != 0) {
                        ++activeCount;
                    }
                } else {
                    allMet = 0;
                }
            }
            if (endcondEvalTeamUnitCount(otherTeam) > activeCount) {
                allMet = 0;
                break;
            }
        }
        return allMet == 1 ? 1 : 0;
    }

    case 18: {
        int allMet = 1;
        int otherTeam;
        for (otherTeam = 0; otherTeam < 8; ++otherTeam) {
            int activeCount = 0;
            if (otherTeam != team) {
                EndcondEvalViews::BuildTeamIterator iter;
                BuildTeamIterator_Start(&iter, otherTeam, 0);
                Building *building;
                while ((building = BuildTeamIterator_Next(&iter)) != 0) {
                    EndcondEvalViews::BuildingDefinition *def =
                        reinterpret_cast<EndcondEvalViews::BuildingDefinition *>(building->type);
                    int slotIndex = 0;
                    while (slotIndex < 5) {
                        if (def->resourceSlots[slotIndex].amount > 0) {
                            if (building->builderUnit != 0) {
                                ++activeCount;
                            }
                            goto nextBuilding18;
                        }
                        ++slotIndex;
                    }
                    allMet = 0;
                nextBuilding18:;
                }
                if (endcondEvalTeamUnitCount(otherTeam) > activeCount) {
                    allMet = 0;
                    break;
                }
            }
        }
        return allMet == 1 ? 1 : 0;
    }

    case 19: {
        int result = 0;
        if (criteria->data.prereqCond.cachedTypeId == 0) {
            criteria->data.prereqCond.cachedTypeId = Prereq_FindTypeId(criteria->data.prereqCond.typeName);
            if (criteria->data.prereqCond.cachedTypeId == 0) {
                g_reportFile = DR_STR(retail_source_path_001ea804, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
                g_reportLine = 1053;
                Game_Report(1, DR_STR(g_endcondNoSuchBuildingTypeFormat_7e4f0, "No such building type [%s]"), criteria->data.prereqCond.typeName);
                criteria->data.prereqCond.cachedTypeId = -1;
            }
        }
        if (criteria->data.prereqCond.cachedTypeId != -1) {
            if (Prereq_GetSlotValue(criteria->data.prereqCond.cachedTypeId, criteria->data.prereqCond.slotTeam) == 0) {
                result = 1;
            }
        }
        return result == 1 ? 1 : 0;
    }

    case 20:
        return AI_StrengthGreater(team, criteria->data.strengthCond.percentage) != 0 ? 1 : 0;

    case 21:
        return AI_StrengthWeaker(team, criteria->data.strengthCond.percentage) != 0 ? 1 : 0;

    case 22:
        return criteria->data.timerCond.targetTick08 < g_gameTick ? 1 : 0;

    case 23:
        return criteria->data.timerCond.targetTick04 < g_gameTick ? 1 : 0;

    case 24: {
        if (criteria->data.stealPlansCond.cachedTypeId == 0) {
            unsigned short typeId = Prereq_FindTypeId(criteria->data.stealPlansCond.typeName);
            if (typeId == 0) {
                g_reportFile = DR_STR(retail_source_path_001ea944, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
                g_reportLine = 1395;
                Game_Report(1, DR_STR(g_endcondStealPlansUnknownTypeFormat, "Unknown unit or building type %s in Steal Plans"), criteria->data.stealPlansCond.typeName);
                criteria->data.stealPlansCond.cachedTypeId = 0xffff;
            } else {
                criteria->data.stealPlansCond.cachedTypeId = typeId;
            }
        }
        if (criteria->data.stealPlansCond.cachedTypeId != 0xffff) {
            if (Prereq_GetTeamState(criteria->data.stealPlansCond.cachedTypeId, criteria->data.stealPlansCond.targetTeam) != 0) {
                return 1;
            }
        }
        return 0;
    }

    case 25:
        return Endcond_CheckEnemyInRegion(team, criteria);

    case 26:
        return Endcond_CheckTeamInRegion(team, criteria);

    case 27:
        return Endcond_CheckBuildingThreshold(team, criteria);

    case 28: {
        int result = 0;
        if (g_teamData[team].funds >= criteria->data.fundsCond.requiredFunds) {
            result = 1;
        }
        return result == 1 ? 1 : 0;
    }

    case 29:
        return Endcond_ValidateRegionCondition(team, criteria);

    case 30: {
        int result = 0;
        if (criteria->data.prereqCond.cachedTypeId == 0) {
            criteria->data.prereqCond.cachedTypeId = Prereq_FindTypeId(criteria->data.prereqCond.typeName);
            if (criteria->data.prereqCond.cachedTypeId == 0) {
                g_reportFile = DR_STR(retail_source_path_001ea844, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
                g_reportLine = 1087;
                Game_Report(1, DR_STR(g_endcondNoSuchBuildingTypeFormat_7e560, "No such building type [%s]"), criteria->data.prereqCond.typeName);
                criteria->data.prereqCond.cachedTypeId = -1;
            }
        }
        if (criteria->data.prereqCond.cachedTypeId != -1) {
            if (Prereq_GetSlotValue(criteria->data.prereqCond.cachedTypeId, criteria->data.prereqCond.slotTeam) == 0) {
                result = 1;
            }
        }
        return result == 1 ? 1 : 0;
    }

    case 31: {
        if (criteria->data.unaryCond.triggered != 0) {
            return 0;
        }
        int result = Endcond_EvaluateCondition(team, criteria->data.unaryCond.child, context);
        if (result == 1) {
            criteria->data.unaryCond.triggered = 1;
        }
        return result;
    }

    case 32:
        return Build_GetTeamTypeCount(team, criteria->data.countCond.buildType) >= criteria->data.countCond.requiredCount;

    case 33:
        return Endcond_EvaluateCondition(criteria->data.unaryCond.overrideTeam, criteria->data.unaryCond.child, context);

    case 34: {
        int result = 0;
        int flagIndex = criteria->data.flagCond.flagIndex;
        if ((g_endcondFlags_319258[flagIndex / 8] & g_endcondBitMasks_1ea3b0[flagIndex % 8]) != 0) {
            result = 1;
        }
        return result == 1 ? 1 : 0;
    }

    case 35:
        return Endcond_CheckDestroyBuildingByTeam(team, criteria);

    case 36:
        return Endcond_CheckDestroyUnit(team, criteria);

    default:
        DR_ASSERT_FILE_AT(
            1851,
            retail_source_path_001ea9ac,
            "D:\\Dev\\Projects\\DarkReign\\Endcond.c",
            g_endcondAssertThisCantHappen,
            "this_cant_happen");
        return 0;
    }
}

} // extern "C"
