// GOG 2.1.0.46 DKREIGN.EXE [0x193090, 0x1930ee) (94 bytes).
// Provisional symbol: provisional_sub_193090 -> semantic name: NetSession_GetMaxPlayers.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 2253 (0x8cd).
// Queries dpGetSessionDesc and returns the signed 16-bit maxPlayers field (+0x11), or 8 on error.

#include "game_report.h"
#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0f];            // 0x00..0x0e
    short sessionType;                     // 0x0f..0x10
    short maxPlayers;                      // 0x11..0x12
    short currentPlayers;                  // 0x13..0x14
    unsigned char tail[0x4a];              // 0x15..0x5e (total 0x5f = 95 bytes)
};
#pragma pack(pop)

extern "C" {
extern void *net_context_20f4f0;                           // 0x20f4f0
extern const char g_netSessionSourcePath[];                // 0x210b6c
extern const char g_netSessionDpGetSessionDescFailedFmt[]; // 0x210ce8 ("dpGetSessinDesc failed: error [%d]")

int __cdecl dpGetSessionDesc(void *dp, NetSessionDescriptor *desc, int *size); // 0x19f84a

int __fastcall NetSession_GetMaxPlayers(void) {
    int size;
    NetSessionDescriptor desc;
    int err;

    size = sizeof(desc);
    err = dpGetSessionDesc(net_context_20f4f0, &desc, &size);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2253;
        Game_Report(
            1,
            DR_STR(g_netSessionDpGetSessionDescFailedFmt, "dpGetSessinDesc failed: error [%d]"),
            err);
        return 8;
    }

    return desc.maxPlayers;
}
}
