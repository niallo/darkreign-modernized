// GOG 2.1.0.46 DKREIGN.EXE RVA 0x6a9a0..0x6ab23 (387 bytes)
// Provisional symbol: provisional_sub_6a9a0 (Genllist.c lines 255-264).
// Semantic name GLL_Replace is inferred from the Genllist.c module prefix and
// the routine's behavior: replaces gll->curr->data with newData and returns
// the previous data value.

#include "genllist_types.h"
#include "retail_strings.h"

#undef GLL_Invariant
#define GLL_Invariant(gll) ( \
    ((gll)->pos >= 0) && \
    ((gll)->count + 1 >= (gll)->pos) && \
    ((gll)->pos != 0 || (gll)->curr == 0) && \
    ((gll)->pos != 1 || (gll)->head == (gll)->curr) && \
    ((gll)->pos != (gll)->count || (gll)->tail == (gll)->curr) && \
    ((gll)->count - (gll)->pos != -1 || (gll)->curr == 0) && \
    ((gll)->count == 0 || ((gll)->head != 0 && (gll)->tail != 0)) && \
    ((gll)->pos < 1 || (gll)->pos > (gll)->count || (gll)->curr != 0))

#define GLL_OffLeft(gll) ((gll)->pos == 0)

extern "C" {
extern const char retail_source_path_001e51c8[];
extern const char retail_source_path_001e5204[];
extern const char retail_source_path_001e523c[];
extern const char retail_source_path_001e5278[];
extern const char retail_source_path_001e52b4[];
extern const char retail_source_path_001e52f0[];

extern const char g_genllistReplaceListNotNull255[];
extern const char g_genllistReplaceInvariant256[];
extern const char g_genllistReplaceNotEmpty257[];
extern const char g_genllistReplaceNotOffLeft258[];
extern const char g_genllistReplaceNotOffRight259[];
extern const char g_genllistReplaceInvariant264[];

int __fastcall GLL_Replace(GenList *gll, int newData)
{
    int oldData;

    if (!(gll != NULL))
        DR_ASSERT_AT(255, retail_source_path_001e51c8, g_genllistReplaceListNotNull255, "gll != NULL");
    if (!GLL_Invariant(gll))
        DR_ASSERT_AT(256, retail_source_path_001e5204, g_genllistReplaceInvariant256, "GLL_Invariant(gll)");
    if (GLL_Empty(gll))
        DR_ASSERT_AT(257, retail_source_path_001e523c, g_genllistReplaceNotEmpty257, "!GLL_Empty(gll)");
    if (GLL_OffLeft(gll))
        DR_ASSERT_AT(258, retail_source_path_001e5278, g_genllistReplaceNotOffLeft258, "!GLL_OffLeft(gll)");
    if (GLL_OffRight(gll))
        DR_ASSERT_AT(259, retail_source_path_001e52b4, g_genllistReplaceNotOffRight259, "!GLL_OffRight(gll)");

    oldData = gll->curr->data;
    gll->curr->data = newData;

    if (!GLL_Invariant(gll))
        DR_ASSERT_AT(264, retail_source_path_001e52f0, g_genllistReplaceInvariant264, "GLL_Invariant(gll)");

    return oldData;
}
}
