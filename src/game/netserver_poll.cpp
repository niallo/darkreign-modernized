// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x195960, 0x195a33) (211 bytes).
// Provisional symbol: provisional_sub_195960
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c).
// Polls ActivNet server enumeration via dpEnumServersEx on an exponential backoff
// interval (starting at 2000 ms, doubling each poll up to 60000 ms).
// Original function and static variable names are provisional; ABI, layout, and
// semantics follow observed retail instructions and callers.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
// Claimed / bound symbols on origin/main:
//   g_reportFile (0x327608), g_reportLine (0x32772c), Game_Report (0x61c90) via game_report.h
//   NetSession_IsActive (0x18d400, @NetSession_IsActive@0)
//   Net_CheckResult (0x18fd90, @Net_CheckResult@16)
//   NetServer_ListCallback (0x195a40, _NetServer_ListCallback@24)
//   net_context_20f4f0 (0x20f4f0, _net_context_20f4f0)
//   g_netServerSourcePath (0x211c1c, _g_netServerSourcePath)
//   g_netPollNotInitMsg (0x20ff08, _g_netPollNotInitMsg)
//   g_netPollInvalidDpMsg (0x20fee4, _g_netPollInvalidDpMsg)
//   timeGetTime (0x368830, __imp__timeGetTime@0)
int __fastcall NetSession_IsActive(void);
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);
int __stdcall NetServer_ListCallback(
    const char *hostname,
    int pingTimeMs,
    const void *serverInfo,
    int unused4,
    int unused5,
    int unused6);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);

extern void *net_context_20f4f0;
extern const char g_netServerSourcePath[];
extern const char g_netPollNotInitMsg[];
extern const char g_netPollInvalidDpMsg[];

// Proposed new bindings (not yet in config/bindings.json):
int __cdecl dpEnumServersEx(
    void *dp,
    unsigned int timeoutMs,
    unsigned int sessionType,
    int (__stdcall *callback)(const char *, int, const void *, int, int, int),
    void *context);                                 // 0x19f892 (_dpEnumServersEx, anet2.dll import thunk)
extern const char g_netServerEnumOpName[];          // 0x211c68 ("dpEnumServers")
extern unsigned long g_netServerLastPollTime;       // 0x315aec (.data BSS dword)
extern unsigned long g_netServerPollInterval;       // 0x315af0 (.data BSS dword)

void __fastcall NetServer_Poll(void) {
    unsigned long now;

    if (!NetSession_IsActive()) {
        g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
        g_reportLine = 177;
        Game_Report(2, DR_STR(g_netPollNotInitMsg, "Call to NET_poll when network is not initialized"));
        return;
    }

    if (!net_context_20f4f0) {
        g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
        g_reportLine = 184;
        Game_Report(1, DR_STR(g_netPollInvalidDpMsg, "Call to NET_poll when dp is invalid"));
        return;
    }

    now = timeGetTime();
    if (now - g_netServerLastPollTime > g_netServerPollInterval) {
        int result = dpEnumServersEx(net_context_20f4f0, 10000, 669, NetServer_ListCallback, 0);
        Net_CheckResult(
            result,
            DR_STR(g_netServerEnumOpName, "dpEnumServers"),
            DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c"),
            193);

        g_netServerPollInterval *= 2;
        if (g_netServerPollInterval > 60000) {
            g_netServerPollInterval = 60000;
        }
        g_netServerLastPollTime = now;
    }
}
}
