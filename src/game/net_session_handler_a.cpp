// LP64 override for src/net_session_handler_a.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x192990, 0x192a7e) (238 bytes).
// Provisional symbol: provisional_sub_192990 -> semantic name: NetSession_SetAddonStatus.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// lines 1905 (0x771), 1912 (0x778), and 1928 (0x788).
// Caller evidence: MultiMenu\mm_chat.cpp (0x13813d) logs "Changing addon status to %s"
// ("TRUE"/"FALSE") and passes the boolean flag in ECX to 0x192990.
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
    short flags;                           // 0x15..0x16 (0x313f59 in g_netSessionConfig)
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
    NetSessionDescriptor sessionDesc;      // +0x1c..+0x7a (0x313f44; flags at +0x31 = 0x313f59)
    unsigned char pad;                     // +0x7b (total 0x7c = 124 bytes)
};
#pragma pack(pop)

extern "C" {
extern int g_tacticsUsePrimarySession;                        // 0x34f294
extern NetSessionConfig g_netSessionConfig;                   // 0x313f28
extern void *net_context_20f4f0;                              // 0x20f4f0
extern const char g_netSessionSourcePath[];                   // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];          // 0x210a9c ("NET_SESSION_console_ishost()")
extern const char g_netSessionDpGetSessionDescFailedFmt[];    // 0x210ce8 ("dpGetSessinDesc failed: error [%d]")
extern const char g_netSessionDpSetPlayerCapsFailedFmt[];     // 0x210cc4 ("dpSetPlayerCaps failed: error [%d]")

int __fastcall NetSession_ConsoleIsHost(void);                // 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740
int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // 0x19f84a
int __cdecl dpSetSessionDesc(void *dp, NetSessionDescriptor *desc, int size);  // 0x19f844

void __fastcall NetSession_SetAddonStatus(int enabled) {
    int size;
    NetSessionDescriptor desc;
    int err;

    if (g_tacticsUsePrimarySession) {
        if (enabled) {
            g_netSessionConfig.sessionDesc.flags |= 0x4;
        } else {
            g_netSessionConfig.sessionDesc.flags &= ~0x4;
        }
        return;
    }

    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_FILE_AT(
            1905,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1912;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return;
    }

    if (enabled) {
        desc.extraFlags |= 0x4;
    } else {
        desc.extraFlags &= ~0x4;
    }

    err = dpSetSessionDesc(net_context_20f4f0, &desc, sizeof(desc));
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1928;
        Game_Report(
            1,
            DR_STR(g_netSessionDpSetPlayerCapsFailedFmt, "dpSetPlayerCaps failed: error [%d]"),
            err);
    }
}
}
