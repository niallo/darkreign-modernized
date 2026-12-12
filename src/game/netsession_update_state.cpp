// LP64 override for src/netsession_update_state.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1910c0, 0x1914b7) (1015 bytes).
// Provisional symbol: provisional_sub_1910c0 -> semantic name: NetSession_Thaw.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// lines 571..684 (0x23b..0x2ac).
// Caller evidence: Tactics.c command-line launch handler (0xd9ec) calls 0x1910c0 after
// checking _access("freeze.dat", 0) == 0 to attach to a frozen ActiveNet session.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

typedef unsigned short NetPlayerId;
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

struct NetSessionConfig {
    unsigned int flags;                   // +0x00 (0x313f28)
    char mapName[13];                      // +0x04 (0x313f2c)
    unsigned char reserved[0x0b];          // +0x11..+0x1b
    NetSessionDescriptor sessionDesc;      // +0x1c..+0x7a (0x313f44)
    unsigned char pad;                     // +0x7b (total 0x7c = 124 bytes)
};
#pragma pack(pop)

extern "C" {
char *__cdecl strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

__declspec(dllimport) int __cdecl _unlink(const char *path); // 0x36872c

int __fastcall Net_Init(int topology);                       // 0x18c3f0
void __fastcall Net_Done(void);                              // 0x18c9a0
void __fastcall ActivList_Clear(void *list);                 // 0x195be0
void __fastcall ActivList_Init(void *list);                  // 0x195bb0

void __fastcall NetSlot_ResetAll(void);                      // 0x18fe70
int __fastcall NetSlot_IsPlayer(int slot);                   // 0x18ff00
void __fastcall NetSlot_ResetLocalPlayerInfo(void);          // 0x18ff40
void __fastcall NetSlot_Claim(int slot);                     // 0x18fff0
int __fastcall NetSlot_FindPlayerSlot(NetPlayerId playerId); // 0x1901d0
void __fastcall NetSlot_SetConsoleSlot(int slot);            // 0x1902f0
int __fastcall NetSlot_GetConsoleSlot(void);                 // 0x190300
int __fastcall NetSlot_BroadcastLocalPlayerInfo(void);       // 0x190340
void __fastcall NetSlot_SetPlayerId(int slot, NetPlayerId playerId); // 0x190360
void __fastcall NetSlot_SetExpansionState(int slot, int state);      // 0x190430
void __fastcall NetSlot_SetLocalPlayerId(NetPlayerId playerId);      // 0x1907b0
void __fastcall NetSlot_SetLocalExpansionStatus(int status);         // 0x1907e0

void __cdecl NetSession_EnumPlayersCallback(
    NetPlayerId playerId,
    char *name,
    long flags,
    void *context); // 0x193750

int __cdecl dpGetSessionDesc(
    void *dp,
    NetSessionDescriptor *desc,
    int *size); // 0x19f84a

int __cdecl dpGetPlayerName(
    void *dp,
    NetPlayerId playerId,
    char *nameBuf,
    int bufLen); // 0x19f85c

int __cdecl dpEnumPlayers(
    void *dp,
    NetSessionDescriptor *sessionDesc,
    void (__cdecl *callback)(NetPlayerId, char *, long, void *),
    void *context,
    long timeout); // 0x19f862

extern void *net_context_20f4f0;                         // 0x20f4f0
extern const NetSessionConfig g_netSessionDefaultConfig; // 0x210ad0
extern NetSessionConfig g_netSessionConfig;              // 0x313f28
extern int g_netSessionInfoReceived;                     // 0x313fa4
extern NetPlayerId g_netSessionLocalPlayerId;            // 0x313fb8
extern char g_netSessionLocalPlayerName[];               // 0x313fc0
extern NetPlayerId g_netSessionEnumLocalPlayerId;        // 0x313fe0
extern NetPlayerId g_netSessionEnumLowestPlayerId;       // 0x313fe4
extern char g_netSessionPlayerList[];                    // 0x3140e8
extern NetPlayerId g_netSessionHostId;                   // 0x314118
extern int g_netSessionState;                            // 0x314120
extern int g_expansionInstalled;                         // 0x34d6f4
extern int g_hasExpansionCd;                             // 0x34d6f8

extern const char g_netSessionFreezeFileName[];            // 0x20fb40
extern const char g_netSessionSourcePath[];                // 0x210b6c
extern const char g_netSessionAssignedSlotFmt[];           // 0x210bcc
extern const char g_netSessionNoAssignedSlotMsg[];         // 0x210bf0
extern const char g_netSessionHostMachineMsg[];            // 0x210d70
extern const char g_netSessionWelcomeFmt[];                // 0x210d8c
extern const char g_netSessionNoConsoleNameMsg[];          // 0x210da4
extern const char g_netSessionNoConsoleIdMsg[];            // 0x210dc8
extern const char g_netSessionDpEnumPlayersFailedFmt[];    // 0x210de0
extern const char g_netSessionDpGetSessionDescFailedMsg[]; // 0x210e04
extern const char g_netSessionDeleteFreezeErrorMsg[];      // 0x210e28

int __fastcall NetSession_Thaw(void) {
    int descSize;
    NetSessionDescriptor desc;
    char playerName[256];
    int err;

    if (!Net_Init(5)) {
        return 0;
    }

    if (_unlink(DR_STR(g_netSessionFreezeFileName, "freeze.dat")) != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 571;
        Game_Report(2, DR_STR(g_netSessionDeleteFreezeErrorMsg, "Error deleting \"freeze.dat\""));
    }

    ActivList_Clear(g_netSessionPlayerList);
    ActivList_Init(g_netSessionPlayerList);

    descSize = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &descSize);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 585;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedMsg, "dpGetSessionDesc failed: error [%d]"),
            err);
        return 0;
    }

    g_netSessionEnumLowestPlayerId = 0xfa01;
    g_netSessionEnumLocalPlayerId = 0xfa01;
    err = dpEnumPlayers(net_context_20f4f0, 0, NetSession_EnumPlayersCallback, 0, 1750);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 598;
        Game_Report(
            1,
            DR_STR(g_netSessionDpEnumPlayersFailedFmt, "dpEnumPlayers failed: error [%d]"),
            err);
        Net_Done();
        return 0;
    }

    if (g_netSessionEnumLocalPlayerId == 0xfa01) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 605;
        Game_Report(1, DR_STR(g_netSessionNoConsoleIdMsg, "Did not find console ID"));
        Net_Done();
        return 0;
    }

    if (dpGetPlayerName(net_context_20f4f0, g_netSessionEnumLocalPlayerId, playerName, 256) != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 613;
        Game_Report(1, DR_STR(g_netSessionNoConsoleNameMsg, "Could not determine console name"));
        Net_Done();
        return 0;
    }

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 618;
    Game_Report(0x8000, DR_STR(g_netSessionWelcomeFmt, "Welcome to session \"%s\""), desc.sessionName);

    g_netSessionLocalPlayerId = g_netSessionEnumLocalPlayerId;
    strcpy(g_netSessionLocalPlayerName, playerName);

    if (g_netSessionLocalPlayerId == g_netSessionHostId) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 627;
        Game_Report(0x8000, DR_STR(g_netSessionHostMachineMsg, "This machine is the host"));

        g_netSessionInfoReceived = 1;
        g_netSessionState = 0;
        g_netSessionConfig = g_netSessionDefaultConfig;
        g_netSessionConfig.sessionDesc = desc;

        NetSlot_ResetAll();
        NetSlot_SetConsoleSlot(0);
        NetSlot_Claim(0);
        NetSlot_SetPlayerId(0, g_netSessionLocalPlayerId);
        NetSlot_SetExpansionState(
            0,
            (g_hasExpansionCd && g_expansionInstalled) ? 2 : (g_expansionInstalled ? 1 : 0));

        NetSlot_ResetLocalPlayerInfo();
        NetSlot_SetLocalPlayerId(g_netSessionLocalPlayerId);
        NetSlot_SetLocalExpansionStatus(
            (g_hasExpansionCd && g_expansionInstalled) ? 2 : (g_expansionInstalled ? 1 : 0));
        return NetSlot_BroadcastLocalPlayerInfo();
    } else {
        g_netSessionInfoReceived = 0;
        g_netSessionState = 0;
        g_netSessionConfig = g_netSessionDefaultConfig;
        g_netSessionConfig.sessionDesc = desc;

        NetSlot_SetConsoleSlot(-1);
        NetSlot_ResetAll();

        if (NetSlot_IsPlayer(0) && NetSlot_GetConsoleSlot() == -1) {
            int slot = NetSlot_FindPlayerSlot(g_netSessionLocalPlayerId);
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            if (slot == -1) {
                g_reportLine = 680;
                Game_Report(
                    2,
                    DR_STR(
                        g_netSessionNoAssignedSlotMsg,
                        "Have received session information but there is no assigned slot"));
            } else {
                g_reportLine = 684;
                Game_Report(
                    0x8000,
                    DR_STR(g_netSessionAssignedSlotFmt, "Console has been assigned slot %d"),
                    slot);
                NetSlot_SetConsoleSlot(slot);
            }
        }

        NetSlot_ResetLocalPlayerInfo();
        NetSlot_SetLocalPlayerId(g_netSessionLocalPlayerId);
        NetSlot_SetLocalExpansionStatus(
            (g_hasExpansionCd && g_expansionInstalled) ? 2 : (g_expansionInstalled ? 1 : 0));
        return NetSlot_BroadcastLocalPlayerInfo();
    }
}
}
