// LP64 override for src/unit_6ab30.cpp (GLL_GetCurrentReference).
// Returns dr_iptr (64-bit) instead of 32-bit int so -O3 does not truncate pointers stored in GenList.
#include "dr_types.h"
#include "genllist_types.h"
#include "retail_strings.h"

#define GLL_OffLeft(gll) ((gll)->pos == 0)

extern "C" {
extern const char retail_source_path_001e5324[];
extern const char retail_source_path_001e5360[];
extern const char retail_source_path_001e5398[];
extern const char retail_source_path_001e53d4[];
extern const char retail_source_path_001e5410[];

extern const char g_genllistGetCurrentListNotNull274[];
extern const char g_genllistGetCurrentInvariant275[];
extern const char g_genllistGetCurrentNotEmpty276[];
extern const char g_genllistGetCurrentNotOffLeft277[];
extern const char g_genllistGetCurrentNotOffRight278[];

dr_iptr __fastcall GLL_GetCurrentReference(GenList *gll)
{
    if (!(gll != NULL))
        DR_ASSERT_AT(274, retail_source_path_001e5324, g_genllistGetCurrentListNotNull274, "gll != NULL");
    if (!GLL_Invariant(gll))
        DR_ASSERT_AT(275, retail_source_path_001e5360, g_genllistGetCurrentInvariant275, "GLL_Invariant(gll)");
    if (GLL_Empty(gll))
        DR_ASSERT_AT(276, retail_source_path_001e5398, g_genllistGetCurrentNotEmpty276, "!GLL_Empty(gll)");
    if (GLL_OffLeft(gll))
        DR_ASSERT_AT(277, retail_source_path_001e53d4, g_genllistGetCurrentNotOffLeft277, "!GLL_OffLeft(gll)");
    if (GLL_OffRight(gll))
        DR_ASSERT_AT(278, retail_source_path_001e5410, g_genllistGetCurrentNotOffRight278, "!GLL_OffRight(gll)");

    return gll->curr->data;
}
}
