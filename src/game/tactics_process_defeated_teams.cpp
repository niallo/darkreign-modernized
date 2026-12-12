// LP64 override for src/tactics_process_defeated_teams.cpp (Tactics_ProcessDefeatedTeams).
// Uses canonical LP64 TeamData (team_data.h) instead of i386 0x274 stride.
#include "dr_types.h"
#include "team_data.h"
#include "unit_area_iterator.h"

struct Building;

struct TeamIterator {
    alignas(8) unsigned storage[16];
};

extern "C" {
void __fastcall BuildTeamIterator_Start(TeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(TeamIterator *iterator);
void __fastcall Build_SetHealth(Building *building, int health);
void __fastcall UnitTeamIterator_Start(TeamIterator *iterator, int team, int relationshipMask, int movementType);
MapgridUnit *__fastcall UnitTeamIterator_Next(TeamIterator *iterator);
void __fastcall notifyOwner(MapgridUnit *unit, int health);
void __fastcall Unit_Destroy(MapgridUnit *unit);

void __fastcall Tactics_ProcessDefeatedTeams() {
    TeamIterator iterator;
    for (int team = 0; team < 9; ++team) {
        if (g_teamData[team].unknown11c[0]) {
            unsigned char hasRemainingAssets = 0;

            BuildTeamIterator_Start(&iterator, team, 0);
            Building *building;
            while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
                hasRemainingAssets = 1;
                Build_SetHealth(building, 0);
            }

            UnitTeamIterator_Start(&iterator, team, 0, 6);
            MapgridUnit *unit;
            while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
                hasRemainingAssets = 1;
                notifyOwner(unit, 0);
            }

            MapgridUnit **offMapHead = reinterpret_cast<MapgridUnit **>(g_teamData[team].unknownE0);
            while (*offMapHead != 0) {
                hasRemainingAssets = 1;
                Unit_Destroy(*offMapHead);
            }

            if (!hasRemainingAssets) {
                g_teamData[team].unknown11c[0] = 0;
            }
        }
    }
}
}
