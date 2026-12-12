// LP64 override for src/recovery_193750.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x193750, 0x193804) (180 bytes).
// Queue symbol: _NetSession_EnumPlayersCallback (stdcall callback, 16-byte arg cleanup).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 2717 (0xa9d).
// Caller evidence: 0x191196 pushes 0x593750 as the dpEnumPlayers callback.
// Allocates a 36-byte NetSessionPlayerEntry for each valid player ID (ignoring 0xfa01 / dp_ID_NONE),
// copies up to 16 bytes of the player name, logs via Game_Report, appends the entry to
// g_netSessionPlayerList, tracks the lowest player ID as g_netSessionHostId, and records
// g_netSessionEnumLocalPlayerId when (flags & 1) > 0.

#include "game_report.h"
#include "retail_strings.h"

struct NetSessionPlayerEntry {
    unsigned short id;        // +0x00
    unsigned short pad02;     // +0x02
    unsigned int flags;      // +0x04
    char name[16];            // +0x08
    unsigned char tail[12];   // +0x18..+0x23 (total 0x24 = 36 bytes)
};

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) char *__cdecl strncpy(char *dst, const char *src, unsigned int count);
#endif

void *__fastcall Game_Allocate(unsigned int size);                          // 0x26220
void __fastcall ActivList_Append(void *list, void *item);                   // 0x195c40

extern const char g_netSessionSourcePath[];                                 // 0x210b6c
extern const char g_netSessionEnumPlayerAddedFmt[];                         // 0x2113a4 ("Player Added to session (%d) %s")

extern unsigned short g_netSessionEnumLocalPlayerId;                        // 0x313fe0
extern unsigned short g_netSessionEnumLowestPlayerId;                       // 0x313fe4
extern unsigned char g_netSessionPlayerList[];                              // 0x3140e8
extern unsigned short g_netSessionHostId;                                   // 0x314118

void __stdcall NetSession_EnumPlayersAddCallback(
    unsigned short playerId,
    const char *playerName,
    long flags,
    void *context) {
    NetSessionPlayerEntry *entry;

    (void)context;
    if (playerId == 0xfa01) {
        return;
    }

    entry = (NetSessionPlayerEntry *)Game_Allocate(sizeof(NetSessionPlayerEntry));
    entry->id = playerId;
    entry->flags = 0;
    strncpy(entry->name, playerName, 16);

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2717;
    Game_Report(
        0x8000,
        DR_STR(g_netSessionEnumPlayerAddedFmt, "Player Added to session (%d) %s"),
        entry->id,
        entry->name);

    ActivList_Append(g_netSessionPlayerList, entry);

    if (g_netSessionEnumLowestPlayerId == 0xfa01 || playerId < g_netSessionEnumLowestPlayerId) {
        g_netSessionHostId = playerId;
        g_netSessionEnumLowestPlayerId = playerId;
    }

    if ((flags & 1) > 0) {
        g_netSessionEnumLocalPlayerId = playerId;
    }
}
}
