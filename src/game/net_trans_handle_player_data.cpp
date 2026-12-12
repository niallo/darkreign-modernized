// LP64 override for src/net_trans_handle_player_data.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194f10..0x194fbc (172 bytes).
// Queue symbol: @NetTrans_HandlePlayerData@8
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_HandlePlayerData (lines 452..460).
// Compiled with vc42-omit-frame-pointer.

#include "game_report.h"
#include "retail_strings.h"

struct NetTransPlayerDataPacket {
    unsigned int length;
    unsigned short id;
    unsigned short key;
    void *data;
};

extern "C" {
// Existing claimed / bound symbols:
int __fastcall NetSession_ConsoleIsHost(void);                              // 0x191d00
int __fastcall NetTrans_UnpackageFiles(const char *dir, void *data);        // 0x1953d0
extern const char g_netTransSourceFile[];                                   // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"

// Unbound retail .data globals/strings (proposed in handoff):
extern char g_netTransReceiveDir[];                                         // 0x315968: destination directory written by 0x194ec0
extern const char g_netTransRecvPlayerVarFmt[];                             // 0x2119a8: "Received player variable from %d"
extern const char g_netTransPlayerVarInfoFmt[];                             // 0x211990: "Length %d ID %d Key %d"
extern const char g_netTransFromSelfMsg[];                                  // 0x211984: "From Self"
}

extern "C" int __fastcall NetTrans_HandlePlayerData(unsigned short fromPlayerId,
                                                    const NetTransPlayerDataPacket *packet) {
    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 452;
    Game_Report(0x8000,
                DR_STR(g_netTransRecvPlayerVarFmt, "Received player variable from %d"),
                fromPlayerId);

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 453;
    Game_Report(0x8000,
                DR_STR(g_netTransPlayerVarInfoFmt, "Length %d ID %d Key %d"),
                packet->length,
                packet->id,
                packet->key);

    if (NetSession_ConsoleIsHost()) {
        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 457;
        Game_Report(0x8000, DR_STR(g_netTransFromSelfMsg, "From Self"));
        return 1;
    }

    return NetTrans_UnpackageFiles(g_netTransReceiveDir, packet->data);
}
