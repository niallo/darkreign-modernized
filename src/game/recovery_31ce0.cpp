/*
 * Retail RVA: 0x31ce0, size 46 bytes (queue symbol: provisional_sub_31ce0).
 * Releases all 29 in-game interface bitmap slots and their underlying bitmaps.
 * LP64 override: GraphBitmap is 24 bytes on arm64 (matching g_igiInterfaceBitmaps).
 */
#include "graph.h"

#ifdef DR_PORT_LP64
static_assert(sizeof(GraphBitmap) == 24, "GraphBitmap LP64 stride");
#endif

extern "C" {

extern GraphBitmap g_igiInterfaceBitmaps[29]; /* 0x33f4b0 */

void __fastcall Game_FreeSlot(void *slot);      /* 0x262e0 */
void __fastcall Graph_FreeBitmap(GraphBitmap *bitmap); /* 0xa02f0 */

void __fastcall Igi_FreeAllInterfaceBitmaps(void)
{
    unsigned short index;

    for (index = 0; index < 29; index++) {
        Game_FreeSlot(&g_igiInterfaceBitmaps[index]);
        Graph_FreeBitmap(&g_igiInterfaceBitmaps[index]);
    }
}

}
