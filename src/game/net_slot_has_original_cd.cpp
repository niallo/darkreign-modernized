// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18ecc0, 0x18ecec) (44 bytes).
// Queue symbol: provisional_sub_18ecc0 (ActivLink/Net.c, assert at line 1548).
// Validates that slot is in [0, NET_MAX_PLAYERS) and returns whether that
// multiplayer slot reported having the original Dark Reign CD.

#include "retail_strings.h"

struct NetSlotCdStatus {
    int cdChanged;      // +0x00 (RVA 0x313518 for slot 0)
    int hasOriginalCd;  // +0x04 (RVA 0x31351c for slot 0)
    int hasExpansionCd; // +0x08 (RVA 0x313520 for slot 0)
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

extern const char g_netPortAssertFile[];          // RVA 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern const char g_netTransSlotRangeCondition[]; // RVA 0x210668 ("slot < NET_MAX_PLAYERS && slot >= 0")
extern NetSlotCdStatus g_netSlotCdStatus[8];      // RVA 0x313518 (_g_netSlotCdStatus)

int __fastcall NetSlot_HasOriginalCd(int slot) {
    if (!(slot < 8 && slot >= 0)) {
        DR_ASSERT_FILE_AT(
            1548,
            g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c",
            g_netTransSlotRangeCondition, "slot < NET_MAX_PLAYERS && slot >= 0");
    }
    return g_netSlotCdStatus[slot].hasOriginalCd;
}
}
