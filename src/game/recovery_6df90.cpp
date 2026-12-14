#include <string.h>
#include "production_queue.h"

/* Retail RVA 0x6df90 (27 B); legacy alias @f_6df90@0 */
extern "C" void __fastcall BuildQueue_Clear(void) {
    memset(repeatProduction, 0, sizeof(repeatProduction));
    g_provisional_lineCount = 0;
    memset(g_provisional_lineBuckets, 0, sizeof(g_provisional_lineBuckets));
}
