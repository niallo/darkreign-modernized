#include "game_report.h"

extern "C" {
extern int g_grassfireInitialised;
extern const char provisional_file_1e1b98[];
extern const char provisional_text_1e1bc0[];
extern void *g_grassfireScratch;
extern void *g_grassfireThis;
extern void *g_grassfireOther;
extern int g_grassfireColumns;
extern int g_grassfireRows;
extern void **g_grassfireGrid;
void __fastcall Game_FreeSlot(void **slot);
void __fastcall Grassfire_FreeGrid(void **rows, int firstColumn,
                                     int lastColumn, int firstRow, int lastRow);

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x62780,0x627f3).
// Original name unknown. No incoming arguments or return-value use observed.
// __fastcall follows the pinned /Gr profile; a zero-argument RET alone
// cannot distinguish it from __cdecl. Slot and dimension names are provisional.
void __fastcall provisional_sub_62780()
{
    if (!g_grassfireInitialised) {
        g_reportFile = provisional_file_1e1b98;
        g_reportLine = 258;
        Game_Report(1, provisional_text_1e1bc0);
        return;
    }
    g_grassfireInitialised = 0;
    Game_FreeSlot(&g_grassfireScratch);
    Game_FreeSlot(&g_grassfireThis);
    Game_FreeSlot(&g_grassfireOther);
    Grassfire_FreeGrid(g_grassfireGrid, 0,
                         g_grassfireRows - 1, 0,
                         g_grassfireColumns - 1);
}
}
