// LP64 override for src/mapview_find_unit_at_pixel.cpp (MapView_FindUnitAtPixel, RVA 0x28bb0).
// Uses canonical LP64 SquadMember (unit.h) so unit->x and unit->y read the true
// LP64 world pixel position instead of i386 +0x134/+0x138.

#include "unit.h"

extern "C" {
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int tileX, int tileY);
}

extern "C" SquadMember *__fastcall MapView_FindUnitAtPixel(int pixelX, int pixelY)
{
    int minX = pixelX - 12;
    int maxX = minX + 24;
    int minY = pixelY - 12;
    int maxY = minY + 24;
    int centerTileX = (pixelX + 12) / 24;
    int centerTileY = (pixelY + 12) / 24;
    int tileX;

    for (tileX = centerTileX - 1; tileX < centerTileX + 1; tileX++) {
        int tileY;
        for (tileY = centerTileY - 1; tileY < centerTileY + 1; tileY++) {
            if (Map_IsInteriorTile(tileX, tileY)) {
                unsigned char moveLevel;
                for (moveLevel = 0; moveLevel < 3; moveLevel++) {
                    SquadMember *unit = Unit_AtTile(moveLevel, tileX, tileY);
                    if (unit != 0) {
                        int unitPx = *reinterpret_cast<const int *>(unit->unknown134 + 0);
                        int unitPy = *reinterpret_cast<const int *>(unit->unknown134 + 4);
                        if (unitPx >= minX && unitPx <= maxX &&
                            unitPy >= minY && unitPy <= maxY) {
                            return unit;
                        }
                    }
                }
            }
        }
    }

    return 0;
}
