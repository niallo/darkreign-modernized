#include "unit.h"
#include "unit_type.h"
#include "map_element.h"
#include "region_effects.h"
#include "retail_strings.h"

extern "C" {
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char g_unitTileMoveCostToFile[];   // retail RVA 0x1d56bc (retail_source_path_001d56bc)
extern const char g_unitTileMoveCostFromFile[]; // retail RVA 0x1d56e4 (retail_source_path_001d56e4)
extern float pathCostByClass[];
}

// GOG 2.1.0.46 DKREIGN.EXE decoded [0x412f0, 0x413b8) (200 bytes), Unitmove.c.
// Formerly queued as @provisional_UnitTileCost_412f0@20.
// Computes the pathfinding step cost from (fromX, fromY) to (toX, toY) using
// the destination tile's terrain speed class and the elevation delta.
extern "C" float __fastcall Unit_GetTileMoveCost(SquadMember *unit,
    int fromX, int fromY, int toX, int toY) {
    int speed = 100;
    int heightDiff = 0;
    MapElement *toTile = Line_MapElementAt(toX, toY,
        DR_STR(g_unitTileMoveCostToFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"), 233);
    MapElement *fromTile = Line_MapElementAt(fromX, fromY,
        DR_STR(g_unitTileMoveCostFromFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"), 234);
    EffectRecord *effects = reinterpret_cast<EffectRecord *>(unit->type->effects);
    if (effects) {
        unsigned int variant = (unsigned short)((toTile->words[6] & 0x3e0) >> 5);
        unsigned int terrain = 16;
        if (variant == 31) {
            unsigned short tileWord = toTile->words[2];
            terrain = tileWord & 0xf;
            variant = (unsigned short)((tileWord & 0x1c0) >> 6);
        }
        speed = effects->speed[terrain * 8 + variant];
    }
    if (unit->field08 != 4 && unit->field08 != 0) {
        heightDiff = (toTile->words[6] & 31) - (fromTile->words[6] & 31);
        if (heightDiff < 0)
            heightDiff = -heightDiff;
    }
    return pathCostByClass[(heightDiff << 8) + speed];
}
