#include "dr_types.h"
// Clean-room recovery of 0xc2350..0xc23b0 (96 B) from GOG 2.1.0.46 DKREIGN.EXE
// under vc42-squad:
// - 0xc2350 (96 B): @Prereq_GetUnitCount@8 (queue provenance: @provisional_sub_c2350@8)
//
// Returns the total unit count for a prerequisite record and team. When the
// record has no equivalents list (+0x18 == NULL), returns its own
// unitCount[team] (+0x1c + team*4). Otherwise sums unitCount[team] across
// every node in the singly linked equivalents list.

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short reserved02;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char reserved01[3];
    void *type;
    unsigned char side;
    unsigned char reserved09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqEquivalentNode *equivalents;
    int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

DR_I386_SIZE_CHECK(DR_PrereqRecordSizeCheck, sizeof(PrereqRecord) == 0x64);

extern "C" {
extern PrereqRecord *g_prereqRecords; // RVA 0x317a78
}

// RVA 0xc2350 (96 B): @Prereq_GetUnitCount@8 (queue provenance: @provisional_sub_c2350@8)
extern "C" int __fastcall Prereq_GetUnitCount(unsigned short id, unsigned char team) {
    int count = 0;
    PrereqEquivalentNode *node = g_prereqRecords[id].equivalents;
    if (node == 0) {
        return g_prereqRecords[id].unitCount[team];
    }
    while (node != 0) {
        count += g_prereqRecords[node->prereqId].unitCount[team];
        node = node->next;
    }
    return count;
}
