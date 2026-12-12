// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x195a40, 0x195baf) (367 bytes).
// Provisional symbol: provisional_sub_195a40
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c).
// Log evidence: "ServerListCB: %s" (0x211c90), "Host: %s Ping Time: %d" (0x211c78).
// Registered as callback for dpEnumServersEx at RVA 0x1959df.
// Original function, struct, and field names are provisional; ABI, layout, and
// semantics follow observed retail instructions and callers.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct NetServerInfo {
    short reserved0;
    short avgPingMs;
    short packetLoss;
    short reserved6;
    short totalUsers;
    char hostname[64];
    short reserved4a;
    short sessionUsers;
};

struct NetServerEntry {
    char hostname[260];
    int avgPingMs;
    int packetLoss;
    int sessionUsers;
    int totalUsers;
};

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

extern "C" {
// Claimed / bound symbols on origin/main:
//   g_reportFile (0x327608), g_reportLine (0x32772c), Game_Report (0x61c90) via game_report.h
//   __imp__strncpy (0x3686e4) via <string.h> under /MD
void *__fastcall Game_Allocate(unsigned int size);                       // 0x26220 (@Game_Allocate@4)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
NetServerEntry *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (@ActivList_First@4)
NetServerEntry *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (@ActivList_Next@4)
void __fastcall ActivList_Append(void *list, NetServerEntry *entry);     // 0x195c40 (@ActivList_Append@8)

// Missing bindings (externally bound .data symbols not yet in config/bindings.json):
extern char g_netServerList[];            // 0x315ae0 (.data BSS, ActivList of NetServerEntry*)
extern const char g_netServerSourcePath[]; // 0x211c1c (undecorated retail_source_path_00211c1c exists)
extern const char g_netServerStatusOk[];   // 0x211378 ("OK")
extern const char g_netServerStatusFailed[]; // 0x211370 ("FAILED")
extern const char g_netServerListCbFmt[];  // 0x211c90 ("ServerListCB: %s")
extern const char g_netServerHostPingFmt[]; // 0x211c78 ("Host: %s Ping Time: %d")
}

extern "C" int __stdcall NetServer_ListCallback(
    const char *hostname,
    int pingTimeMs,
    const NetServerInfo *serverInfo,
    int unused4,
    int unused5,
    int unused6) {
    ActivListIterator it;
    int found;
    NetServerEntry *entry;

    g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
    g_reportLine = 217;
    Game_Report(
        0x8000,
        DR_STR(g_netServerListCbFmt, "ServerListCB: %s"),
        hostname ? DR_STR(g_netServerStatusOk, "OK") : DR_STR(g_netServerStatusFailed, "FAILED"));

    if (!hostname) {
        return 0;
    }

    g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
    g_reportLine = 224;
    Game_Report(
        0x8000,
        DR_STR(g_netServerHostPingFmt, "Host: %s Ping Time: %d"),
        hostname,
        pingTimeMs);

    found = 0;
    ActivList_InitIterator(&it, g_netServerList);
    entry = ActivList_First(&it);
    while (entry) {
        if (strcmp(entry->hostname, serverInfo->hostname) == 0) {
            found = 1;
            entry->avgPingMs = serverInfo->avgPingMs;
            entry->packetLoss = serverInfo->packetLoss;
            entry->sessionUsers = serverInfo->sessionUsers;
            entry->totalUsers = serverInfo->totalUsers;
            break;
        }
        entry = ActivList_Next(&it);
    }

    if (!found) {
        entry = (NetServerEntry *)Game_Allocate(sizeof(NetServerEntry));
        entry->avgPingMs = serverInfo->avgPingMs;
        entry->packetLoss = serverInfo->packetLoss;
        entry->sessionUsers = serverInfo->sessionUsers;
        entry->totalUsers = serverInfo->totalUsers;
        strncpy(entry->hostname, serverInfo->hostname, sizeof(entry->hostname));
        ActivList_Append(g_netServerList, entry);
    }

    return 1;
}
