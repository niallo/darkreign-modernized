#include "dr_types.h"
// Recovered from GOG 2.1.0.46 DKREIGN.EXE [0xc2d20, 0xc2e01) (225 bytes).
// Queue symbol: @Prereq_ResolveForTeam@8 (Prereq_ResolveForTeam).
// Resolves a prerequisite record ID to a team-specific equivalent if one exists:
// first preferring a distinct equivalent matching the team's side, then falling
// back to any distinct equivalent currently available to the team.

#include "team_data.h"

struct PrereqEquivalentNode {
    unsigned short prereqId;
    unsigned short reserved02;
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
    int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char available[9];
    unsigned char unknown5b[0x64 - 0x5b];
};

DR_I386_SIZE_CHECK(PrereqRecordSizeCheck, sizeof(PrereqRecord) == 0x64);

extern "C" {
extern PrereqRecord *g_prereqRecords; // RVA 0x317a78
}

static inline unsigned char Prereq_IsAvailable(unsigned short prereqId, unsigned char team) {
    return g_prereqRecords[prereqId].available[team];
}

extern "C" unsigned short __fastcall Prereq_ResolveForTeam(
    unsigned short id,
    unsigned char team
) {
    if (g_prereqRecords[id].equivalents) {
        PrereqEquivalentNode *node = g_prereqRecords[id].equivalents;
        while (node) {
            if (g_prereqRecords[node->prereqId].side == g_teamData[team].side &&
                id != node->prereqId) {
                return node->prereqId;
            }
            node = node->next;
        }
        node = g_prereqRecords[id].equivalents;
        while (node) {
            if (Prereq_IsAvailable(node->prereqId, team) &&
                id != node->prereqId) {
                return node->prereqId;
            }
            node = node->next;
        }
    }
    return id;
}
