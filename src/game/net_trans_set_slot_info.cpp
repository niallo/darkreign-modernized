// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x1949f0, 0x194a2a) (58 bytes).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\Net_trans.c (line 225).
// Queue symbol: @NetTrans_SetSlotInfo@12.
// Profile: vc42-omit-frame-pointer.
//
// Validates that the network player slot index is in [0, NET_MAX_PLAYERS)
// and updates the slot's status and progress fields in g_netTransSlotInfo.

#include "retail_strings.h"

enum {
    NET_MAX_PLAYERS = 8
};

struct NetTransSlotInfo {
    int status;
    int progress;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
extern const char g_netTransSourceFile[];          // RVA 0x2117a4 (_g_netTransSourceFile)
extern const char g_netTransSlotRangeCondition[];  // RVA 0x210668 (proposed binding)
extern NetTransSlotInfo g_netTransSlotInfo[NET_MAX_PLAYERS]; // RVA 0x315a78 (_g_netTransSlotInfo)
}

extern "C" void __fastcall NetTrans_SetSlotInfo(int slot, int status, int progress) {
    if (slot >= NET_MAX_PLAYERS || slot < 0) {
        DR_ASSERT_FILE_AT(
            225,
            g_netTransSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c",
            g_netTransSlotRangeCondition,
            "slot < NET_MAX_PLAYERS && slot >= 0");
    }
    g_netTransSlotInfo[slot].status = status;
    g_netTransSlotInfo[slot].progress = progress;
}
