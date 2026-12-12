// LP64 override for src/prereq_get_building_type_id.cpp (Prereq_GetBuildingTypeId, RVA 0xc2f10).
// Uses canonical LP64 PrereqRecord and BuildingType (building_full.h).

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
    BuildingType *buildingType;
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
extern PrereqRecord *g_prereqRecords;
extern const char g_prereqGetBuildingTypeIdExpr[];
extern const char g_prereqGetBuildingTypeIdFile[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" int __fastcall Prereq_GetBuildingTypeId(int id) {
    if (id <= 0) {
        DR_ASSERT_FILE_AT(
            1245,
            g_prereqGetBuildingTypeIdFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqGetBuildingTypeIdExpr, "id>0");
    }
    return g_prereqRecords[id].buildingType->typeIndex;
}
