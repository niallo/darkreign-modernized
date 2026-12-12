// LP64 override for src/netsession_init_host.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x190ff0, 0x1910a6) (182 bytes).
// Provisional symbol: sub_190ff0 (Net_session.c routine at 0x190ff0).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// sharing globals and helpers with NetSession_Create (0x1909c0) and NetSession_Join (0x190b50).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

struct NetSessionConfig {
    U32 words[31]; // 0x7c (124) bytes copied from 0x210ad0 to 0x313f28
};

#pragma pack(push, 1)
struct NetAddress {
    U32 low;
    U32 high;
    unsigned short tail;
};
#pragma pack(pop)

struct NetSessionPlayer {
    NetPlayerId playerId;
    unsigned short reserved;
    U32 state;
    char name[16];
    NetAddress address;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);                                   // 0x26220 (@Game_Allocate@4)
#ifndef DR_PORT_NATIVE
__declspec(dllimport) char *__cdecl strncpy(char *dst, const char *src, unsigned int count); // 0x3686e4 (__imp__strncpy)
#endif

extern const NetSessionConfig g_netSessionDefaultConfig; // 0x210ad0 (_g_netSessionDefaultConfig)
extern NetSessionConfig g_netSessionConfig;              // 0x313f28 (_g_netSessionConfig)
extern int g_netSessionInfoReceived;                     // 0x313fa4 (_g_netSessionInfoReceived)
extern NetPlayerId g_netSessionLocalPlayerId;            // 0x313fb8 (_g_netSessionLocalPlayerId)
extern char g_netSessionLocalPlayerName[];               // 0x313fc0 (unbound; provisional name)
extern char g_netSessionPlayerList[];                    // 0x3140e8 (_g_netSessionPlayerList)
extern int g_netSessionLocked;                           // 0x314104 (_g_netSessionLocked)
extern NetPlayerId g_netSessionHostId;                   // 0x314118 (_g_netSessionHostId)
extern int g_netSessionState;                            // 0x314120 (_g_netSessionState)

void __fastcall NetSlot_ResetAll(void);                             // 0x18fe70 (@NetSlot_ResetAll@0)
void __fastcall NetSlot_ResetLocalPlayerInfo(void);                 // 0x18ff40 (@NetSlot_ResetLocalPlayerInfo@0)
void __fastcall NetSlot_Claim(int slot);                            // 0x18fff0 (@NetSlot_Claim@4)
void __fastcall NetSlot_SetConsoleSlot(int slot);                   // 0x1902f0 (@NetSlot_SetConsoleSlot@4)
void __fastcall NetSlot_SetPlayerId(int slot, NetPlayerId playerId); // 0x190360 (@NetSlot_SetPlayerId@8)
void __fastcall NetSlot_SetGroup(int slot, int group);              // 0x190560 (@NetSlot_SetGroup@8)
void __fastcall NetSlot_SetLocalPlayerId(NetPlayerId playerId);     // 0x1907b0 (@NetSlot_SetLocalPlayerId@4)
void __fastcall NetSlot_SetLocalGroup(int group);                   // 0x190860 (unbound; provisional sub_190860)
void __fastcall ActivList_Append(void *list, NetSessionPlayer *record); // 0x195c40 (@ActivList_Append@8)
}

extern "C" void __fastcall NetSession_InitHost(void) {
    g_netSessionHostId = 0;
    g_netSessionState = 0;
    g_netSessionInfoReceived = 1;
    g_netSessionLocked = 0;
    g_netSessionConfig = g_netSessionDefaultConfig;

    NetSlot_ResetAll();
    NetSlot_SetConsoleSlot(0);
    NetSlot_Claim(0);
    NetSlot_SetPlayerId(0, 0);
    NetSlot_SetGroup(0, 1);

    NetSlot_ResetLocalPlayerInfo();
    NetSlot_SetLocalPlayerId(0);
    NetSlot_SetLocalGroup(1);

    g_netSessionLocalPlayerId = 0;

    NetSessionPlayer *player = (NetSessionPlayer *)Game_Allocate(sizeof(NetSessionPlayer));
    player->playerId = g_netSessionLocalPlayerId;
    strncpy(player->name, g_netSessionLocalPlayerName, 16);
    ActivList_Append(g_netSessionPlayerList, player);
}
