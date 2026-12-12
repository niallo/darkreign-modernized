// LP64 override for src/net_192f80.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x192f80, 0x19301f) (159 bytes).
// Provisional symbol: provisional_sub_192f80 -> semantic name: NetSession_GetSessionName.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 2200 (0x898).
// Caller evidence: MultiMenu chat/lobby UI (0x13329d, 0x135a12, 0x135a48) formats and compares
// the returned string against g_mmChatGameNameText (0x30f534).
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

struct NetSessionConfig {
    unsigned int flags;                   // +0x00 (0x313f28)
    char mapName[13];                      // +0x04 (0x313f2c)
    unsigned char reserved[0x0b];          // +0x11..+0x1b
    NetSessionDescriptor sessionDesc;      // +0x1c..+0x7a (0x313f44; sessionName at +0x33 = 0x313f5b)
    unsigned char pad;                     // +0x7b (total 0x7c = 124 bytes)
};
#pragma pack(pop)

extern "C" {
char *__cdecl strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

extern int g_tacticsUsePrimarySession;                  // 0x34f294
extern NetSessionConfig g_netSessionConfig;             // 0x313f28 (sessionName at +0x33 = 0x313f5b)
extern void *net_context_20f4f0;                        // 0x20f4f0
extern const char g_netSessionSourcePath[];             // 0x210b6c
extern const char g_netSessionDpGetSessionDescFailedFmt[]; // 0x210ce8 ("dpGetSessinDesc failed: error [%d]")
extern const char g_netSessionUnknownName[];            // 0x21077c ("Unknown")
extern char g_netSessionNameBuffer[256];                // 0x313fe8

int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // 0x19f84a

const char *__fastcall NetSession_GetSessionName(void) {
    int size;
    NetSessionDescriptor desc;
    int err;

    if (g_tacticsUsePrimarySession) {
        return g_netSessionConfig.sessionDesc.sessionName;
    }

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2200;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return DR_STR(g_netSessionUnknownName, "Unknown");
    }

    strcpy(g_netSessionNameBuffer, desc.sessionName);
    return g_netSessionNameBuffer;
}
}
