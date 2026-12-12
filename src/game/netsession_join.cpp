// LP64 override for src/netsession_join.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x190b50, 0x190d01) (433 bytes).
// Provisional symbol: provisional_sub_190b50 (Net_session.c routine at 0x190b50).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

#pragma intrinsic(strlen)

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

#pragma pack(push, 1)
struct NetSessionInfo {
    unsigned char unknown_00[0x15];
    unsigned char flags;
    unsigned char unknown_16[0x2b];
    U32 passwordChecksum;
};
#pragma pack(pop)

struct NetSessionConfig {
    U32 words[31]; // 124 bytes (0x7c), copied via 31-dword aggregate assignment
};

extern "C" {
U32 __fastcall BlockChecksum(const char *data, unsigned int length); // 0x153d0
int __fastcall NetSlot_FindPlayerSlot(NetPlayerId playerId);         // 0x1901d0
extern const char g_netSessionSourcePath[];                          // 0x210b6c
extern char g_netSessionPlayerList[];                                // 0x3140e8
extern NetPlayerId g_netSessionHostId;                               // 0x314118
extern int g_expansionInstalled;                                     // 0x34d6f4
extern int g_hasExpansionCd;                                         // 0x34d6f8

int __fastcall NetSlot_IsPlayer(int slot);                           // 0x18ff00
int __fastcall NetSlot_GetConsoleSlot();                             // 0x190300

extern NetSessionConfig g_netSessionDefaultConfig;                   // 0x210ad0
extern NetSessionConfig g_netSessionConfig;                          // 0x313f28
extern int g_netSessionInfoReceived;                                 // 0x313fa4
extern NetPlayerId g_netSessionLocalPlayerId;                        // 0x313fb8
extern int g_netSessionState;                                        // 0x314120

extern const char g_netSessionJoinLogMsg[];                          // 0x210c44
extern const char g_netSessionPasswordIncorrectMsg[];                // 0x210c30
extern const char g_netSessionNoAssignedSlotMsg[];                   // 0x210bf0
extern const char g_netSessionAssignedSlotFmt[];                     // 0x210bcc

void __fastcall ActivList_Clear(void *list);                         // 0x195be0
void __fastcall ActivList_Init(void *list);                          // 0x195bb0
void __fastcall NetSlot_SetConsoleSlot(int slot);                    // 0x1902f0
void __fastcall NetSlot_ResetAll();                                  // 0x18fe70
int __fastcall NetSession_Connect(NetSessionInfo *session);          // 0x193200
void __fastcall NetSlot_ResetLocalPlayerInfo();                      // 0x18ff40
void __fastcall NetSlot_SetLocalPlayerId(NetPlayerId playerId);      // 0x1907b0
void __fastcall NetSlot_SetLocalExpansionStatus(int status);         // 0x1907e0
int __fastcall NetSlot_BroadcastLocalPlayerInfo();                   // 0x190340
}

extern "C" int __fastcall NetSession_Join(NetSessionInfo *session, const char *password) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 255;
    Game_Report(32768, DR_STR(g_netSessionJoinLogMsg, "NET_SESSION_join"));

    U32 expectedChecksum = session->passwordChecksum;
    if (expectedChecksum != 0) {
        if (BlockChecksum(password, strlen(password)) != expectedChecksum) {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 264;
            Game_Report(32768, DR_STR(g_netSessionPasswordIncorrectMsg, "Password incorrect"));
            return 0;
        }
    }

    ActivList_Clear(g_netSessionPlayerList);
    ActivList_Init(g_netSessionPlayerList);

    g_netSessionHostId = 0;
    g_netSessionInfoReceived = 0;
    g_netSessionState = 0;
    g_netSessionConfig = g_netSessionDefaultConfig;
    g_netSessionLocalPlayerId = 0xfa01;
    NetSlot_SetConsoleSlot(-1);

    if (!(session->flags & 0x18)) {
        NetSlot_ResetAll();
        g_netSessionConfig = g_netSessionDefaultConfig;
    }

    int connected = NetSession_Connect(session);
    if (!connected) {
        return 0;
    }

    if (!(session->flags & 0x18)) {
        if (NetSlot_IsPlayer(0) && NetSlot_GetConsoleSlot() == -1) {
            int slot = NetSlot_FindPlayerSlot(g_netSessionLocalPlayerId);
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            if (slot == -1) {
                g_reportLine = 317;
                Game_Report(2, DR_STR(g_netSessionNoAssignedSlotMsg, "Have received session information but there is no assigned slot"));
            } else {
                g_reportLine = 321;
                Game_Report(32768, DR_STR(g_netSessionAssignedSlotFmt, "Console has been assigned slot %d"), slot);
                NetSlot_SetConsoleSlot(slot);
            }
        }

        NetSlot_ResetLocalPlayerInfo();
        NetSlot_SetLocalPlayerId(g_netSessionLocalPlayerId);

        int expansionStatus;
        if (g_hasExpansionCd && g_expansionInstalled) {
            expansionStatus = 2;
        } else {
            expansionStatus = (g_expansionInstalled != 0) ? 1 : 0;
        }
        NetSlot_SetLocalExpansionStatus(expansionStatus);

        return NetSlot_BroadcastLocalPlayerInfo();
    }

    return connected;
}
