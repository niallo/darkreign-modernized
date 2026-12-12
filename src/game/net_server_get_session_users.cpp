// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1958c0, 0x1958e3) (35 bytes).
// Queue provenance: provisional_sub_1958c0.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c),
// assertion at line 118 on "server" (0x211c60).
// Returns server->sessionUsers (+0x10c), matching NetServerEntry in src/netserver_list_callback.cpp
// and caller formatting "%d" at RVA 0x175b5d..0x175b63.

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

int __fastcall NetServer_GetSessionUsers(const NetServerEntry *server) {
    if (!server) {
        DR_ASSERT_FILE_AT(
            118,
            g_netServerSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c",
            g_netServerAssertServer,
            "server");
    }
    return server->sessionUsers;
}
}
