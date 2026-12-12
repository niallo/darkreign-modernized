// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18ec90, 0x18ecbc) (44 bytes).
// Queue symbol: provisional_sub_18ec90.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net.c (0x20fc48), line 1537 (0x601).
// Asserts slot < NET_MAX_PLAYERS && slot >= 0, then returns g_netSlotCdStatus[slot].status.

#include "retail_strings.h"

struct NetSlotCdStatusEntry {
    int status;
    int field1;
    int field2;
};

extern "C" {

extern const char g_netPortAssertFile[];          // RVA 0x20fc48
extern const char g_netTransSlotRangeCondition[]; // RVA 0x210668
extern NetSlotCdStatusEntry g_netSlotCdStatus[8]; // RVA 0x313518

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

int __fastcall Net_GetSlotCdStatus(int slot) {
    if (slot >= 8 || slot < 0) {
        DR_ASSERT_AT(1537, g_netPortAssertFile, g_netTransSlotRangeCondition, "slot < NET_MAX_PLAYERS && slot >= 0");
    }
    return g_netSlotCdStatus[slot].status;
}

}
