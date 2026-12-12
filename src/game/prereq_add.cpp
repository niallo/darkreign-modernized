// LP64 override for src/prereq_add.cpp (Prereq_AddUnit, RVA 0xc2070).
// Uses canonical 128-byte LP64 PrereqRecord and BuildingType (building_full.h).

#include "building_full.h"
#include "retail_strings.h"

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short side;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    BuildingType *building;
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
extern unsigned char g_prereqEnabled;
extern int g_prereqRecordCount;
extern PrereqRecord *g_prereqRecords;
extern const char g_prereqValidIdCondition[];
extern const char g_prereqValidIdFile[];
extern const char g_prereqBuildingCondition[];
extern const char g_prereqBuildingFile[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Prereq_RefreshTeam(unsigned char team);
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
    return g_prereqRecords[id].building;
}

extern "C" void __fastcall Prereq_AddUnit(unsigned short id, unsigned char team) {
    int changed = 0;
    if (g_prereqEnabled) {
        if (g_prereqRecords[id].kind == 1) {
            BuildingType *related = Prereq_GetBuildingType(id)->upgradesFrom;
            while (related) {
                unsigned short relatedId = related->prereqId;
                ++g_prereqRecords[relatedId].unitCount[team];
                if (g_prereqRecords[relatedId].unitCount[team] == 1)
                    changed = 1;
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
