// Reconstruction of Build.c routine at RVA 0xcbb90..0xcbf1f (911 bytes).
// Target: GOG 2.1.0.46 DKREIGN.EXE (@Build_FindNearestFootprintTile@40)
// Source unit: D:\Dev\Projects\DarkReign\Build.c (line 5320 / 0x14c8)
// Profile: vc42-squad

#include "map_element.h"
#include "retail_strings.h"
#include "unit.h"
#include <stdlib.h>

struct BuildingEffectCell {
    unsigned char effect;
    unsigned char flags;
};

struct BuildingEffectGrid {
    const char *spriteName;
    short width;
    short height;
    BuildingEffectCell *cells;
};

struct BuildingDefinition {
#ifdef DR_PORT_LP64
    unsigned char unknown00[16]; // arm64: effects at 16 (building_full.h)
#else
    unsigned char unknown00[8];
#endif
    BuildingEffectGrid *effects;
};

extern "C" {

extern int g_mapWidth;
extern int g_mapHeight;

extern const char retail_source_path_001fb7b8[];
extern const char retail_source_path_001fb7dc[];

const MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall provisional_sub_6dcb0(UnitType *type, int x, int y);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);

int __fastcall Build_FindNearestFootprintTile(
    BuildingDefinition *definition,
    int buildingTileX,
    int buildingTileY,
    SquadMember *unit,
    int fromTileX,
    int fromTileY,
    int adjacentMode,
    int team,
    int *outX,
    int *outY)
{
    BuildingEffectGrid *effects = definition->effects;
    if (!effects) {
        return 0;
    }

    int endX = buildingTileX + effects->width;
    int endY = buildingTileY + effects->height;
    int bestDist = 0x7fffffff;
    int bestX;
    int bestY;
    int maxFootprintX = endX - 1;
    int maxFootprintY = endY - 1;

    if (adjacentMode == 1) {
        int minX = (buildingTileX - 1 > 1) ? (buildingTileX - 1) : 1;
        int minY = (buildingTileY - 1 > 1) ? (buildingTileY - 1) : 1;
        int maxX = (endX < g_mapWidth) ? endX : (g_mapWidth - 1);
        int maxY = (endY < g_mapHeight) ? endY : (g_mapHeight - 1);

        for (int y = minY; y <= maxY; ++y) {
            for (int x = minX; x <= maxX; ++x) {
                unsigned short terrain1 =
                    Line_MapElementAt(
                        x,
                        y,
                        DR_STR(retail_source_path_001fb7b8, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                        5320)->words[6] & 0x3e0;
                if (terrain1 != 0x3e0) {
                    unsigned short terrain2 =
                        Line_MapElementAt(
                            x,
                            y,
                            DR_STR(retail_source_path_001fb7dc, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                            5320)->words[6] & 0x3e0;
                    if (terrain2 != 0x40) {
                        continue;
                    }
                }

                // Retail passes (buildingTileX + x, buildingTileY + y) here even though
                // x and y are already absolute map coordinates in adjacentMode == 1.
                if (team != -1 && !MapTile_IsVisible(buildingTileX + x, buildingTileY + y, team)) {
                    continue;
                }

                if (unit) {
                    if (provisional_sub_6dcb0(unit->type, x, y)) {
                        continue;
                    }
                    SquadMember *occupant = Unit_AtTile(unit->moveLevel, x, y);
                    if (occupant && unit != occupant) {
                        continue;
                    }
                }

                int localMinX = (x - 1 >= buildingTileX) ? (x - buildingTileX - 1) : 0;
                int localMinY = (y - 1 >= buildingTileY) ? (y - buildingTileY - 1) : 0;
                int localMaxX = (x + 1 > maxFootprintX) ? (maxFootprintX - buildingTileX) : (x - buildingTileX + 1);
                int localMaxY = (y + 1 > maxFootprintY) ? (maxFootprintY - buildingTileY) : (y - buildingTileY + 1);

                unsigned char found = 0;
                for (int fy = localMinY; localMaxY >= fy && !found; ++fy) {
                    for (int fx = localMinX; localMaxX >= fx; ++fx) {
                        unsigned char effect = effects->cells[fy * effects->width + fx].effect;
                        if (effect != 31 && effect != 4) {
                            int dist = abs(fromTileY - y) + abs(fromTileX - x);
                            if (bestDist >= dist) {
                                bestDist = dist;
                                bestX = x;
                                bestY = y;
                            }
                            found = 1;
                            break;
                        }
                    }
                }
            }
        }
    } else {
        BuildingEffectCell *cell = effects->cells;
        for (int ry = 0; ry < effects->height; ++ry) {
            for (int rx = 0; rx < effects->width; ++rx) {
                unsigned char effect = cell->effect;
                ++cell;
                if (effect == 31 || effect == 4) {
                    continue;
                }

                if (team != -1 && !MapTile_IsVisible(buildingTileX + rx, buildingTileY + ry, team)) {
                    continue;
                }

                if (unit) {
                    int tileY = buildingTileY + ry;
                    int tileX = buildingTileX + rx;
                    if (provisional_sub_6dcb0(unit->type, tileX, tileY)) {
                        continue;
                    }
                    SquadMember *occupant = Unit_AtTile(unit->moveLevel, tileX, tileY);
                    if (occupant && unit != occupant) {
                        continue;
                    }
                }

                int dist = abs(fromTileX - buildingTileX - rx) + abs(fromTileY - buildingTileY - ry);
                if (bestDist >= dist) {
                    bestDist = dist;
                    bestX = buildingTileX + rx;
                    bestY = buildingTileY + ry;
                }
            }
        }
    }

    if (bestDist == 0x7fffffff) {
        return 0;
    }

    *outX = bestX;
    *outY = bestY;
    return 1;
}

}
