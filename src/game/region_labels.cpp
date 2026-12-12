#include "nrutil.h"

#include "region_flood_cell.h"

extern "C" {
RegionFloodCell *g_regionCellPool;
int g_regionCellCount;
void __fastcall Game_FreeSlot(void *slot);
}

extern "C" void __fastcall RegionLabels_Init() {
    g_regionCellPool = 0;
    g_regionCellCount = 0;
}

extern "C" void __fastcall RegionLabels_Clear() {
    while (g_regionCellPool) {
        RegionFloodCell *cell = g_regionCellPool;
        g_regionCellPool = cell->next;
        Game_FreeSlot(&cell);
        --g_regionCellCount;
    }
}

extern "C" unsigned short **__fastcall RegionMatrix_Allocate(int height, int width) {
    return NR_AllocateWordMatrix(0, height - 1, 0, width - 1);
}

extern "C" void __fastcall RegionMatrix_Free(unsigned short **matrix, int height, int width) {
    NR_FreeWordMatrix(matrix, 0, height - 1, 0, width - 1);
}
