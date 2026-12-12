// LP64 override for src/prereq_get_unit_type_id.cpp (Prereq_GetUnitTypeId, RVA 0xc2ed0).
// Uses canonical 128-byte LP64 PrereqRecord and UnitType (unit_type.h).

#include "retail_strings.h"
#include "unit_type.h"

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short side;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    UnitType *unitType;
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
extern const char g_prereqGetUnitTypeIdExpr[];
extern const char g_prereqGetUnitTypeIdFile[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" int __fastcall Prereq_GetUnitTypeId(int id) {
    if (id <= 0) {
        DR_ASSERT_FILE_AT(
            1237,
            g_prereqGetUnitTypeIdFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqGetUnitTypeIdExpr, "id>0");
    }
    return g_prereqRecords[id].unitType->index;
}
