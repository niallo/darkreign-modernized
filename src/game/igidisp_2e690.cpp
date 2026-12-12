// LP64 override for src/igidisp_2e690.cpp (IgiDisp_DrawEditBoxZone).
// Uses canonical Zone from igizone.h (LP64 stride 136 vs local IgiEditZoneRecord stride 144).

#include "dr_types.h"
#include "graph_draw.h"
#include "igizone.h"

extern "C" {
extern unsigned char g_paletteRemaps[]; // SLIB_DAT RVA 0x36a000 (_g_paletteRemaps)

void __fastcall IgiDisp_DrawSelectionMarker(int x, int y, int width, int height,
    int color); // RVA 0x28ec0 (@IgiDisp_DrawSelectionMarker@20)
void __fastcall EditBox_Draw(EditBox *editBox); // RVA 0x712a0 (@EditBox_Draw@4)
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
    int fontIndex, const unsigned char *remap, const GraphClipRect *clip,
    GraphBitmap *dest); // RVA 0x5a900 (@Font_DrawText@32)
}

extern "C" void __fastcall IgiDisp_DrawEditBoxZone(int zoneId)
{
    IgiDisp_DrawSelectionMarker(
        zones[zoneId].lx - 1,
        zones[zoneId].ly - 1,
        zones[zoneId].rx - zones[zoneId].lx + 3,
        zones[zoneId].ry - zones[zoneId].ly + 3,
        0);

    if (zones[zoneId].chat.editing) {
        EditBox_Draw(&zones[zoneId].chat.editBox);
    } else if (zones[zoneId].chat.text) {
        provisional_sub_5a900(
            zones[zoneId].chat.textX,
            zones[zoneId].chat.textY,
            reinterpret_cast<const char *>(zones[zoneId].chat.text),
            0,
            zones[zoneId].chat.fontIndex,
            g_paletteRemaps,
            0,
            0);
    }
}
