// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xc2c00, 0xc2c3f) (63 bytes).
// Queue provisional symbol: provisional_sub_c2c00 (Prereq.c).
// Disables a prerequisite record for the given team if currently available,
// clears its extra flag, and refreshes the team's prerequisite state.

struct PrereqRecord {
    unsigned char unknown00[0x40];
    unsigned char hasPrereqs[9]; // +0x40..+0x48
    unsigned char canBuild[9];   // +0x49..+0x51
    unsigned char available[9];  // +0x52..+0x5a
    unsigned char extraFlags[9]; // +0x5b..+0x63
};

extern "C" {
extern PrereqRecord *g_prereqRecords;             // RVA 0x317a78
void __fastcall Prereq_RefreshTeam(unsigned char team); // RVA 0xc1ea0
}

extern "C" void __fastcall Prereq_DisableForTeam(unsigned short prereqId, unsigned char team)
{
    if (g_prereqRecords[prereqId].available[team] == 1) {
        g_prereqRecords[prereqId].available[team] = 0;
        g_prereqRecords[prereqId].extraFlags[team] = 0;
        Prereq_RefreshTeam(team);
    }
}
