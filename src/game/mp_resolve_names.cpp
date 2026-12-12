// LP64 override for src/mp_resolve_names.cpp:
// Reads side slot from BuildingType::low224 (bits 8..15) using the LP64
// building_full.h layout instead of hardcoded i386 offset +0x224.

#include <string.h>
#include "building_full.h"
#include "game_error.h"
#include "retail_strings.h"

extern "C" {
extern int mpNamesPending;
extern char *mpDefinitionNames[200][6];
extern const char retail_source_path_001da21c[];
extern const char mpMissingDefinition[];
BuildingType *__fastcall Mp_FindDefinition(const char *name);
void __fastcall Game_FreeSlot(void *slot);

void __fastcall Mp_ResolveDefinitionNames()
{
    if (mpNamesPending == 1) {
        for (int rowIdx = 0; rowIdx < 200; ++rowIdx) {
            char **row = mpDefinitionNames[rowIdx];
            BuildingType *resolved[6];
            memset(resolved, 0, sizeof(resolved));
            for (int i = 0; i < 6; ++i) {
                if (row[i]) {
                    BuildingType *definition = Mp_FindDefinition(row[i]);
                    if (!definition) {
                        g_errorFile = DR_STR(retail_source_path_001da21c, "D:\\Dev\\Projects\\DarkReign\\Mp.c");
                        g_errorLine = 676;
                        Game_Error(4, DR_STR(mpMissingDefinition, "Unable to find building type '%s'"), row[i]);
                    }
                    signed char slot = static_cast<signed char>((definition->low224 >> 8) & 0xffu);
                    if (slot >= 0 && slot < 6) {
                        resolved[slot] = definition;
                    }
                    Game_FreeSlot(&row[i]);
                }
            }
            memcpy(row, resolved, sizeof(resolved));
        }
    }
    mpNamesPending = 0;
}
}
