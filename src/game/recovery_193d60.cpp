// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x193d60, 0x193d85) (37 bytes).
// Existing binding: @NetRound_GetSlotSecondaryStat@4.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_round.c (0x2113d8),
// assertion at line 356 on "slot < NET_MAX_PLAYERS" (0x210a28).
// Returns g_netRoundFutureReceived[slot] (0x314898).

#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_netRoundSourcePath[];     // 0x2113d8 (_g_netRoundSourcePath)
extern const char g_netSlotRangeCondition[];  // 0x210a28 (_g_netSlotRangeCondition)
extern int g_netRoundFutureReceived[8];       // 0x314898 (_g_netRoundFutureReceived)

int __fastcall NetRound_GetSlotSecondaryStat(int slot) {
    if (slot >= 8) {
        DR_ASSERT_FILE_AT(
            356,
            g_netRoundSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c",
            g_netSlotRangeCondition,
            "slot < NET_MAX_PLAYERS");
    }
    return g_netRoundFutureReceived[slot];
}
}
