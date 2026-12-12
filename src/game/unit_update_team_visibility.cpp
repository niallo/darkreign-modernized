#include "team_data.h"
#include "unit_state.h"
#include "unit_type.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x17dc0, 0x17e9f) (223 bytes).
// Recomputes per-team visibility flags for a unit and updates its display state
// for g_viewTeam. Uses claimed callees @provisional_Unitmisc_c_06d2a0@4
// (0x6d2a0) and @provisional_sub_1d080@12 (0x1d080) alongside semantic team,
// tile, and unit display bindings.
extern "C" {
int __fastcall Unit_IsKindFour(Unit *unit);
int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall provisional_sub_1d080(int x, int y, int team);
extern int g_viewTeam;
}

extern "C" void __fastcall Unit_UpdateTeamVisibility(Unit *unit) {
    for (int team = 0; team < 9; ++team) {
        if ((unit->type->flags & 0x10) && unit->order == 4 &&
            (unit->moveRequest == 2 || unit->moveRequest == 3)) {
            Unit_SetTeamVisibility(unit, team, 0);
        } else if (Team_HasMutualRelationship(unit->teamIndex, team, 4) ||
                   g_teamData[team].values44[unit->teamIndex]) {
            Unit_SetTeamVisibility(unit, team, 1);
        } else if (Unit_IsKindFour(unit)) {
            Unit_SetTeamVisibility(unit, team, 0);
        } else if ((unit->field08 && MapTile_IsVisible(unit->x, unit->y, team)) ||
                   (!unit->field08 && provisional_sub_1d080(unit->x, unit->y, team))) {
            Unit_SetTeamVisibility(unit, team, 1);
        } else {
            Unit_SetTeamVisibility(unit, team, 0);
        }
    }

    if (unit->visibleToTeam[g_viewTeam]) {
        Unit_ShowDisplay(unit);
    } else {
        Unit_HideDisplay(unit);
    }
}
