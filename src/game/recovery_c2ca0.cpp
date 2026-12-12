// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0xc2ca0, 0xc2d16) (118 bytes).
// Queue symbol: provisional_sub_c2ca0.
// Prereq.c: returns 1 if `team` currently owns at least one instance of
// `prereqId` or any prerequisite alias in `g_prereqRecords[prereqId].aliasList`,
// otherwise returns 0.

struct PrereqAliasNode {
    unsigned short prereqId;
    unsigned short pad02;
    PrereqAliasNode *next;
};

struct PrereqRecord {
    unsigned char unknown00[0x18];
    PrereqAliasNode *aliasList; // +0x18
    int count[9];               // +0x1c..+0x3f
    unsigned char flags[0x24];  // +0x40..+0x63
};

extern "C" {
extern PrereqRecord *g_prereqRecords; // RVA 0x317a78

unsigned char __fastcall Prereq_TeamHasTypeOrAlias(unsigned short prereqId, unsigned char team) {
    if (g_prereqRecords[prereqId].count[team] > 0) {
        return 1;
    }

    PrereqAliasNode *node = g_prereqRecords[prereqId].aliasList;
    if (node == 0) {
        return 0;
    }

    do {
        if (g_prereqRecords[node->prereqId].count[team] > 0) {
            return 1;
        }
        node = node->next;
    } while (node != 0);

    return 0;
}
}
