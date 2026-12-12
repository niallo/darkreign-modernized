// LP64 override for src/team_alert_idle_units_to_target.cpp (Team_AlertIdleUnitsToTarget).
// Uses g_drTeamArtilleryList[team] (populated by port/overrides/unit_update_all.cpp)
// and canonical LP64 SquadMember (unit_state.h) instead of i386 0x274 TeamData stride.

#include "unit_id.h"
#include "unit_state.h"
#include "unitlist_layout.h"

struct ProjectileTarget;

struct UnitListNode {
    UnitId unitId;
    UnitListNode *next;
};

extern "C" {
extern UnitList g_drTeamArtilleryList[9];

int __fastcall Ai_IsTeamActive(int team);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, ProjectileTarget *target);
void __fastcall UnitAct_OrderAttack(
    SquadMember *unit, ProjectileTarget *target, int x, int y, int guardX, int guardY);

void __fastcall Team_AlertIdleUnitsToTarget(int team, ProjectileTarget *target) {
    if (team < 0 || team >= 9 || !Ai_IsTeamActive(team)) {
        return;
    }

    for (UnitListNode *node = g_drTeamArtilleryList[team].head; node != 0; node = node->next) {
        SquadMember *unit = UnitId_GetUnit(&node->unitId);
        if (unit && unit->order == 0 && UnitAct_CanEngageTarget(unit, target)) {
            unit->activeTenacity = 0;
            UnitAct_OrderAttack(unit, target, unit->x, unit->y, -1, -1);
        }
    }
}
}
