/*
 * RVA 0xc23e0 (33 B), profile vc42-squad
 * Queue symbol: provisional_sub_c23e0
 */

struct PrereqRecord {
    unsigned char reserved[0x5b];
    unsigned char teamState[9];
};

extern "C" {
extern PrereqRecord *g_prereqRecords;
}

extern "C" unsigned char __fastcall Prereq_GetTeamState(unsigned short prereqId, unsigned char teamIndex)
{
    return g_prereqRecords[prereqId].teamState[teamIndex];
}
