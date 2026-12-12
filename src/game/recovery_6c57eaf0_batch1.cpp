// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x3c3e0, 0x3c44c) (108 bytes).
// Retail binding alias: @meterrain_helper_04@4 (called at RVA 0xe31c3 with
// ProgressDialog_Update @ 0xf38c0 in ECX).
//
// Reloads the four sprite pointers of each BuildingDefinition entry
// (stride 0x2cc) via Textfile_ReloadSprite (0x4b60) and reports progress via
// the optional __fastcall callback using the empty string at 0x1d3dec.

#include "building_full.h"
#include "retail_strings.h"

extern "C" {

void __fastcall Textfile_ReloadSprite(int sprite); // RVA 0x4b60

extern int g_gridBuildingTypeCount;               // RVA 0x31791c (_g_gridBuildingTypeCount)
extern BuildingType *g_gridBuildingTypes;         // RVA 0x31793c (_buildingDefinitions)
extern const char g_gridReloadProgressContext[];  // RVA 0x1d3dec (_g_gridReloadProgressContext, "")

void __fastcall BuildingTypes_ReloadSprites(void (__fastcall *progressCallback)(const char *)) {
    int i;
    for (i = 0; i < g_gridBuildingTypeCount; ++i) {
        Textfile_ReloadSprite(g_gridBuildingTypes[i].secondaryOverlayImage);
        Textfile_ReloadSprite(g_gridBuildingTypes[i].primaryOverlayImage);
        Textfile_ReloadSprite(g_gridBuildingTypes[i].destroyedOverlayImage);
        if (g_gridBuildingTypes[i].extraOverlayImage != 0) {
            Textfile_ReloadSprite(g_gridBuildingTypes[i].extraOverlayImage);
        }
        if (progressCallback != 0) {
            progressCallback(DR_STR(g_gridReloadProgressContext, ""));
        }
    }
}

} // extern "C"
