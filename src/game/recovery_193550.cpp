// LP64 override for src/recovery_193550.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x193550, 0x1935f3) (163 bytes).
// Symbol: _NetSession_EnumPlayersCallback@16 (NetSession_EnumPlayersCallback).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 2586 (0x0a1a), Game_Report format "PlayerListCB : %s" (0x21137c).
// Callback invoked during player enumeration: logs status ("OK" or "FAILED" for
// sentinel ID 0xFA01), appends enumerated player entries to g_netSessionEnumPlayerList,
// or marks completion (*stateOut = 2) and invokes g_netSessionCallback on sentinel.

#include "retail_strings.h"
#include <string.h>

#pragma intrinsic(strcpy)

struct NetSessionEnumPlayerEntry {
    unsigned short playerId;
    unsigned short reserved02;
    unsigned int reserved04;
    char playerName[28];
};

extern "C" {
extern const char *g_reportFile;                        // 0x327608 (_g_reportFile)
extern int g_reportLine;                                // 0x32772c (_g_reportLine)
extern const char g_netSessionSourcePath[];             // 0x210b6c (_g_netSessionSourcePath)
extern const char g_netServerStatusOk[];                // 0x211378 (_g_netServerStatusOk, "OK")
extern const char g_netServerStatusFailed[];            // 0x211370 (_g_netServerStatusFailed, "FAILED")
extern const char g_netSessionPlayerListCbFmt[];        // 0x21137c ("PlayerListCB : %s")
extern void *g_netSessionEnumPlayerList;                // 0x314108 (_g_netSessionEnumPlayerList)
extern void (__cdecl *g_netSessionCallback)(void);      // 0x314124 (_g_netSessionCallback)

void __cdecl Game_Report(unsigned int flags, const char *fmt, ...); // 0x61c90 (_Game_Report)
void *__fastcall Game_Allocate(unsigned int size);                  // 0x26220 (@Game_Allocate@4)
void __fastcall ActivList_Append(void *list, void *entry);           // 0x195c40 (@ActivList_Append@8)

void __stdcall NetSession_EnumPlayersCallback(
    unsigned short playerId,
    const char *playerName,
    unsigned int unusedArg,
    unsigned int *stateOut)
{
    (void)unusedArg;

    const char *status = DR_STR(g_netServerStatusOk, "OK");
    g_reportFile = g_netSessionSourcePath;
    g_reportLine = 2586;
    if (playerId == 0xFA01) {
        status = DR_STR(g_netServerStatusFailed, "FAILED");
    }
    Game_Report(
        0x8000,
        DR_STR(g_netSessionPlayerListCbFmt, "PlayerListCB : %s"),
        status);

    if (playerId != 0xFA01) {
        NetSessionEnumPlayerEntry *entry =
            (NetSessionEnumPlayerEntry *)Game_Allocate(sizeof(NetSessionEnumPlayerEntry));
        entry->playerId = playerId;
        strcpy(entry->playerName, playerName);
        ActivList_Append(&g_netSessionEnumPlayerList, entry);
    } else {
        *stateOut = 2;
        if (g_netSessionCallback != 0) {
            g_netSessionCallback();
        }
    }
}
}
