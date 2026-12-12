#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x76fd0, 0x77054) (132 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (queue alias: provisional_sub_76fd0).
// Existing binding: @Ovl_GetEffectOrigin@12.

#include "overlay_type.h"
#include "retail_strings.h"
#include <stddef.h>

struct OverlayEffectInfo {
#ifdef DR_PORT_LP64
    unsigned char unknown00[8];
#else
    unsigned char unknown00[4];
#endif
    short width;
    short height;
};

typedef OverlayType OverlayTypeEntry;

struct Overlay {
#ifdef DR_PORT_LP64
    unsigned char unknown00[120];
#else
    unsigned char unknown00[0x4c];
#endif
    int typeIndex;
    unsigned char unknown50[4];
    int tileX;
    int tileY;
};

DR_I386_SIZE_CHECK(OverlayTypeSizeCheck, sizeof(OverlayTypeEntry) == 0x180);
DR_I386_SIZE_CHECK(OverlayTypeIdxCheck, offsetof(Overlay, typeIndex) == 0x4c);
DR_I386_SIZE_CHECK(OverlayTileXCheck, offsetof(Overlay, tileX) == 0x54);
DR_I386_SIZE_CHECK(OverlayTileYCheck, offsetof(Overlay, tileY) == 0x58);

extern const char *g_errorFile; // RVA 0x318ac4 (?g_errorFile@@3PBDB)
extern int g_errorLine;         // RVA 0x318ac8 (?g_errorLine@@3HA)

extern "C" {
extern OverlayTypeEntry g_overlayTypes[]; // RVA 0x319260 (_g_overlayTypes)
extern char g_ovlCraterEffectsSourcePath[]; // RVA 0x1e85c8: "D:\\Dev\\Projects\\DarkReign\\Ovl.c"
extern char g_ovlCraterEffectsMissingFormat[]; // RVA 0x1e85e8: "No effects for %s"

OverlayEffectInfo *__fastcall provisional_overlay_lookup_at_16510(OverlayTypeEntry *entry);
void __cdecl Game_Error(int level, const char *format, ...);
}

extern "C" void __fastcall Ovl_GetEffectOrigin(Overlay *overlay, int *outX, int *outY) {
    OverlayEffectInfo *info = provisional_overlay_lookup_at_16510(&g_overlayTypes[overlay->typeIndex]);
    if (!info) {
        g_errorFile = DR_STR(g_ovlCraterEffectsSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1049;
        Game_Error(
            4,
            DR_STR(g_ovlCraterEffectsMissingFormat, "No effects for %s"),
            &g_overlayTypes[overlay->typeIndex]);
    }

    *outX = overlay->tileX - (short)(info->width / 2);
    *outY = overlay->tileY - (short)(info->height / 2);
}
