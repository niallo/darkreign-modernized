// LP64 override for src/recovery_2be30.cpp (IgiDisp_DrawOverviewArea).
// Uses canonical OverviewArea from building_full.h.
#include "building_full.h"
#include "team_data_full.h"

extern "C" {
void *__fastcall BuildId_Get(void *buildId);
extern void *g_igiSelectedBuilding;
extern unsigned char *g_overviewBitmap;
extern int g_mapWidth;
}

extern "C" void __fastcall IgiDisp_DrawOverviewArea(OverviewArea *area) {
    unsigned char color;
    void *building = BuildId_Get(&area->buildingId);
    if (building && building == g_igiSelectedBuilding) {
        color = 0x0f;
    } else if (area->team < 8) {
        color = (unsigned char)g_teamData[area->team].paletteRamp;
    } else {
        color = 0x18;
    }

    for (int x = area->tileX; x < area->tileX + area->width; ++x) {
        for (int y = area->tileY; y < area->tileY + area->height; ++y) {
            g_overviewBitmap[y * g_mapWidth + x] = color;
        }
    }
}
