// LP64 override for src/prereq_init.cpp (Prereq_Init).
// Uses canonical UnitType, SquadMember, BuildingType, Building, and TeamData layouts.

#include <string.h>
#include "retail_strings.h"
#include "unit_type.h"
#include "unit.h"
#include "building_full.h"
#include "team_data.h"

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

static inline signed char unitTypeSide(const UnitType *u) {
    return static_cast<signed char>(u->unknownfa0[0]);
}
static inline unsigned short &unitTypePrereqId(UnitType *u) {
    return *reinterpret_cast<unsigned short *>(u->unknownfa0 + 2);
}
static inline unsigned short *unitTypeProducerPrereqs(UnitType *u) {
    return reinterpret_cast<unsigned short *>(u->unknownfa0 + 4);
}
static inline unsigned short *unitTypeRequiredPrereqs(UnitType *u) {
    return reinterpret_cast<unsigned short *>(u->unknownfa0 + 20);
}
static inline unsigned short &unitTypeEquivGroupId(UnitType *u) {
    return *reinterpret_cast<unsigned short *>(u->unknownfa0 + 36);
}
static inline unsigned char &unitTypeTechLevel(UnitType *u) { return u->unknownfa0[38]; }

static inline signed char bldgTypeSide(const BuildingType *b) {
    return static_cast<signed char>((b->low224 >> 8) & 0xff);
}
static inline unsigned short &bldgTypeEquivGroupId(BuildingType *b) { return b->req236; }
static inline unsigned short &bldgTypePrereqId(BuildingType *b) { return b->prereqId; }
static inline unsigned short *bldgTypeProducerPrereqs(BuildingType *b) {
    return reinterpret_cast<unsigned short *>(b->unknown23a + 0);
}
static inline unsigned char &bldgTypeTechLevel(BuildingType *b) { return b->unknown23a[16]; }
static inline unsigned short *bldgTypeRequiredPrereqs(BuildingType *b) {
    return reinterpret_cast<unsigned short *>(b->unknown23a + 18);
}

extern "C" {
extern unsigned char g_prereqEnabled;              // RVA 0x1fa66c
extern int g_gridBuildingTypeCount;                // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;          // RVA 0x31793c
extern int *g_prereqTypeIdMap;                     // RVA 0x317a58
extern int g_prereqEquivGroupCount;                // RVA 0x317a5c
extern PrereqEquivalentNode **g_prereqEquivGroups; // RVA 0x317a60
extern int g_prereqFirstBuildingId;                // RVA 0x317a64
extern int *g_prereqEquivIdMap;                    // RVA 0x317a68
extern unsigned short *g_prereqBuildCursor;        // RVA 0x317a6c
extern unsigned short *g_prereqBuildBuffer;        // RVA 0x317a70
extern int g_prereqRecordCount;                    // RVA 0x317a74
extern PrereqRecord *g_prereqRecords;              // RVA 0x317a78
extern const char *g_errorFile;                    // RVA 0x318ac4
extern int g_errorLine;                            // RVA 0x318ac8
extern int slot_34f284;                            // RVA 0x34f284
extern TeamData g_prereqTeams[9];                  // RVA 0x3612ac

extern const char g_prereqDupUnitFile[];           // RVA 0x1fa6f0
extern const char g_prereqDupUnitFormat[];         // RVA 0x1fa714
extern const char g_prereqDupBldgFile[];           // RVA 0x1fa740
extern const char g_prereqDupBldgFormat[];         // RVA 0x1fa764
extern const char g_prereqValidIdCondition[];      // RVA 0x1fa818
extern const char g_prereqValidIdFile[];           // RVA 0x1fa82c
extern const char g_prereqBuildingCondition[];     // RVA 0x1fa888
extern const char g_prereqBuildingFile[];          // RVA 0x1fa8a0

void *__fastcall Game_Allocate(int size);
void *__fastcall Game_AllocateZeroed(int count, int elemSize);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int level, const char *format, ...);
int __fastcall Units_UnitTypeCount();
UnitType *__fastcall Units_GetUnitType(int index);
void __fastcall UnitTeamIterator_StartAll(void *iter);
SquadMember *__fastcall UnitTeamIterator_Next(void *iter);
void __fastcall BuildTeamIterator_Start(void *iter, int firstTeam, int lastTeam);
Building *__fastcall BuildTeamIterator_Next(void *iter);
void __fastcall Prereq_RefreshTeam(unsigned char team);
void __fastcall Prereq_CollectPostOrder(unsigned short recordIndex, unsigned short **outCursor);
}

static inline unsigned char Prereq_IsValid(unsigned short id) {
    return id >= 1 && g_prereqRecordCount > id;
}

static inline unsigned char __fastcall Prereq_IsBuildingInline(unsigned short id) {
    if (!Prereq_IsValid(id)) {
        DR_ASSERT_FILE_AT(
            1346,
            g_prereqValidIdFile,
            "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqValidIdCondition,
            "PREREQ_IsValid(id)");
    }
    return g_prereqRecords[id].kind == 1;
}

static inline BuildingType *Prereq_GetBuildingType(unsigned short id) {
    if (!Prereq_IsBuildingInline(id)) {
        DR_ASSERT_FILE_AT(
            1389,
            g_prereqBuildingFile,
            "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqBuildingCondition,
            "PREREQ_IsBuilding (id)");
    }
    return (BuildingType *)g_prereqRecords[id].typePtr;
}

static inline void Prereq_AddUnitInline(unsigned short id, unsigned char team) {
    int changed = 0;
    if (g_prereqEnabled) {
        if (g_prereqRecords[id].kind == 1) {
            BuildingType *related = Prereq_GetBuildingType(id)->upgradesFrom;
            while (related) {
                {
                    unsigned short relatedId = related->prereqId;
                    ++g_prereqRecords[relatedId].unitCount[team];
                }
                {
                    unsigned short relatedId = related->prereqId;
                    if (g_prereqRecords[relatedId].unitCount[team] == 1)
                        changed = 1;
                }
                related = related->upgradesFrom;
            }
        }
        ++g_prereqRecords[id].unitCount[team];
        if (g_prereqRecords[id].unitCount[team] == 1)
            changed = 1;
        if (changed)
            Prereq_RefreshTeam(team);
    }
}

extern "C" void __fastcall Prereq_Init() {
    int i;
    int j;
    int team;
    UnitType *unitType;
    BuildingType *bldgType;
    PrereqEquivalentNode *node;
    unsigned short *cursor;
    unsigned char iterBuf[0x40];
    SquadMember *unitInst;
    Building *bldgInst;

    g_prereqRecords = (PrereqRecord *)Game_AllocateZeroed(
        Units_UnitTypeCount() + g_gridBuildingTypeCount + 1, sizeof(PrereqRecord));
    g_prereqTypeIdMap = (int *)Game_AllocateZeroed(0x10000, sizeof(int));
    g_prereqEquivIdMap = (int *)Game_AllocateZeroed(0x10000, sizeof(int));
    g_prereqRecordCount = 1;
    g_prereqEquivGroupCount = 1;

    for (i = 0; i < 0x10000; i++)
        g_prereqTypeIdMap[i] = 0;
    for (i = 0; i < 0x10000; i++)
        g_prereqEquivIdMap[i] = 0;

    for (i = 0; i < Units_UnitTypeCount(); i++) {
        unitType = Units_GetUnitType(i);
        unsigned short &uPrereq = unitTypePrereqId(unitType);
        unsigned short &uEquiv = unitTypeEquivGroupId(unitType);
        if (g_prereqTypeIdMap[uPrereq] != 0) {
            g_errorFile = DR_STR(g_prereqDupUnitFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c");
            g_errorLine = 146;
            Game_Error(
                4,
                DR_STR(g_prereqDupUnitFormat, "Duplicate Unit Prereqtype Found : %d in %s"),
                (int)uPrereq,
                unitType->name);
            uPrereq = (unsigned short)g_prereqTypeIdMap[uPrereq];
        } else {
            if (uEquiv != 0) {
                if (g_prereqEquivIdMap[uEquiv] != 0) {
                    uEquiv = (unsigned short)g_prereqEquivIdMap[uEquiv];
                } else {
                    g_prereqEquivIdMap[uEquiv] = g_prereqEquivGroupCount;
                    uEquiv = (unsigned short)g_prereqEquivGroupCount;
                    g_prereqEquivGroupCount++;
                }
            }
            g_prereqTypeIdMap[uPrereq] = g_prereqRecordCount;
            uPrereq = (unsigned short)g_prereqRecordCount;
            g_prereqRecordCount++;
        }
    }

    g_prereqFirstBuildingId = g_prereqRecordCount;

    for (i = 0; i < g_gridBuildingTypeCount; i++) {
        bldgType = &g_gridBuildingTypes[i];
        unsigned short &bPrereq = bldgTypePrereqId(bldgType);
        unsigned short &bEquiv = bldgTypeEquivGroupId(bldgType);
        if (g_prereqTypeIdMap[bPrereq] != 0) {
            g_errorFile = DR_STR(g_prereqDupBldgFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c");
            g_errorLine = 180;
            Game_Error(
                4,
                DR_STR(g_prereqDupBldgFormat, "Duplicate Building Prereqtype Found : %d in %s"),
                (int)bPrereq,
                bldgType->name);
            bPrereq = (unsigned short)g_prereqTypeIdMap[bPrereq];
        } else {
            if (bEquiv != 0) {
                if (g_prereqEquivIdMap[bEquiv] != 0) {
                    bEquiv = (unsigned short)g_prereqEquivIdMap[bEquiv];
                } else {
                    g_prereqEquivIdMap[bEquiv] = g_prereqEquivGroupCount;
                    bEquiv = (unsigned short)g_prereqEquivGroupCount;
                    g_prereqEquivGroupCount++;
                }
            }
            g_prereqTypeIdMap[bPrereq] = g_prereqRecordCount;
            bPrereq = (unsigned short)g_prereqRecordCount;
            g_prereqRecordCount++;
        }
    }

    Game_FreeSlot(&g_prereqEquivIdMap);

    g_prereqEquivGroups = (PrereqEquivalentNode **)Game_AllocateZeroed(
        g_prereqEquivGroupCount, sizeof(PrereqEquivalentNode *));
    for (i = 0; i < g_prereqEquivGroupCount; i++)
        g_prereqEquivGroups[i] = 0;

    for (i = 0; i < Units_UnitTypeCount(); i++) {
        unitType = Units_GetUnitType(i);
        if (unitTypeEquivGroupId(unitType) != 0) {
            node = (PrereqEquivalentNode *)Game_Allocate(sizeof(PrereqEquivalentNode));
            node->side = unitTypeSide(unitType);
            node->prereqId = unitTypePrereqId(unitType);
            node->next = g_prereqEquivGroups[unitTypeEquivGroupId(unitType)];
            g_prereqEquivGroups[unitTypeEquivGroupId(unitType)] = node;
        }
    }

    for (i = 0; i < g_gridBuildingTypeCount; i++) {
        bldgType = &g_gridBuildingTypes[i];
        if (bldgTypeEquivGroupId(bldgType) != 0) {
            node = (PrereqEquivalentNode *)Game_Allocate(sizeof(PrereqEquivalentNode));
            node->side = (unsigned short)bldgTypeSide(bldgType);
            node->prereqId = bldgTypePrereqId(bldgType);
            node->next = g_prereqEquivGroups[bldgTypeEquivGroupId(bldgType)];
            g_prereqEquivGroups[bldgTypeEquivGroupId(bldgType)] = node;
        }
    }

    for (i = 0; i < Units_UnitTypeCount(); i++) {
        unitType = Units_GetUnitType(i);
        unsigned short id = unitTypePrereqId(unitType);
        g_prereqRecords[id].kind = 0;
        g_prereqRecords[id].typePtr = unitType;
        g_prereqRecords[id].side = unitTypeSide(unitType);
        g_prereqRecords[id].equivalents = g_prereqEquivGroups[unitTypeEquivGroupId(unitType)];

        g_prereqRecords[id].requiredPrereqs = (unsigned short *)Game_AllocateZeroed(9, sizeof(unsigned short));
        for (j = 0; j < 8; j++) {
            g_prereqRecords[id].requiredPrereqs[j] =
                (unsigned short)g_prereqTypeIdMap[unitTypeRequiredPrereqs(unitType)[j]];
            unitTypeRequiredPrereqs(unitType)[j] = g_prereqRecords[id].requiredPrereqs[j];
        }
        g_prereqRecords[id].requiredPrereqs[8] = 0;

        g_prereqRecords[id].producerPrereqs = (unsigned short *)Game_AllocateZeroed(9, sizeof(unsigned short));
        for (j = 0; j < 8; j++) {
            g_prereqRecords[id].producerPrereqs[j] =
                (unsigned short)g_prereqTypeIdMap[unitTypeProducerPrereqs(unitType)[j]];
            unitTypeProducerPrereqs(unitType)[j] = g_prereqRecords[id].producerPrereqs[j];
        }
        g_prereqRecords[id].producerPrereqs[8] = 0;

        for (team = 0; team < 9; team++) {
            g_prereqRecords[id].unitCount[team] = 0;
            g_prereqRecords[id].canBuild[team] = 0;
            if ((int)unitTypeTechLevel(unitType) <= slot_34f284 &&
                (g_teamData[team].side == (int)unitTypeSide(unitType) || (int)unitTypeSide(unitType) == -1) &&
                g_prereqRecords[id].producerPrereqs[0] != 0) {
                g_prereqRecords[id].enabled[team] = 1;
            } else {
                g_prereqRecords[id].enabled[team] = 0;
            }
            g_prereqRecords[id].available[team] = 0;
        }
    }

    for (i = 0; i < g_gridBuildingTypeCount; i++) {
        bldgType = &g_gridBuildingTypes[i];
        unsigned short id = bldgTypePrereqId(bldgType);
        g_prereqRecords[id].kind = 1;
        g_prereqRecords[id].typePtr = bldgType;
        g_prereqRecords[id].side = (unsigned char)bldgTypeSide(bldgType);
        g_prereqRecords[id].equivalents = g_prereqEquivGroups[bldgTypeEquivGroupId(bldgType)];

        g_prereqRecords[id].requiredPrereqs = (unsigned short *)Game_AllocateZeroed(9, sizeof(unsigned short));
        for (j = 0; j < 8; j++) {
            g_prereqRecords[id].requiredPrereqs[j] =
                (unsigned short)g_prereqTypeIdMap[bldgTypeRequiredPrereqs(bldgType)[j]];
            bldgTypeRequiredPrereqs(bldgType)[j] = g_prereqRecords[id].requiredPrereqs[j];
        }
        g_prereqRecords[id].requiredPrereqs[8] = 0;

        g_prereqRecords[id].producerPrereqs = (unsigned short *)Game_AllocateZeroed(9, sizeof(unsigned short));
        for (j = 0; j < 8; j++) {
            g_prereqRecords[id].producerPrereqs[j] =
                (unsigned short)g_prereqTypeIdMap[bldgTypeProducerPrereqs(bldgType)[j]];
            bldgTypeProducerPrereqs(bldgType)[j] = g_prereqRecords[id].producerPrereqs[j];
        }
        g_prereqRecords[id].producerPrereqs[8] = 0;

        for (team = 0; team < 9; team++) {
            g_prereqRecords[id].unitCount[team] = 0;
            g_prereqRecords[id].canBuild[team] = 0;
            if ((int)bldgTypeTechLevel(bldgType) <= slot_34f284 &&
                ((int)bldgTypeSide(bldgType) == g_teamData[team].side || bldgTypeSide(bldgType) == -1) &&
                (g_prereqRecords[id].producerPrereqs[0] != 0 || bldgType->upgradesFrom != 0)) {
                g_prereqRecords[id].enabled[team] = 1;
            } else {
                g_prereqRecords[id].enabled[team] = 0;
            }
            g_prereqRecords[id].available[team] = 0;
        }
    }

    Game_FreeSlot(&g_prereqTypeIdMap);

    for (i = 1; i < g_prereqRecordCount; i++) {
        cursor = g_prereqRecords[i].producerPrereqs;
        while (*cursor != 0) {
            if (g_prereqRecords[*cursor].kind == 0) {
                ((UnitType *)g_prereqRecords[*cursor].typePtr)->flags |= 0x100;
            }
            cursor++;
        }
    }

    g_prereqBuildBuffer = (unsigned short *)Game_AllocateZeroed(
        Units_UnitTypeCount() + g_gridBuildingTypeCount + 1, sizeof(unsigned short));

    for (i = 1; i < g_prereqRecordCount; i++) {
        g_prereqBuildCursor = g_prereqBuildBuffer;
        cursor = g_prereqRecords[i].requiredPrereqs;
        while (*cursor != 0) {
            unsigned short *sub = g_prereqRecords[*cursor].requiredPrereqs;
            while (*sub != 0) {
                Prereq_CollectPostOrder(*sub, &g_prereqBuildCursor);
                sub++;
            }
            *g_prereqBuildCursor = *cursor;
            g_prereqBuildCursor++;
            cursor++;
        }
        *g_prereqBuildCursor = 0;
        g_prereqBuildCursor++;

        unsigned short *outer = g_prereqBuildBuffer;
        while (*outer != 0) {
            unsigned short *inner = outer + 1;
            while (*inner != 0) {
                if (*inner == *outer) {
                    unsigned short *shift = inner;
                    while (*shift != 0) {
                        *shift = *(shift + 1);
                        shift++;
                    }
                } else {
                    inner++;
                }
            }
            outer++;
        }

        int count = 1;
        g_prereqBuildCursor = g_prereqBuildBuffer;
        while (*g_prereqBuildCursor != 0) {
            count++;
            g_prereqBuildCursor++;
        }

        g_prereqRecords[i].directPrereqs = (unsigned short *)Game_AllocateZeroed(count, sizeof(unsigned short));
        memcpy(g_prereqRecords[i].directPrereqs, g_prereqBuildBuffer, count * sizeof(unsigned short));
    }

    Game_FreeSlot(&g_prereqBuildBuffer);
    g_prereqEnabled = 1;

    UnitTeamIterator_StartAll(iterBuf);
    while ((unitInst = UnitTeamIterator_Next(iterBuf)) != 0) {
        Prereq_AddUnitInline(unitTypePrereqId(unitInst->type), static_cast<unsigned char>(unitInst->teamIndex));
    }

    BuildTeamIterator_Start(iterBuf, 0, 7);
    while ((bldgInst = BuildTeamIterator_Next(iterBuf)) != 0) {
        Prereq_AddUnitInline(bldgInst->type->prereqId, static_cast<unsigned char>(bldgInst->team));
    }
}
