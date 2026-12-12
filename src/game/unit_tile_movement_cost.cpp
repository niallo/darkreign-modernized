#include <stdlib.h>
#include "unit.h"
#include "unit_type.h"

// Names remain provisional. MapElement layout is shared with src/line.cpp.
#include "map_element.h"
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall UnitType_GetTilePassability(UnitType *type, int x, int y,
                                          int *speed, int *maxSlope);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char movementCondition[], movementAssertFile[];
extern const char movementToTileFile[], movementFromTileFile[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x413c0,0x414ad).
// Caller RVA 0x4372a supplies unit, fromX, fromY, toX, toY, speedOut.
extern "C" int __fastcall provisional_sub_413c0(SquadMember *u,
    int fromX, int fromY, int toX, int toY, int *speedOut) {
    int maxSlope;
    if (!u)
        Game_Assert(285, movementAssertFile, movementCondition);
    UnitType_GetTilePassability(u->type, toX, toY, speedOut, &maxSlope);
    int cost = u->type->speed * *speedOut * 200;
    if (u->field08 != 4 && u->field08 != 0) {
        int nextHeight = Line_MapElementAt(toX, toY, movementToTileFile, 293)->words[6] & 31;
        int fromHeight = Line_MapElementAt(fromX, fromY, movementFromTileFile, 293)->words[6] & 31;
        nextHeight -= fromHeight;
        nextHeight = abs(nextHeight);
        float scale = (17 - nextHeight) * (1.0f / 17.0f);
        cost = (int)(scale * cost);
    }
    cost /= 20000;
    if (cost >= 59) cost = 59;
    if (cost <= 1) cost = 1;
    return cost;
}
