// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_GetPlayerLatency [0x191d70, 0x191de0) (112 B)
// Profile: vc42-omit-frame-pointer

#include "retail_strings.h"

struct NetSessionPlayer {
    unsigned short playerId; // +0x00
};

struct DpPlayerCaps {
    unsigned int reserved0;
    unsigned int reserved1;
    unsigned int reserved2;
    unsigned int reserved3;
    unsigned int latency;
    unsigned int reserved5;
    unsigned int reserved6;
    unsigned int reserved7;
    unsigned int reserved8;
    unsigned int reserved9;
};

extern "C" {

extern void *net_context_20f4f0;                  // RVA 0x20f4f0 (.data)
extern const char *g_reportFile;                  // RVA 0x327608 (.data)
extern int g_reportLine;                          // RVA 0x32772c (.data)
extern char g_netSessionSourcePath[];             // RVA 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern char g_netSessionAssertPlayer[];        // RVA 0x21106c ("player")
extern char g_netSessionGetPlayerCapsErrFmt[];    // RVA 0x211074 ("dpGetPlayerCaps failed: error [%d]")

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
int __cdecl dpGetPlayerCaps(void *netContext, unsigned short playerId, DpPlayerCaps *caps, int flags); // RVA 0x19f832
void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90

unsigned int __fastcall NetSession_GetPlayerLatency(NetSessionPlayer *player) {
    DpPlayerCaps caps;
    int err;

    if (!player) {
        DR_ASSERT_AT(1207, g_netSessionSourcePath, g_netSessionAssertPlayer, "player");
    }

    err = dpGetPlayerCaps(net_context_20f4f0, player->playerId, &caps, 1);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1213;
        Game_Report(1, DR_STR(g_netSessionGetPlayerCapsErrFmt, "dpGetPlayerCaps failed: error [%d]"), err);
        return 0;
    }

    return caps.latency;
}

}
