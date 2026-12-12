// LP64 override for src/prereq_get_missing_names.cpp.
// Uses canonical LP64 PrereqRecord (matching prereq_init.cpp), BuildingType
// (building_full.h), and UnitType (unit_type.h) so hovering build icons in the
// BUILD sidebar never dereferences wrong-offset prereq lists.

#include "building_full.h"
#include "unit_type.h"
#include <string.h>

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short side;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    void *typePtr;
    unsigned char side;
    unsigned char unknown09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqEquivalentNode *equivalents;
    unsigned int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

extern "C" {
extern int g_prereqRecordCount;
extern PrereqRecord *g_prereqRecords;

extern const char g_prereqIdGt0Condition[];
extern const char g_prereqGetNameFile[];
extern const char g_prereqValidIdCondition[];
extern const char g_prereqValidIdFile[];
extern const char g_prereqValidUnitIdCondition[];
extern const char g_prereqValidUnitIdFile[];
extern const char g_prereqBuildingCondition[];
extern const char g_prereqBuildingFile[];
extern const char g_prereqUnitCondition[];
extern const char g_prereqUnitFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned short __fastcall Prereq_ResolveForTeam(unsigned short id, unsigned char team);
}

static inline const char *Prereq_GetName(unsigned short id) {
    if (!(id > 0))
        Game_Assert(1288, g_prereqGetNameFile, g_prereqIdGt0Condition);
    switch (g_prereqRecords[id].kind) {
    case 0:
        return reinterpret_cast<const UnitType *>(g_prereqRecords[id].typePtr)->symbol;
    case 1:
        return reinterpret_cast<const BuildingType *>(g_prereqRecords[id].typePtr)->name;
    default:
        return "";
    }
}

static inline unsigned char Prereq_IsBuilding(unsigned short id) {
    if (id < 1 || id >= g_prereqRecordCount)
        Game_Assert(1346, g_prereqValidIdFile, g_prereqValidIdCondition);
    return g_prereqRecords[id].kind == 1;
}

static inline unsigned char Prereq_IsUnit(unsigned short id) {
    if (id < 1 || id >= g_prereqRecordCount)
        Game_Assert(1361, g_prereqValidUnitIdFile, g_prereqValidUnitIdCondition);
    return g_prereqRecords[id].kind == 0;
}

static inline BuildingType *Prereq_GetBuildingType(unsigned short id) {
    if (!Prereq_IsBuilding(id))
        Game_Assert(1389, g_prereqBuildingFile, g_prereqBuildingCondition);
    return reinterpret_cast<BuildingType *>(g_prereqRecords[id].typePtr);
}

static inline BuildingType *Prereq_GetUnitType(unsigned short id) {
    if (!Prereq_IsUnit(id))
        Game_Assert(1403, g_prereqUnitFile, g_prereqUnitCondition);
    return reinterpret_cast<BuildingType *>(g_prereqRecords[id].typePtr);
}

extern "C" void __fastcall Prereq_GetMissingNames(
    unsigned short id,
    unsigned char team,
    char **outNames,
    int *outDirectCount,
    int *outIndirectCount
) {
    BuildingType *missingIndirect[30];
    BuildingType *missingDirect[30];
    BuildingType *presentIndirect[30];
    int presentCount = 0;
    unsigned short outIndex = 0;
    unsigned short *directList;
    unsigned short *indirectList;
    unsigned short resolvedId;
    unsigned short i;
    unsigned short j;

    *outDirectCount = 0;
    *outIndirectCount = 0;

    directList = g_prereqRecords[id].directPrereqs;
    indirectList = g_prereqRecords[id].producerPrereqs;

    if (directList) {
        while (*directList != 0) {
            resolvedId = Prereq_ResolveForTeam(*directList, team);
            if (resolvedId != 0) {
                if (g_prereqRecords[resolvedId].unitCount[team] == 0) {
                    strcpy(outNames[outIndex], Prereq_GetName(resolvedId));
                    outIndex++;
                    if (Prereq_IsBuilding(resolvedId))
                        missingDirect[*outDirectCount] = Prereq_GetBuildingType(resolvedId);
                    else
                        missingDirect[*outDirectCount] = Prereq_GetUnitType(resolvedId);
                    (*outDirectCount)++;
                }
            }
            directList++;
        }
    }

    if (indirectList) {
        while (*indirectList != 0) {
            resolvedId = Prereq_ResolveForTeam(*indirectList, team);
            if (resolvedId != 0) {
                if (g_prereqRecords[resolvedId].unitCount[team] == 0) {
                    strcpy(outNames[outIndex], Prereq_GetName(resolvedId));
                    outIndex++;
                    if (Prereq_IsBuilding(resolvedId))
                        missingIndirect[*outIndirectCount] = Prereq_GetBuildingType(resolvedId);
                    else
                        missingIndirect[*outIndirectCount] = Prereq_GetUnitType(resolvedId);
                    (*outIndirectCount)++;
                } else {
                    if (Prereq_IsBuilding(resolvedId))
                        presentIndirect[presentCount] = Prereq_GetBuildingType(resolvedId);
                    else
                        presentIndirect[presentCount] = Prereq_GetUnitType(resolvedId);
                    presentCount++;
                }
            }
            indirectList++;
        }
    }

    for (i = 0; i < *outIndirectCount; i++) {
        if (missingIndirect[i] != 0) {
            for (j = 0; j < *outIndirectCount; j++) {
                if (i != j && missingIndirect[j] != 0) {
                    BuildingType *cur = missingIndirect[i]->upgradeType;
                    while (cur != 0 && cur != missingIndirect[j])
                        cur = cur->upgradeType;
                    if (cur != 0) {
                        missingIndirect[j] = 0;
                        outNames[*outDirectCount + j] = 0;
                    }
                }
            }
        }
    }

    for (i = 0; i < presentCount; i++) {
        for (j = 0; j < *outIndirectCount; j++) {
            if (missingIndirect[j] != 0) {
                BuildingType *cur = presentIndirect[i]->upgradeType;
                while (cur != 0 && cur != missingIndirect[j])
                    cur = cur->upgradeType;
                if (cur != 0) {
                    missingIndirect[j] = 0;
                    outNames[*outDirectCount + j] = 0;
                }
            }
        }
    }

    for (i = 0; i < *outIndirectCount; i++) {
        if (missingIndirect[i] != 0) {
            for (j = 0; j < *outDirectCount; j++) {
                if (missingDirect[j] == missingIndirect[i]) {
                    missingIndirect[i] = 0;
                    outNames[*outDirectCount + i] = 0;
                }
            }
        }
    }

    for (i = 0; i < *outIndirectCount; i++) {
        if (missingIndirect[i] != 0) {
            for (j = 0; j < *outDirectCount; j++) {
                BuildingType *cur = missingDirect[j]->upgradesFrom;
                while (cur != 0 && cur != missingIndirect[i])
                    cur = cur->upgradesFrom;
                if (cur != 0) {
                    missingIndirect[i] = 0;
                    outNames[*outDirectCount + i] = 0;
                }
            }
        }
    }
}
