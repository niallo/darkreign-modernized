// LP64 override for src/prereq_is_unit_type.cpp (Prereq_IsUnitType).
// Uses canonical LP64 PrereqRecord layout matching prereq_init.cpp.

#include "retail_strings.h"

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
extern int g_prereqRecordCount;                    // 0x317a74
extern PrereqRecord *g_prereqRecords;              // 0x317a78
extern const char g_prereqValidUnitIdCondition[];  // 0x1fa850: "PREREQ_IsValid (id)"
extern const char g_prereqValidUnitIdFile[];       // 0x1fa864: "D:\\Dev\\Projects\\DarkReign\\Prereq.c"
void __fastcall Game_Assert(int line, const char *file, const char *condition); // 0x28740
}

static inline unsigned char Prereq_IsValid(unsigned short id) {
    return id >= 1 && g_prereqRecordCount > id;
}

extern "C" unsigned char __fastcall Prereq_IsUnitType(unsigned short id) {
    if (!Prereq_IsValid(id)) {
        DR_ASSERT_FILE_AT(
            1361,
            g_prereqValidUnitIdFile,
            "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqValidUnitIdCondition,
            "PREREQ_IsValid (id)");
    }
    return g_prereqRecords[id].kind == 0;
}
