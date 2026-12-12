// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA 0x6d4f0.
// Original function name is unknown. Iterator storage follows the existing
// UnitTeamIterator units; x/y use the source-supported SquadMember view.
#include "unit.h"
#include <stdlib.h>

struct UnitTeamIterator { unsigned storage[16]; };
extern "C" {
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *, int team, int relationshipMask, int movementType);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *);
unsigned __fastcall Line_HypotenuseAt(int x, int y, const char *file, int line);
extern const char unitmiscFile6d4f0[];

int __fastcall provisional_sub_6d4f0(int x, int y, unsigned limit, int team, int relationshipMask) {
    UnitTeamIterator iterator;
    UnitTeamIterator_Start(&iterator, team, relationshipMask, 6);
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        if (Line_HypotenuseAt(abs(x - unit->x), abs(y - unit->y), unitmiscFile6d4f0, 667) / 100 <= limit)
            return 1;
    }
    return 0;
}

// RVA 0x6d580 (101 B) - retail @Unit_AnyWithinRect@24
int __fastcall Unit_AnyWithinRect(int x1, int y1, int x2, int y2, int team, int relationshipMask) {
    UnitTeamIterator iter;
    UnitTeamIterator_Start(&iter, team, relationshipMask, 6);
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&iter)) != 0) {
        if (unit->x >= x1 && unit->x <= x2 &&
            unit->y >= y1 && unit->y <= y2) {
            return 1;
        }
    }
    return 0;
}
}
