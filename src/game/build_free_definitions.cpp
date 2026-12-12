// LP64 override for src/build_free_definitions.cpp (Build_FreeDefinitions).
// Uses canonical BuildingType from building_full.h so sprite pointers and stride match LP64.

#include "dr_types.h"
#include "building_full.h"
#include "retail_strings.h"

extern "C" {
extern int g_gridBuildingTypeCount;                     // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;               // RVA 0x31793c
extern const char g_buildTypeAssertExpr[];              // RVA 0x1fa998: "bt"
extern const char retail_source_path_001fa99c[];        // RVA 0x1fa99c: "D:\\Dev\\Projects\\DarkReign\\Build.c"

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall Sprite_Release(dr_uptr sprite);         // RVA 0x23680
void __fastcall HealthExplosions_Clear(void *list);     // RVA 0x980e0
void __fastcall Game_FreeSlot(void *slotPtr);           // RVA 0x262e0
}

extern "C" void __fastcall Build_FreeDefinitions(void) {
    int i;
    for (i = 0; g_gridBuildingTypeCount > i; ++i) {
        BuildingType *bt = &g_gridBuildingTypes[i];
        if (!bt) {
            DR_ASSERT_FILE_AT(
                207,
                retail_source_path_001fa99c,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildTypeAssertExpr,
                "bt");
        }
        Sprite_Release(bt->primaryOverlayImage);
        Sprite_Release(bt->secondaryOverlayImage);
        if (bt->extraOverlayImage) {
            Sprite_Release(bt->extraOverlayImage);
            bt->extraOverlayImage = 0;
        }
        Sprite_Release(bt->destroyedOverlayImage);
        HealthExplosions_Clear(&bt->healthExplosions);
    }

    if (g_gridBuildingTypes) {
        Game_FreeSlot(&g_gridBuildingTypes);
    }
}
