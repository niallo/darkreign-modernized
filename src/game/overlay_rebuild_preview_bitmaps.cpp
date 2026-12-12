// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x61b00, 0x61b49) (73 bytes), queue symbol @meterrain_helper_06@4.
// Semantic symbol: @OverlayType_RebuildPreviewBitmaps@4 (Tfovl.c).
// Profile: vc42-squad.
// Frees any existing preview bitmap on each registered OverlayType, rebuilds it
// via OverlayType_BuildPreviewBitmap, and invokes the optional progress callback.

#include "overlay_type.h"
#include "retail_strings.h"

extern "C" {
extern OverlayType g_overlayTypes[150];                   // RVA 0x319260
extern const char g_overlayProgressEmptyText[];           // RVA 0x1e1888 ("")
int __fastcall OverlayType_GetCount();                    // RVA 0x75370
void __fastcall OverlayType_BuildPreviewBitmap(OverlayType *type); // RVA 0x60a20
}

extern "C" void __fastcall OverlayType_RebuildPreviewBitmaps(void (__fastcall *progressCallback)(const char *)) {
    int count = OverlayType_GetCount();
    for (int i = 0; i < count; ++i) {
        OverlayType *type = &g_overlayTypes[i];
        if (type->bitmap.pixels)
            Graph_FreeBitmap(&type->bitmap);
        OverlayType_BuildPreviewBitmap(type);
        if (progressCallback)
            progressCallback(DR_STR(g_overlayProgressEmptyText, ""));
    }
}
