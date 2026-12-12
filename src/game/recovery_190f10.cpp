// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_DestroyPlayer [0x190f10, 0x190f48) (56 B)
// Profile: vc42-squad

#include "retail_strings.h"

extern "C" {

extern void *net_context_20f4f0;                  // RVA 0x20f4f0 (.data)
extern const char *g_reportFile;                  // RVA 0x327608 (.data)
extern int g_reportLine;                          // RVA 0x32772c (.data)
extern char g_netSessionSourcePath[];             // RVA 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern char g_netSessionDestroyPlayerErrFmt[];    // RVA 0x210d0c ("dpDestroyPlayer failed: error [%d]")

int __cdecl dpDestroyPlayer(void *netContext, int playerId); // RVA 0x19f850
void __cdecl Game_Report(int flags, const char *fmt, ...);   // RVA 0x61c90

void __fastcall NetSession_DestroyPlayer(int playerId) {
    int err = dpDestroyPlayer(net_context_20f4f0, playerId);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 449;
        Game_Report(1, DR_STR(g_netSessionDestroyPlayerErrFmt, "dpDestroyPlayer failed: error [%d]"), err);
    }
}

}
