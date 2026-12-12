// LP64 override for src/prereq_c2c40.cpp (Prereq_IsSatisfiedBy, RVA 0xc2c40).
// Uses canonical LP64 PrereqRecord layout matching port/overrides/prereq_init.cpp
// so g_prereqRecords[id].equivalents resolves side-equivalent factories
// (e.g. Imperium Barracks <-> Freedom Guard Barracks).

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
extern PrereqRecord *g_prereqRecords; // RVA 0x317a78
}

extern "C" unsigned char __fastcall Prereq_IsSatisfiedBy(
    unsigned short id,
    unsigned char /*team*/,
    unsigned short candidateId
) {
    if (id == candidateId)
        return 1;

    PrereqEquivalentNode *node = g_prereqRecords[id].equivalents;
    if (!node)
        return 0;
    do {
        if (node->prereqId == candidateId)
            return 1;
        node = node->next;
    } while (node);
    return 0;
}
