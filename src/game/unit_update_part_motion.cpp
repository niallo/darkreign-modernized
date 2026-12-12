#include "building_id.h"
#include "team.h"
#include "unit_full.h"
#include "unit_part.h"
#include "unit_type.h"

extern "C" {
void __fastcall UnitPart_SetDisplayState(UnitPart *part, unsigned state);
extern int g_viewTeam;
}

static inline int partDisplayMode(const UnitType *type) {
    // tfunit_91030.cpp: isDecoy (i386 +0xd98) -> LP64 3512 (+16 after emp/terraform ptrs).
    return *reinterpret_cast<const int *>(type->unknownce8 + (0xd98 - 0xce8) + 16);
}

static inline BuildId *unitMotionBuildIds(SquadMember *unit) {
    return &unit->sourceBuilding;
}

extern "C" void __fastcall Unit_UpdatePartMotion(SquadMember *unit) {
    unsigned state = 0;
    if (!(unit->flags & 2)) {
        state = 7;
    } else if (unit->flags & 8) {
        state = Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4) ? 3 : 7;
    } else if (partDisplayMode(unit->type) == 1 &&
               Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4)) {
        state = 6;
    } else if (unit->field08 == 4) {
        if (!Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4)) {
            state = 7;
        } else {
            Building *building = BuildId_Get(unitMotionBuildIds(unit));
            if (!building || building->state == 9 || building->state == 10)
                state = 1;
            else
                state = 6;
        }
    } else if ((unit->type->flags & 0x4000) && (unit->flags & 4)) {
        if (!Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4)) {
            switch (static_cast<int>(unit->motionState)) {
            case 1:
            case 2:
                state = 3;
                break;
            default:
                state = 5;
                break;
            }
        } else {
            state = 3;
        }
    } else if (Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4)) {
        Building *building = BuildId_Get(&unit->destinationBuilding);
        if (building && (building->state == 9 || building->state == 10))
            state = 1;
    }

    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_SetDisplayState(part, state);
}
