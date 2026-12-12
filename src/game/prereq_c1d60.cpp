// Recovered from GOG 2.1.0.46 DKREIGN.EXE [0xc1d60, 0xc1e31) (209 bytes).
// Queue symbol: @provisional_sub_c1d60@0 (bound alias: @Prereq_Close@0).
// Shuts down the prerequisite subsystem: frees per-record prerequisite lists,
// frees all equivalence-group linked list nodes, frees both top-level tables,
// and clears g_prereqEnabled.

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short side;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    void *typePtr;
    unsigned char unknown08[0x0c - 0x08];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqEquivalentNode *equivalents;
    int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char unknown52[0x64 - 0x52];
};

extern "C" {
extern unsigned char g_prereqEnabled;              // RVA 0x1fa66c
extern int g_prereqEquivGroupCount;                // RVA 0x317a5c
PrereqEquivalentNode **g_prereqEquivGroups = {}; // RVA 0x317a60
extern int g_prereqRecordCount;                    // RVA 0x317a74
extern PrereqRecord *g_prereqRecords;              // RVA 0x317a78

void __fastcall Game_FreeSlot(void *slot);
}

extern "C" void __fastcall Prereq_Close() {
    int i;
    PrereqEquivalentNode *node;
    PrereqEquivalentNode *next;

    if (g_prereqEnabled) {
        for (i = 1; i < g_prereqRecordCount; i++) {
            Game_FreeSlot(&g_prereqRecords[i].requiredPrereqs);
            Game_FreeSlot(&g_prereqRecords[i].directPrereqs);
            Game_FreeSlot(&g_prereqRecords[i].producerPrereqs);
        }

        for (i = 0; i < g_prereqEquivGroupCount; i++) {
            node = g_prereqEquivGroups[i];
            if (node != 0) {
                next = node->next;
                while (node != 0) {
                    Game_FreeSlot(&node);
                    node = next;
                    if (next != 0)
                        next = next->next;
                }
            }
        }

        Game_FreeSlot(&g_prereqEquivGroups);
        Game_FreeSlot(&g_prereqRecords);
        g_prereqEnabled = 0;
    }
}
