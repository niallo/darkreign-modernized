// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7d3a0, 0x7d3e3) (67 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 203).
// Queue provenance: @provisional_07d3a0@8.
// Semantic name: Endcond_RecordDeadItem (original symbol name unresolved).

#include "retail_strings.h"

struct EndcondDeadItem {
    int itemId;
    int killerTeam;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
EndcondDeadItem g_endcondDeadItems[200] = {};         // RVA 0x318b90 (_g_endcondDeadItems)
extern int g_endcondDeadItemCount;                      // RVA 0x319254 (_g_endcondDeadItemCount)
extern const char endcondAssertDeadItemCapacityCond[];  // RVA 0x1ea534 ("deaditem_index != MAX_DEADITEMS")
extern const char retail_source_path_001ea554[];        // RVA 0x1ea554 ("D:\\Dev\\Projects\\DarkReign\\Endcond.c")

void __fastcall Endcond_RecordDeadItem(int itemId, int killerTeam)
{
    if (g_endcondDeadItemCount == 200) {
        Game_Assert(203,
                    DR_STR(retail_source_path_001ea554, "D:\\Dev\\Projects\\DarkReign\\Endcond.c"),
                    DR_STR(endcondAssertDeadItemCapacityCond, "deaditem_index != MAX_DEADITEMS"));
    }
    g_endcondDeadItems[g_endcondDeadItemCount].itemId = itemId;
    g_endcondDeadItems[g_endcondDeadItemCount++].killerTeam = killerTeam;
}
}
