#include <string.h>

extern "C" {
extern int g_provisional_lineCount;
extern int g_provisional_lineBuckets[200];
}

/* Retail RVA 0x6df90 (27 B); legacy alias @f_6df90@0 */
extern "C" void __fastcall BuildQueue_Clear(void) {
    g_provisional_lineCount = 0;
    memset(g_provisional_lineBuckets, 0, sizeof(g_provisional_lineBuckets));
}
