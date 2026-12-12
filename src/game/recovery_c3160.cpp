/*
 * RVA 0xc3160 (27 B), profile vc42-squad
 * Queue / legacy binding symbol: @provisional_sub_c3160@4
 */

extern "C" {
extern int g_prereqRecordCount;
}

extern "C" unsigned char __fastcall Prereq_IsValidId(unsigned short prereqId)
{
    if (prereqId >= 1 && (int)prereqId < g_prereqRecordCount) {
        return 1;
    }
    return 0;
}
