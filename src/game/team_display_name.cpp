// GOG DKREIGN.EXE decoded RVA 0x23d0. Original name unknown.
// Callers supply team index in ECX and consume a string pointer in EAX;
// no stack arguments or callee cleanup. Network names remain provisional.
#include "team_data.h"
extern "C" {
int __fastcall NetSession_IsActive();
int __fastcall NetSlot_ForTeam(int);
int __fastcall NetSlot_IsPlayer(int);
const char *__fastcall NetSlot_GetPlayerName(int);
const char *__fastcall Text_LookUp(const char *, int, const char *);
extern const char *g_errorFile;
extern int g_errorLine;
unsigned __cdecl Game_Error(int, const char *, ...);
extern const char retail_1c2694[], retail_1c2698[], retail_1c26a8[], retail_1c26ac[];
extern const char retail_1c26bc[], retail_1c26c0[], retail_1c26d4[], retail_1c26f8[];
extern const char g_tacticsPlayerName[];

const char *__fastcall provisional_sub_23d0(int team) {
    if (NetSession_IsActive() && NetSlot_IsPlayer(NetSlot_ForTeam(team)))
        return NetSlot_GetPlayerName(NetSlot_ForTeam(team));
    switch (g_teamData[team].type) {
    case 0:
        return Text_LookUp(retail_1c2698, 1, retail_1c2694);
    case 1:
        if (NetSession_IsActive())
            return Text_LookUp(retail_1c26ac, 1, retail_1c26a8);
        return g_tacticsPlayerName;
    case 2:
        return Text_LookUp(retail_1c26c0, 1, retail_1c26bc);
    default:
        g_errorFile = retail_1c26d4;
        g_errorLine = 452;
        return reinterpret_cast<const char *>(Game_Error(4, retail_1c26f8));
    }
}
}
