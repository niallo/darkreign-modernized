/*
 * Recovery of 0x1d520 (37 B, [0x1d520, 0x1d545))
 * Legacy queue symbol: @provisional_sub_1d520@0
 */

extern "C" {
    extern void *g_mapgridRows;
    void __fastcall Game_FreeSlot(void *ptr);
}

extern "C" void __fastcall MapGrid_FreeRows(void) {
    if (g_mapgridRows != 0) {
        Game_FreeSlot(g_mapgridRows);
        Game_FreeSlot(&g_mapgridRows);
        g_mapgridRows = 0;
    }
}
