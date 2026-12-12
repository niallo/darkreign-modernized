#include "game_report.h"

struct NetDriverEntry {
    char bytes[260];
};

#include "net_ports.h"

extern "C" {
extern NetDriverEntry g_netTopologyDrivers[6];
extern NetPortRecord g_netPorts[32];
extern int g_netPortCount;

extern const char g_netPortAssertFile[];
extern const char g_netTopologyCondition[];
extern const char g_netPortEnumOperation[];
extern const char g_netPortCountFormat[];
extern const char g_netPortEntryFormat[];

void __fastcall Game_Assert(int, const char *, const char *);
int __cdecl dpEnumPorts(const NetDriverEntry *, NetPortRecord *, int, int *);
int __fastcall Net_CheckResult(int, const char *, const char *, int);
const char *__fastcall NetPort_GetName(int);

void __fastcall NetPort_Select(int topology)
{
    if (topology >= 6)
        Game_Assert(794, g_netPortAssertFile, g_netTopologyCondition);

    int result = dpEnumPorts(&g_netTopologyDrivers[topology], g_netPorts, 32, &g_netPortCount);
    if (!Net_CheckResult(result, g_netPortEnumOperation, g_netPortAssertFile, 797))
        return;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 799;
    Game_Report(0x8000, g_netPortCountFormat, g_netPortCount);

    for (int index = 0; index < g_netPortCount; ++index) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 802;
        Game_Report(0x8000, g_netPortEntryFormat, index, NetPort_GetName(index));
    }
}
NetDriverEntry g_netTopologyDrivers[6] = {
    { "WINETS2.DLL" },
    { "WIPX2.DLL" },
    { "WMODEM2.DLL" },
    { "WSERIAL2.DLL" },
    { "WINETS2.DLL" },
    { "" },
};

extern const char g_netTopologyCondition[] = "topology < NET_MAX_TOPOLOGIES";
extern const char g_netPortEnumOperation[] = "dpEnumPorts";
extern const char g_netPortCountFormat[] = "Found %d ports";
extern const char g_netPortEntryFormat[] = "Port %d : %s";
}
