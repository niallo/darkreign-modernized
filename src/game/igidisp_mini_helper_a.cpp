// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x56160, 0x5623f) (223 bytes).
// Retail TU: D:\Dev\Projects\DarkReign\Region.c (adjacent to Regions_ForEach at 0x56100
// and region creation at 0x56010, sharing global regions list _regions_330334).
// Queue hint: @provisional_056160@8. Semantic name: Regions_FindAtPoint.

#include "genllist_types.h"
#include <math.h>
#include <stdlib.h>

extern "C" {

// Retail global regions list pointer at RVA 0x330334 (bound as _regions_330334).
extern GenList *regions_330334;

// Canonical GLL bindings in config/bindings.json:
// 0x6ac30 (@GLL_MoveToFirst@4), 0x6ab30 (@GLL_GetCurrentNode@4), 0x6ae90 (@GLL_MoveNext@4).
extern void __fastcall provisional_sub_6ac30(GenList *gll);
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);
extern void __fastcall provisional_sub_6ae90(GenList *gll);

typedef struct MapRegion {
    int id;
    int shapeType : 8;
    union {
        struct {
            int minX;
            int minY;
            int maxX;
            int maxY;
        } rect;
        struct {
            int centerX;
            int centerY;
            int radius;
        } circle;
    } bounds;
    unsigned char teamData[36];
} MapRegion;

MapRegion *__fastcall Regions_FindAtPoint(int x, int y)
{
    provisional_sub_6ac30(regions_330334);
    while (!GLL_OffRight(regions_330334)) {
        MapRegion *region = (MapRegion *)GLL_GetCurrentReference(regions_330334);
        switch (region->shapeType) {
        case 0:
            if (region->bounds.rect.minX <= x &&
                region->bounds.rect.maxX >= x &&
                region->bounds.rect.minY <= y &&
                region->bounds.rect.maxY >= y) {
                return region;
            }
            break;
        case 1: {
            int dy, dx;
            dx = abs(region->bounds.circle.centerX - x);
            dy = abs(region->bounds.circle.centerY - y);
            if ((int)sqrt((double)(dy * dy + dx * dx)) <= region->bounds.circle.radius) {
                return region;
            }
            break;
        }
        }
        provisional_sub_6ae90(regions_330334);
    }
    return 0;
}

}
