#include "game_report.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);
int __cdecl dpResolveHostname(void *dp, const char *hostname, void *addr);

extern void *net_context_20f4f0;
extern const char g_netSessionSourcePath[];
extern const char g_netSessionResolveNameCondition[];
extern const char g_netSessionResolveAddrCondition[];
extern const char g_netSessionResolveFormat[];
extern const char g_netSessionResolveErrorFormat[];
}

/*
 * NetSession_ResolveHostname (RVA 0x190f50, 157 bytes, [0x190f50, 0x190fed))
 * Provisional queue symbol: provisional_sub_190f50
 * Source clue: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (lines 477, 478, 485)
 * Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.
 *
 * Formats "<name>:4563" into a 260-byte stack buffer, invokes
 * dpResolveHostname(net_context_20f4f0, buffer, addr), and logs an error via
 * Game_Report if resolution fails.
 */
extern "C" void __fastcall NetSession_ResolveHostname(const char *name, void *addr) {
    char addressBuffer[260];
    int error;

    if (!name) {
        DR_ASSERT_FILE_AT(
            477,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionResolveNameCondition,
            "name");
    }
    if (!addr) {
        DR_ASSERT_FILE_AT(
            478,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionResolveAddrCondition,
            "addr");
    }

    sprintf(addressBuffer, DR_STR(g_netSessionResolveFormat, "%s:%d"), name, 4563);
    error = dpResolveHostname(net_context_20f4f0, addressBuffer, addr);
    if (error != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 485;
        Game_Report(1, DR_STR(g_netSessionResolveErrorFormat, "dpResolveHostname failed: error [%d]"), error);
    }
}
