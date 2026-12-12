// LP64 override for src/recovery_192700.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x192700, 0x192774) (116 bytes).
// Provisional symbol: provisional_sub_192700 -> semantic name: NetSession_GetSessionFlagBit2.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 1739 (0x6cb).
// Caller evidence: 0x1380fd calls 0x592700 with no arguments and tests EAX.
// Returns bit 2 (0x4) of sessionDesc.flags. When g_tacticsUsePrimarySession is nonzero,
// reads directly from g_netSessionConfig.sessionDesc.flags; otherwise queries
// dpGetSessionDesc, reports any error via Game_Report and returns 0, or returns
// desc.flags & 0x4.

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
    unsigned char reserved[3];
    unsigned int timeoutMs;
    unsigned int updateIntervalMs;
    NetSessionDescriptor sessionDesc;      // +0x1c..+0x7a (0x313f44; flags at +0x31 = 0x313f59)
    unsigned char pad;                     // +0x7b (total 0x7c = 124 bytes)
};
#pragma pack(pop)

extern "C" {
extern int g_tacticsUsePrimarySession;                        // 0x34f294
static_assert(sizeof(NetSessionConfig) == 124);
extern const NetSessionConfig g_netSessionDefaultConfig = {
    0x1f3, "default", {}, 15000, 100, {}, 0
};
NetSessionConfig g_netSessionConfig = {};                   // 0x313f28
extern void *net_context_20f4f0;                              // 0x20f4f0
extern const char g_netSessionSourcePath[];                   // 0x210b6c
extern const char g_netSessionDpGetSessionDescFailedFmt[];    // 0x210ce8 ("dpGetSessinDesc failed: error [%d]")

int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // 0x19f84a

int __fastcall NetSession_GetSessionFlagBit2(void) {
    int size;
    NetSessionDescriptor desc;
    int err;

    if (g_tacticsUsePrimarySession) {
        return g_netSessionConfig.sessionDesc.flags & 0x4;
    }

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1739;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return 0;
    }

    return desc.flags & 0x4;
}
}
