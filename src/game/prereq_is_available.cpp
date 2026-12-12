// LP64 override for src/prereq_is_available.cpp (Prereq_IsAvailable, RVA 0xc23b0).
// Uses canonical 128-byte LP64 PrereqRecord matching port/overrides/prereq_init.cpp.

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

unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, unsigned char team) {
    return g_prereqRecords[prereqId].enabled[team];
}
}
