/*
 * RVA 0xc4040 (48 B), profile vc42-squad
 * Queue symbol: provisional_sub_c4040
 */

#include "retail_strings.h"

extern "C" {
extern char retail_source_path_001fac1c[];
extern char g_assertExprBuildPtr[];
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Build_LaunchResource(void *building, int resourceIndex);
}

extern "C" void __fastcall Build_LaunchAllResources(void *building)
{
    int resourceIndex;

    if (!building) {
        DR_ASSERT_AT(947, retail_source_path_001fac1c, g_assertExprBuildPtr, "b");
    }

    for (resourceIndex = 0; resourceIndex < 5; ++resourceIndex) {
        Build_LaunchResource(building, resourceIndex);
    }
}
