// Recovered from GOG 2.1.0.46 DKREIGN.EXE [0xc1ea0, 0xc2061) (449 bytes).
// Queue symbol: @Prereq_RefreshTeam@4 (Prereq_RefreshTeam).
// Recomputes per-team prerequisite and buildability flags across all prerequisite records
// when the prerequisite system is enabled.

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short reserved02;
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
extern unsigned char g_prereqEnabled; // RVA 0x1fa66c
extern int g_prereqRecordCount;       // RVA 0x317a74
extern PrereqRecord *g_prereqRecords; // RVA 0x317a78
}

static inline unsigned char Prereq_TeamHasType(unsigned short id, unsigned char team) {
    if (g_prereqRecords[id].unitCount[team] > 0)
        return 1;
    PrereqEquivalentNode *node = g_prereqRecords[id].equivalents;
    while (node) {
        if (g_prereqRecords[node->prereqId].unitCount[team] > 0)
            return 1;
        node = node->next;
    }
    return 0;
}

extern "C" void __fastcall Prereq_RefreshTeam(unsigned char team) {
    unsigned char allMet;
    int i;
    unsigned short *list;

    if (g_prereqEnabled) {
        for (i = 1; i < g_prereqRecordCount; i++) {
            g_prereqRecords[i].canBuild[team] = 0;
            g_prereqRecords[i].hasPrereqs[team] = 0;

            allMet = 1;
            list = g_prereqRecords[i].requiredPrereqs;
            while (*list != 0) {
                if (!Prereq_TeamHasType(*list, team)) {
                    allMet = 0;
                    break;
                }
                list++;
            }

            if (allMet) {
                g_prereqRecords[i].hasPrereqs[team] = 1;
                list = g_prereqRecords[i].producerPrereqs;
                while (*list != 0) {
                    if (Prereq_TeamHasType(*list, team)) {
                        g_prereqRecords[i].canBuild[team] = 1;
                        break;
                    }
                    list++;
                }
            }
        }
    }
}
