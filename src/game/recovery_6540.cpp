#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x6540, 0x6668) (296 bytes), Pathsrch.c.
// Queue provisional symbol: provisional_sub_6540.
// Semantic name: PathSearch_CanStepToTile.
// Checks whether a unit can step from (curX, curY) to (nextX, nextY),
// accounting for terrain entry, blocking overlay/tile state, tile occupant
// passability (moving, same move request, attack/enter target, rundown, or
// unit-move fallback), and current-tile terrain class fallback.

#include "map_element.h"
#include "retail_strings.h"
#include "unit_full.h"
#include "unit_id.h"
#include "unit_type.h"

extern "C" {
extern char retail_source_path_001c3990[];

int __fastcall Team_GetRelationship(int teamA, int teamB);
Unit *__fastcall UnitId_GetUnit(UnitId *unitId);
int __fastcall provisional_Unitmove_c_routine_at_0x41690(Unit *unit, Unit *occupant);
int __fastcall Unit_CanEnterTile(Unit *unit, int curX, int curY, int nextX, int nextY);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
Unit *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall provisional_sub_6dcb0(UnitType *type, int x, int y);
}

static inline int UnitType_RundownAttack(const UnitType *type) {
    return *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(type) + 0xef0);
}

static inline int UnitType_RundownDefence(const UnitType *type) {
    return *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(type) + 0xef4);
}

static inline int PathSearch_CanPassTileTerrain(
    Unit *unit, int curX, int curY, int nextX, int nextY) {
    return Unit_CanEnterTile(unit, curX, curY, nextX, nextY) &&
           !provisional_sub_6dcb0(unit->type, nextX, nextY);
}

static inline int PathSearch_CanPassTileOccupant(Unit *unit, int nextX, int nextY) {
    Unit *occupant = Unit_AtTile(unit->moveLevel, nextX, nextY);
    return occupant == 0 ||
           occupant->motionState == 1 ||
           (occupant->activeMoveRequest != 0 &&
            unit->activeMoveRequest == occupant->activeMoveRequest) ||
           (unit->order == 1 && unit->destinationX == 2 &&
            UnitId_GetUnit(reinterpret_cast<UnitId *>(&unit->destinationY)) == occupant) ||
           (UnitType_RundownDefence(occupant->type) <= UnitType_RundownAttack(unit->type) &&
            Team_GetRelationship(unit->teamIndex, occupant->teamIndex) == 1) ||
           (unit->order == 10 &&
            unit->destinationX == reinterpret_cast<dr_iptr>(occupant)) ||
           provisional_Unitmove_c_routine_at_0x41690(unit, occupant) != 0;
}

extern "C" int __fastcall PathSearch_CanStepToTile(
    Unit *unit, int curX, int curY, int nextX, int nextY) {
    if (!PathSearch_CanPassTileTerrain(unit, curX, curY, nextX, nextY)) {
        return 0;
    }
    if (PathSearch_CanPassTileOccupant(unit, nextX, nextY)) {
        return 1;
    }
    return (Line_MapElementAt(
                curX,
                curY,
                DR_STR(retail_source_path_001c3990,
                       "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c"),
                925)->words[6] & 0x3e0) == 0xa0;
}
