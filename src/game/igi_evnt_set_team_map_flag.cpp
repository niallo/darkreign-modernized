// Port LP64 override for src/igi_evnt_set_team_map_flag.cpp.
// Uses canonical LP64 g_teamData[team].unknown210 + 0x30/0x34/0x38 (i386 +0x240..+0x248)
// instead of a 32-bit 0x274-byte local TeamMapFlagView struct.
#include "team_data.h"

extern "C" {
extern int g_viewTeam;                // RVA 0x34d664
extern void *g_msgFlagMap;            // RVA 0x318458

unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relation); // RVA 0x1a80
const char *__fastcall provisional_sub_23d0(int team); // RVA 0x23d0
void __cdecl Effect_PlayFormattedAt(void *msgDef, int x, int y, ...); // RVA 0x639e0

void __fastcall IgiEvnt_SetTeamMapFlag(int team, int flagActive, int flagX, int flagY) {
    *reinterpret_cast<int *>(g_teamData[team].unknown210 + 0x30) = flagActive;
    *reinterpret_cast<int *>(g_teamData[team].unknown210 + 0x34) = flagX;
    *reinterpret_cast<int *>(g_teamData[team].unknown210 + 0x38) = flagY;

    if (flagActive && Team_HasMutualRelationship(team, g_viewTeam, 4)) {
        Effect_PlayFormattedAt(g_msgFlagMap, flagX, flagY, provisional_sub_23d0(team));
    }
}
}
