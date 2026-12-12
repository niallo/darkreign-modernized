// Provisional pool teardown; GOG 2.1.0.46 DKREIGN.EXE RVA 0x53b40.
// Node prefix follows the existing Unitlist.c reconstruction and UnitId owner.
#include "unit_id_handle.h"
#include "game_report.h"
struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
extern "C" {
extern UnitListNode *g_unitListFreeList;
extern int g_unitListAllocatedCount;
extern char provisional_unitlist_file_1d9e84[];
extern char provisional_unitlist_format_1d9eac[];
void __fastcall Game_FreeSlot(void *slot);

// No incoming arguments are consumed. Fastcall/cdecl cannot be distinguished
// for this zero-argument function; /Gr follows the assigned profile.
void __fastcall provisional_sub_53b40()
{
    UnitListNode *node = g_unitListFreeList;
    while (node) {
        UnitListNode *next = node->next;
        Game_FreeSlot(&node);
        node = next;
        --g_unitListAllocatedCount;
    }
    g_unitListFreeList = 0;
    if (g_unitListAllocatedCount) {
        g_reportFile = provisional_unitlist_file_1d9e84;
        g_reportLine = 66;
        Game_Report(4, provisional_unitlist_format_1d9eac,
                    g_unitListAllocatedCount);
    }
}
}
