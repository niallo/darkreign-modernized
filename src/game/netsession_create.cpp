// LP64 override for src/netsession_create.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1909c0, 0x190b49) (393 bytes).
// Provisional symbol: provisional_sub_1909c0 (Net_session.c routine at 0x1909c0).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0d];            // 0x00..0x0c
    unsigned short sessionType;            // 0x0d..0x0e (0x29d = Dark Reign ANet species)
    unsigned short currentPlayers;         // 0x0f..0x10
    unsigned short maxPlayers;             // 0x11..0x12 (8)
    unsigned short karma;                  // 0x13..0x14
    unsigned short flags;                  // 0x15..0x16
    char sessionName[0x20];                // 0x17..0x36 (lea eax, [esp+0x33] before add esp, 0xc -> [esp+0x27] = session + 0x17)
    unsigned char reservedAfterName[0x0a]; // 0x37..0x40
    U32 passwordChecksum;                  // 0x41..0x44
    unsigned char reservedMid[0x0a];       // 0x45..0x4e
    U32 extraFlags;                        // 0x4f..0x52 (0)
    unsigned char tail[0x0d];              // 0x53..0x5f
};
#pragma pack(pop)

struct NetSessionConfig {
    U32 words[31]; // 0x7c (124) bytes copied from 0x210ad0 to 0x313f28
};

extern "C" {
#ifndef DR_PORT_NATIVE
unsigned int __cdecl strlen(const char *str);
#endif
#pragma intrinsic(strlen)
#ifndef DR_PORT_NATIVE

__declspec(dllimport) char *__cdecl strncpy(char *dst, const char *src, unsigned int count); // 0x3686e4
#endif
U32 __fastcall BlockChecksum(const void *data, unsigned int length);                         // 0x0153d0
void __fastcall NetSlot_Claim(int slot);                                                     // 0x18fff0
void __fastcall NetSlot_SetPlayerId(int slot, NetPlayerId playerId);                         // 0x190360

extern const char g_netSessionSourcePath[]; // 0x210b6c
extern char g_netSessionPlayerList[];       // 0x3140e8
NetPlayerId g_netSessionHostId = {};      // 0x314118
extern int g_expansionInstalled;            // 0x34d6f4
extern int g_hasExpansionCd;                // 0x34d6f8

extern const char g_netSessionCreatingFmt[];                    // 0x210bb4 ("Creating Session : %s")
extern const NetSessionConfig g_netSessionDefaultConfig;        // 0x210ad0 (124-byte default config)
extern NetSessionConfig g_netSessionConfig;                     // 0x313f28 (124-byte active config)
extern int g_netSessionInfoReceived;                            // 0x313fa4
NetPlayerId g_netSessionLocalPlayerId = {};                   // 0x313fb8
extern int g_netSessionState;                                   // 0x314120

void __fastcall ActivList_Clear(void *list);                    // 0x195be0
void __fastcall ActivList_Init(void *list);                     // 0x195bb0
int __fastcall NetSession_Connect(NetSessionDescriptor *desc);  // 0x193200
void __fastcall NetSlot_ResetAll(void);                         // 0x18fe70
void __fastcall NetSlot_SetConsoleSlot(int slot);               // 0x1902f0
void __fastcall NetSlot_SetExpansionState(int slot, int state); // 0x190430
void __fastcall NetSlot_ResetLocalPlayerInfo(void);             // 0x18ff40
void __fastcall NetSlot_SetLocalPlayerId(NetPlayerId playerId); // 0x1907b0
int __fastcall NetSlot_SetLocalExpansionStatus(int state);      // 0x1907e0
}

extern "C" int __fastcall NetSession_Create(
    const char *sessionName,
    int isHost,
    int isLobbySession,
    const char *password) {
    NetSessionDescriptor session;
    int connected;

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 195;
    Game_Report(
        32768,
        DR_STR(g_netSessionCreatingFmt, "Creating Session : %s"),
        sessionName);

    strncpy(session.sessionName, sessionName, 32);

    session.passwordChecksum = BlockChecksum(password, strlen(password));
    session.sessionType = 0x29d;
    session.maxPlayers = 8;
    session.extraFlags = 0;
    session.flags = (unsigned short)((isLobbySession ? 0x18 : 0) | (isHost ? 0 : 0x10) | 0x41);

    ActivList_Clear(g_netSessionPlayerList);
    ActivList_Init(g_netSessionPlayerList);

    g_netSessionHostId = 0;
    g_netSessionInfoReceived = 1;
    g_netSessionState = 0;
    g_netSessionConfig = g_netSessionDefaultConfig;

    connected = NetSession_Connect(&session);
    if (!connected) {
        return 0;
    }

    if (isHost) {
        int expansionStatus;

        NetSlot_ResetAll();
        NetSlot_SetConsoleSlot(0);
        NetSlot_Claim(0);
        NetSlot_SetPlayerId(0, g_netSessionLocalPlayerId);
        if (g_hasExpansionCd && g_expansionInstalled) {
            expansionStatus = 2;
        } else {
            expansionStatus = (g_expansionInstalled != 0) ? 1 : 0;
        }
        NetSlot_SetExpansionState(0, expansionStatus);

        NetSlot_ResetLocalPlayerInfo();
        NetSlot_SetLocalPlayerId(g_netSessionLocalPlayerId);
        if (g_hasExpansionCd && g_expansionInstalled) {
            expansionStatus = 2;
        } else {
            expansionStatus = (g_expansionInstalled != 0) ? 1 : 0;
        }
        return NetSlot_SetLocalExpansionStatus(expansionStatus);
    }

    return connected;
}
