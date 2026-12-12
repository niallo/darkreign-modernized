// LP64 override for src/netsession_set_max_players.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1928d0, 0x192989) (185 bytes).
// Queue hint: provisional_sub_1928d0 -> semantic name: NetSession_SetMaxPlayers.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// lines 1862 (0x746), 1869 (0x74d), and 1878 (0x756).
// Caller evidence: MultiMenu chat/lobby UI (0x1485a4) compares the current max player
// count from 0x193090 against ds:0x70f568 and passes the new limit in ECX to 0x1928d0,
// followed by NetSession_ClearReadyAndRefresh (0x191cc0).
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

extern "C" {
extern void *net_context_20f4f0;                                             // 0x20f4f0
extern const char g_netSessionSourcePath[];                                  // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];                         // 0x210a9c ("NET_SESSION_console_ishost()")
extern const char g_netSessionDpGetSessionDescFailedFmt[];                   // 0x210ce8 ("dpGetSessinDesc failed: error [%d]")
extern const char g_netSessionDpSetPlayerCapsFailedFmt[];                    // 0x210cc4 ("dpSetPlayerCaps failed: error [%d]")

int __fastcall NetSession_ConsoleIsHost(void);                               // 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *expr);   // 0x28740
int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // 0x19f84a
int __cdecl dpSetSessionDesc(void *dp, NetSessionDescriptor *desc, int size);  // 0x19f844

void __fastcall NetSession_SetMaxPlayers(int maxPlayers) {
    int size;
    NetSessionDescriptor desc;
    int err;

    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_FILE_AT(
            1862,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1869;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return;
    }

    desc.maxPlayers = (unsigned short)maxPlayers;
    err = dpSetSessionDesc(net_context_20f4f0, &desc, sizeof(desc));
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1878;
        Game_Report(
            1,
            DR_STR(g_netSessionDpSetPlayerCapsFailedFmt, "dpSetPlayerCaps failed: error [%d]"),
            err);
    }
}
}
