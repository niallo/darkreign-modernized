// LP64 override for src/prereq.cpp (Prereq_IsBuilding, Prereq_RemoveUnit).
// Uses canonical LP64 PrereqRecord (128 B) and BuildingType (building_full.h).

#include "building_full.h"
#include "team_data.h"
#include "unit.h"
#include "unit_type.h"

struct PrereqAliasNode {
    unsigned short id;
    unsigned short pad;
    PrereqAliasNode *next;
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
    PrereqAliasNode *equivalents;
    unsigned int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

extern "C" {
unsigned char g_prereqEnabled = 0;
int g_prereqRecordCount;
PrereqRecord *g_prereqRecords;
extern const char g_prereqValidIdCondition[] = "PREREQ_IsValid(id)";
extern const char g_prereqValidIdFile[] = "D:\\Dev\\Projects\\DarkReign\\Prereq.c";
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_prereqBuildingCondition[];
extern const char g_prereqBuildingFile[];
void __fastcall Prereq_RefreshTeam(unsigned char team);
}

static inline unsigned char __fastcall Prereq_IsBuildingInline(unsigned short id) {
    if (id < 1 || id >= g_prereqRecordCount)
        Game_Assert(1346, g_prereqValidIdFile, g_prereqValidIdCondition);
    return g_prereqRecords[id].kind == 1;
}

extern "C" unsigned char __fastcall Prereq_IsBuilding(unsigned short id) {
    return Prereq_IsBuildingInline(id);
}

static inline BuildingType *Prereq_GetBuildingType(unsigned short id) {
    if (!Prereq_IsBuildingInline(id))
        Game_Assert(1389, g_prereqBuildingFile, g_prereqBuildingCondition);
    return g_prereqRecords[id].building;
}

extern "C" void __fastcall Prereq_RemoveUnit(unsigned short id, unsigned char team) {
    int changed = 0;
    if (g_prereqEnabled) {
        if (g_prereqRecords[id].kind == 1) {
            BuildingType *related = Prereq_GetBuildingType(id)->upgradesFrom;
            while (related) {
                {
                    unsigned short relatedId = related->prereqId;
                    --g_prereqRecords[relatedId].unitCount[team];
                }
                {
                    unsigned short relatedId = related->prereqId;
                    if (!g_prereqRecords[relatedId].unitCount[team])
                        changed = 1;
                }
                related = related->upgradesFrom;
            }
        }
        --g_prereqRecords[id].unitCount[team];
        if (!g_prereqRecords[id].unitCount[team])
            changed = 1;
        if (changed)
            Prereq_RefreshTeam(team);
    }
}
