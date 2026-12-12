#include "dr_types.h"
#include "unit.h"
#include "unit_id.h"
#include <stdlib.h>

struct MapElement {
    unsigned short words[7];
};

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern const char retail_source_path_001c39b8[];
SquadMember *__fastcall Unit_AtTile(int, int, int);
int __fastcall Team_GetRelationship(int, int);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
int __fastcall provisional_Unitmove_c_routine_at_0x41690(SquadMember *, SquadMember *);
}

static inline int typeField(const UnitType *type, unsigned offset) {
    return *reinterpret_cast<const int *>(reinterpret_cast<const char *>(type) + offset);
}

static inline int acceptsTile(SquadMember *unit, int x, int y) {
    SquadMember *other = Unit_AtTile(unit->moveLevel, x, y);
    if (!other || unit == other)
        return 1;
    if (unit->order == 1 && unit->destinationX == 2 &&
        UnitId_GetUnit(reinterpret_cast<UnitId *>(&unit->destinationY)) == other)
        return 1;
    if (typeField(unit->type, 0xef0) >= typeField(other->type, 0xef4) &&
        Team_GetRelationship(unit->teamIndex, other->teamIndex) == 1)
        return 1;
    if ((unit->order == 10 && unit->destinationX == reinterpret_cast<dr_iptr>(other)) ||
        provisional_Unitmove_c_routine_at_0x41690(unit, other))
        return 1;
    return 0;
}

static inline int inside(int value, int limit) {
    return value > 0 && value < limit;
}

extern "C" int __fastcall provisional_sub_6670(SquadMember *unit, int fromX, int fromY,
                                              int x, int y) {
    if (acceptsTile(unit, x, y) ||
        (Line_MapElementAt(fromX, fromY, retail_source_path_001c39b8, 949)->words[6] & 0x3e0) == 0xa0)
        return 0;
    unsigned radius;
    for (radius = 1; radius < unsigned(g_mapWidth + g_mapHeight); ++radius) {
        unsigned left = x - radius;
        if (inside(left, g_mapWidth))
            for (unsigned row = y - radius; row < y + radius; ++row)
                if (inside(row, g_mapHeight) && acceptsTile(unit, left, row))
                    return abs(x - int(left)) + abs(y - int(row));

        unsigned right = x + radius;
        if (inside(right, g_mapWidth))
            for (unsigned row = y - radius + 1; row <= y + radius; ++row)
                if (inside(row, g_mapHeight) && acceptsTile(unit, right, row))
                    return abs(x - int(right)) + abs(y - int(row));

        unsigned top = y - radius;
        if (inside(top, g_mapHeight))
            for (unsigned col = left; col < right; ++col)
                if (inside(col, g_mapWidth) && acceptsTile(unit, col, top))
                    return abs(x - int(col)) + abs(y - int(top));

        unsigned bottom = y + radius;
        if (inside(bottom, g_mapHeight))
            for (unsigned col = left + 1; col <= right; ++col)
                if (inside(col, g_mapWidth) && acceptsTile(unit, col, bottom))
                    return abs(x - int(col)) + abs(y - int(bottom));
    }
    return radius;
}
