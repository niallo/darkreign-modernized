// LP64 override for src/build_free_type_definition.cpp (RVA 0xc33b0).
// Uses canonical LP64 BuildingType from building_full.h and passes full 64-bit
// Sprite pointers (dr_uptr) to Sprite_Release.

#include "building_full.h"
#include "retail_strings.h"

extern "C" {
extern const char g_buildTypeAssertExpr[];              // RVA 0x1fa998: "bt"
extern const char retail_source_path_001fa99c[];        // RVA 0x1fa99c: "D:\\Dev\\Projects\\DarkReign\\Build.c"

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall Sprite_Release(dr_uptr spritePtr);      // RVA 0x23680
void __fastcall HealthExplosions_Clear(void *list);     // RVA 0x980e0
}

extern "C" void __fastcall Build_FreeTypeDefinition(BuildingType *bt) {
    if (!bt) {
        DR_ASSERT_FILE_AT(
            207,
            retail_source_path_001fa99c,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildTypeAssertExpr,
            "bt");
    }

    if (bt->primaryOverlayImage) {
        Sprite_Release(bt->primaryOverlayImage);
    }
    if (bt->secondaryOverlayImage) {
        Sprite_Release(bt->secondaryOverlayImage);
    }
    if (bt->extraOverlayImage) {
        Sprite_Release(bt->extraOverlayImage);
        bt->extraOverlayImage = 0;
    }
    if (bt->destroyedOverlayImage) {
        Sprite_Release(bt->destroyedOverlayImage);
    }
    HealthExplosions_Clear(&bt->healthExplosions);
}
