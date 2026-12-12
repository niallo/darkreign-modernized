// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x195860, 0x195883) (35 bytes).
// Queue provenance: provisional_sub_195860.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c),
// assertion at line 98 on "server" (0x211c60).
// Returns server->avgPingMs (+0x104), matching NetServerEntry in src/netserver_list_callback.cpp
// and caller formatting "%d ms" at RVA 0x175abd..0x175ac3.

#include "retail_strings.h"

struct NetServerEntry {
    char hostname[260];
    int avgPingMs;
    int packetLoss;
    int sessionUsers;
    int totalUsers;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_netServerSourcePath[];    // 0x211c1c (_g_netServerSourcePath)
extern const char g_netServerAssertServer[];  // 0x211c60 ("server")

int __fastcall NetServer_GetAvgPing(const NetServerEntry *server) {
    if (!server) {
        DR_ASSERT_FILE_AT(
            98,
            g_netServerSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c",
            g_netServerAssertServer,
            "server");
    }
    return server->avgPingMs;
}
}
