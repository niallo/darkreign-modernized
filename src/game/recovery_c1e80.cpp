// LP64 override for src/recovery_c1e80.cpp (Prereq_GetForType).
// Returns unsigned short * (64-bit pointer to producerPrereqs) using canonical LP64 PrereqRecord.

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
extern PrereqRecord *g_prereqRecords;
}

extern "C" unsigned short *__fastcall Prereq_GetForType(unsigned short typeId) {
    return g_prereqRecords[typeId].producerPrereqs;
}
