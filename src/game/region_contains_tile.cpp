#include <math.h>
#include <stdlib.h>

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56240, 0x5631a) (218 bytes).
// Queue provenance: provisional_sub_56240.
// Source TU clue: D:\Dev\Projects\DarkReign\Region.c (between Regions_FindAtPixel at 0x56160 and Trail.c at 0x564b0).

enum RegionType {
    RT_RECTANGLE = 0,
    RT_CIRCLE = 1
};

struct Region {
    int id;
    signed int type : 8;
    unsigned int flags : 24;
    int x1;
    int y1;
    int x2;
    int y2;
};

extern "C" {

int __fastcall Region_ContainsTile(const Region *region, int tileX, int tileY)
{
    int minTileX, minTileY, maxTileX, maxTileY;
    int dx, dy, distance;
    int inside = 0;

    minTileX = region->x1 / 24;
    minTileY = region->y1 / 24;

    switch (region->type) {
    case RT_RECTANGLE:
        maxTileX = region->x2 / 24;
        maxTileY = region->y2 / 24;
        if (tileX < minTileX || tileX > maxTileX || tileY < minTileY || tileY > maxTileY) {
            inside = 0;
        } else {
            inside = 1;
        }
        break;
    case RT_CIRCLE:
        dx = abs(minTileX - tileX);
        dy = abs(minTileY - tileY);
        distance = (int)sqrt((double)(dx * dx + dy * dy));
        inside = (distance <= region->x2 / 24);
        break;
    }

    return inside;
}

}
