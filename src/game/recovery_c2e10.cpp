// LP64 override for src/recovery_c2e10.cpp (Prereq_CollectPostOrder).
// Uses canonical LP64 PrereqRecord layout matching prereq_init.cpp.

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

extern "C" PrereqRecord *g_prereqRecords;

extern "C" void __fastcall Prereq_CollectPostOrder(unsigned short recordIndex, unsigned short **outCursor) {
    unsigned short *child = g_prereqRecords[recordIndex].requiredPrereqs;
    while (*child != 0) {
        Prereq_CollectPostOrder(*child, outCursor);
        child++;
    }
    **outCursor = recordIndex;
    (*outCursor)++;
}
