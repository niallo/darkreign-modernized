// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x195890, 0x1958b3) (35 bytes).
// Queue provenance: provisional_sub_195890.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c),
// assertion at line 108 on "server" (0x211c60).
// Returns server->packetLoss (+0x108).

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
extern const char g_netServerAssertServer[];  // 0x211c60 (_g_netServerAssertServer)

int __fastcall NetServer_GetPacketLoss(const NetServerEntry *server) {
    if (!server) {
        DR_ASSERT_FILE_AT(
            108,
            g_netServerSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c",
            g_netServerAssertServer,
            "server");
    }
    return server->packetLoss;
}
}
