#include "unit.h"

struct UnitTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitTeamIterator_Start(
    UnitTeamIterator *iterator, int team, int relationshipMask, int movementType);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);
void __fastcall Fog_RemoveUnitCoverage(SquadMember *unit);
void __fastcall Fog_AddUnitCoverage(SquadMember *unit);
void __fastcall Unit_UpdatePartMotion(SquadMember *unit);
void __fastcall Unit_UpdatePartPalette(SquadMember *unit);

extern const char g_unitsRefreshTeamCondition[] = "team >= 0 && team < TEAM_MAXTEAMS";
extern const char g_unitsRefreshTeamFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
}

extern "C" void __fastcall Units_RefreshTeamRelations(int team) {
    if (team < 0 || team >= 9)
        Game_Assert(2298, g_unitsRefreshTeamFile, g_unitsRefreshTeamCondition);

    UnitTeamIterator iterator;
    // Mask zero keeps the given team. Mode six visits every active movement list.
    UnitTeamIterator_Start(&iterator, team, 0, 6);
    for (;;) {
        SquadMember *unit = UnitTeamIterator_Next(&iterator);
        if (!unit)
            return;
        Fog_RemoveUnitCoverage(unit);
        Fog_AddUnitCoverage(unit);
        Unit_UpdatePartMotion(unit);
        Unit_UpdatePartPalette(unit);
    }
}
