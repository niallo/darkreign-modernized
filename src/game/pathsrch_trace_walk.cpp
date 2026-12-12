#include "dr_types.h"
#include "unit.h"
#include "unit_id.h"
#include "unit_type.h"

struct SearchPoint7b80 {
    int x;
    int y;
};

struct SearchCell7b80 {
    unsigned char unknown00[5];
    unsigned char directionFlags;
};

struct PathSearchState7b80 {
    SquadMember *unit;
    int unknown04;
    int sposX, sposY;
    int cposX, cposY;
    int dposX, dposY;
    int bestX, bestY;
    unsigned bestDist;
    unsigned goalRadius;
    unsigned iterThisTick;
    unsigned iterTotal;
    int unknown38;
};

extern "C" {
extern PathSearchState7b80 g_activeSearchUnit;
extern int g_mapWidth;
extern int g_mapHeight;
extern SearchCell7b80 **g_pathSearchRows;

extern SearchPoint7b80 g_pathSearchDirections[8];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall Team_GetRelationship(int first, int second);
int __fastcall provisional_Unitmove_c_routine_at_0x41690(SquadMember *unit, SquadMember *other);

extern const char search7b80Unit[];
extern const char search7b80MinX[];
extern const char search7b80MaxX[];
extern const char search7b80MinY[];
extern const char search7b80MaxY[];
extern const char search7b80File1565[];
extern const char search7b80File1568[];
extern const char search7b80File1569[];
extern const char search7b80File1570[];
extern const char search7b80File1571[];
}

// Provisional signed UnitType words inside UnitType::unknownce8 (+0xef0, +0xef4 -> LP64 +16).
static inline int searchTypeWord7b80(const UnitType *type, unsigned offset) {
    return *reinterpret_cast<const int *>(type->unknownce8 + (offset - 0xce8) + 16);
}

static inline int searchTileAccepts7b80(SquadMember *unit, SquadMember *other) {
    if (!other || other == unit)
        return 1;

    // Order 1, subtype 2 stores a UnitId handle at +0x64 (destinationY).
    if (unit->order == 1 && unit->destinationX == 2 &&
        UnitId_GetUnit(reinterpret_cast<UnitId *>(&unit->destinationY)) == other)
        return 1;

    if (searchTypeWord7b80(other->type, 0xef4) <= searchTypeWord7b80(unit->type, 0xef0) &&
        Team_GetRelationship(unit->teamIndex, other->teamIndex) == 1)
        return 1;

    // Order 10 stores a SquadMember* target in the first order payload word (+0x60).
    if (unit->order == 10 && unit->destinationX == reinterpret_cast<dr_iptr>(other))
        return 1;

    return provisional_Unitmove_c_routine_at_0x41690(unit, other) ? 1 : 0;
}

extern "C" int __fastcall provisional_sub_7b80() {
    unsigned steps = 0;
    SquadMember *unit = g_activeSearchUnit.unit;
    if (!unit)
        Game_Assert(1565, search7b80File1565, search7b80Unit);
    if (g_activeSearchUnit.cposX <= 0)
        Game_Assert(1568, search7b80File1568, search7b80MinX);
    if (g_activeSearchUnit.cposX >= g_mapWidth)
        Game_Assert(1569, search7b80File1569, search7b80MaxX);
    if (g_activeSearchUnit.cposY <= 0)
        Game_Assert(1570, search7b80File1570, search7b80MinY);
    if (g_activeSearchUnit.cposY >= g_mapHeight)
        Game_Assert(1571, search7b80File1571, search7b80MaxY);

    int x = g_activeSearchUnit.cposX;
    int y = g_activeSearchUnit.cposY;
    SearchCell7b80 *cell = &g_pathSearchRows[y][x];
    while (x != g_activeSearchUnit.sposX || y != g_activeSearchUnit.sposY) {
        unsigned direction = cell->directionFlags & 7;
        int nextX = x + g_pathSearchDirections[direction].x;
        int nextY = y + g_pathSearchDirections[direction].y;
        SearchCell7b80 *nextCell = &g_pathSearchRows[nextY][nextX];
        if (searchTileAccepts7b80(unit, Unit_AtTile(unit->moveLevel, x, y)))
            return 0;
        if (nextX <= 0 || nextX >= g_mapWidth || nextY <= 0 || nextY >= g_mapHeight)
            return 1;
        if (static_cast<unsigned>(g_mapHeight * g_mapWidth) < steps++)
            return 1;
        x = nextX;
        y = nextY;
        cell = nextCell;
    }
    return 1;
}
