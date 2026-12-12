// LP64 override for src/net_session_can_assign_slots.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x1921a0, 0x19221b) (123 bytes).
// Queue symbol: @NetSession_CanAssignSlots@0 (ActivLink\Net_session.c, line 1510).
// Checks whether session flags permit slot assignment (!(flags & 0x18)).
// When not using the primary session, queries dpGetSessionDesc first, logs any
// error via Game_Report, and still tests g_netSessionConfig.sessionDesc.flags.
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
    NetSessionDescriptor sessionDesc;      // +0x1c..+0x7a (0x313f44; flags at +0x31 = 0x313f59)
    unsigned char pad;                     // +0x7b (total 0x7c = 124 bytes)
};
#pragma pack(pop)

extern "C" {
extern int g_tacticsUsePrimarySession;                  // RVA 0x34f294
extern NetSessionConfig g_netSessionConfig;             // RVA 0x313f28
extern void *net_context_20f4f0;                        // RVA 0x20f4f0
extern const char g_netSessionSourcePath[];             // RVA 0x210b6c
extern const char g_netSessionDpGetSessionDescFailedFmt[]; // RVA 0x210ce8

int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // RVA 0x19f84a

int __fastcall NetSession_CanAssignSlots(void) {
    int size;
    NetSessionDescriptor desc;
    int err;

    if (g_tacticsUsePrimarySession) {
        return (g_netSessionConfig.sessionDesc.flags & 0x18) == 0;
    }

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1510;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return 0;
    }

    return (g_netSessionConfig.sessionDesc.flags & 0x18) == 0;
}
}
