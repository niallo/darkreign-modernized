// Standalone Unitmisc.c routine at RVA 0x6d5f0 (isolated from src/unitmisc.cpp
// to preserve VC4.2 jump-table label numbering on existing exact anchors).
#include "unit.h"
#include "map_element.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
int __fastcall Map_IsInteriorTile(int x, int y);
int __fastcall UnitType_GetTilePassability(UnitType *type, int x, int y,
                                           int *speed, int *maxSlope);

extern const char g_unitSearchCondition100[];
extern const char retail_source_path_001e5d0c[];
extern const char retail_source_path_001e5d34[];
}

static inline unsigned short terrainAt6d5f0(int x, int y) {
    const MapElement *tile = Line_MapElementAt(x, y, retail_source_path_001e5d34, 113);
    return (unsigned short)((tile->words[6] & 0x3e0) >> 5);
}

static inline int canUseSearchTile6d5f0(SquadMember *unit, int x, int y) {
    if (!unit)
        Game_Assert(100, retail_source_path_001e5d0c, g_unitSearchCondition100);
    int valid = Map_IsInteriorTile(x, y) && !Unit_AtTile(unit->moveLevel, x, y)
        && UnitType_GetTilePassability(unit->type, x, y, 0, 0);
    if (valid && unit->moveLevel == 1) {
        int terrain = terrainAt6d5f0(x, y);
        switch (terrain) {
        case 5: return 0;
        default: return 1;
        }
    }
    return valid;
}

extern "C" int __fastcall provisional_sub_6d5f0(SquadMember *unit, int x, int y,
                                                 int *outX, int *outY, int radius) {
    int distance, dy;
    for (distance = 0; distance <= radius; ++distance) {
        for (dy = 0; dy <= distance; ++dy) {
            int dx = distance - dy;
            *outX = x + dx;
            *outY = y + dy;
            if (canUseSearchTile6d5f0(unit, *outX, *outY))
                return 1;
            *outX = x + dx;
            *outY = y - dy;
            if (canUseSearchTile6d5f0(unit, *outX, *outY))
                return 1;
            *outX = x - dx;
            *outY = y + dy;
            if (canUseSearchTile6d5f0(unit, *outX, *outY))
                return 1;
            *outX = x - dx;
            *outY = y - dy;
            if (canUseSearchTile6d5f0(unit, *outX, *outY))
                return 1;
        }
    }
    return 0;
}
