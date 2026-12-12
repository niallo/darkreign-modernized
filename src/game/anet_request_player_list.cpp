// LP64 override for src/anet_request_player_list.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1916f0, 0x19178e) (158 bytes).
// Queue symbol: @Anet_RequestPlayerList_1916f0@8 -> semantic name: Anet_RequestPlayerList.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), lines 841 (0x349) and 847 (0x34f).
// Caller evidence: direct near-calls at 0x16376d, 0x1637b6 (timeout 5000 ms) and 0x172b05 (timeout 2000 ms),
// passing ECX = NetSessionDescriptor *session, EDX = timeout, returning void.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

typedef unsigned int U32;

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0d];            // 0x00..0x0c
    unsigned short sessionType;            // 0x0d..0x0e
    unsigned short currentPlayers;         // 0x0f..0x10
    unsigned short maxPlayers;             // 0x11..0x12
    unsigned short karma;                  // 0x13..0x14
    unsigned short flags;                  // 0x15..0x16
    char sessionName[0x20];                // 0x17..0x36
    unsigned char reservedAfterName[0x0a]; // 0x37..0x40
    U32 passwordChecksum;                  // 0x41..0x44
    unsigned char reservedMid[0x0a];       // 0x45..0x4e
    U32 extraFlags;                        // 0x4f..0x52
    unsigned char tail[0x0c];              // 0x53..0x5e (total 0x5f = 95 bytes)
};
#pragma pack(pop)

typedef int (__stdcall *NetSession_EnumPlayersCallbackFn)(
    unsigned short playerId,
    char *playerName,
    long flags,
    void *context);

extern "C" {
extern void *net_context_20f4f0;                          // 0x20f4f0
extern int g_netSessionPlayerEnumStatus;                  // 0x210b50
extern const char g_netSessionSourcePath[];               // 0x210b6c
extern const char g_netSessionDpEnumPlayersFailedFmt[];   // 0x210de0 ("dpEnumPlayers failed: error [%d]")
extern const char g_netSessionSearchingPlayersFmt[];      // 0x210e68 ("Searching for players in %s")
extern char g_netSessionEnumPlayerList[];                 // 0x314108

void __fastcall ActivList_Init(void *list);               // 0x195bb0
void __fastcall ActivList_Clear(void *list);              // 0x195be0
int __stdcall NetSession_EnumPlayersCallback(
    unsigned short playerId,
    char *playerName,
    long flags,
    void *context);                                       // 0x193550
int __cdecl dpEnumPlayers(
    void *dp,
    NetSessionDescriptor *session,
    NetSession_EnumPlayersCallbackFn callback,
    void *context,
    long timeout);                                        // 0x19f862 (anet2.dll!dpEnumPlayers)

void __fastcall Anet_RequestPlayerList(NetSessionDescriptor *session, long timeout) {
    int err;

    ActivList_Clear(g_netSessionEnumPlayerList);
    ActivList_Init(g_netSessionEnumPlayerList);

    g_netSessionPlayerEnumStatus = 0;

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 841;
    Game_Report(
        4096,
        DR_STR(g_netSessionSearchingPlayersFmt, "Searching for players in %s"),
        session->sessionName);

    err = dpEnumPlayers(
        net_context_20f4f0,
        session,
        NetSession_EnumPlayersCallback,
        &g_netSessionPlayerEnumStatus,
        timeout);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 847;
        Game_Report(
            1,
            DR_STR(g_netSessionDpEnumPlayersFailedFmt, "dpEnumPlayers failed: error [%d]"),
            err);
        g_netSessionPlayerEnumStatus = 2;
    }
}
}
