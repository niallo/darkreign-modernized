// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xaa470,0xaa6ae).
// Descriptive name, not proven original spelling. ECX is a FILE* argument.
#include <stdio.h>
#include "unit_full.h"
#include "unit_type.h"
#include "team_data_full.h"
#include "retail_strings.h"
struct Waypoint { int kind, x, y, group; Waypoint *next, *previous; };
struct Trail { Waypoint *head, *tail; };
struct UnitTeamIterator { unsigned storage[16]; };
extern "C" {
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *, int team, int relationships, int movement);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *);
// Semantic alias of legacy @provisional_sub_64100@4; clears stale BuildIds.
int __fastcall provisional_sub_64100(BuildId *);
extern const char g_tfscenUnitHeader[];
extern const char g_tfscenTeamHeader[];
extern const char g_tfscenDefaultTeamCommand[];
extern const char g_tfscenOneIntegerFormat[];
extern const char g_tfscenPutUnitCommand[];
extern const char g_tfscenUnitFormat[];
extern const char g_tfscenPutDamagedUnitCommand[];
extern const char g_tfscenDamagedUnitFormat[];
extern const char g_tfscenTactAICommand[];
extern const char g_tfscenTactAIFormat[];
extern const char *g_tfscenWaypointKinds[];
extern const char g_tfscenWaypointCommand[];
extern const char g_tfscenWaypointFormat[];
extern const char *g_tfscenTrailDirections[];
extern const char *g_tfscenTrailModes[];
extern const char g_tfscenTrailCommand[];
extern const char g_tfscenTrailFormat[];
extern const char g_tfscenAutoMoveCommand[];
extern const char g_tfscenAutoMoveFormat[];
}
extern "C" int __fastcall Tfscen_WriteUnitDeclarations(FILE *stream) {
    fprintf(stream, DR_STR(g_tfscenUnitHeader, ";\n; *** Unit Declarations\n;\n"));
    for (int team=0; team<9; ++team) {
        fprintf(stream, DR_STR(g_tfscenTeamHeader, ";\n; Units for Team %d\n;\n"), team);
        fprintf(stream, DR_STR(g_tfscenOneIntegerFormat, "%s(%d)\n"), DR_STR(g_tfscenDefaultTeamCommand, "SetDefaultTeam"), team);
        UnitTeamIterator iterator;
        UnitTeamIterator_Start(&iterator, team, 0, 6);
        SquadMember *unit;
        while ((unit=UnitTeamIterator_Next(&iterator)) != 0) {
            if (provisional_sub_64100(&unit->sourceBuilding)) continue;
            if (provisional_sub_64100(&unit->destinationBuilding)) continue;
            if (unit->health == unit->type->maxHealth)
                fprintf(stream, DR_STR(g_tfscenUnitFormat, "%s(%d %s %d %d)\n"), DR_STR(g_tfscenPutUnitCommand, "PutUnitAt"), unit->id, unit->type->name, unit->x, unit->y);
            else
                // Pinned VC4.2 multiplication wraps as the retail SHL/LEA sequence;
                // signed IDIV retains retail divide-by-zero and overflow faults.
                fprintf(stream, DR_STR(g_tfscenDamagedUnitFormat, "%s(%d %s %d %d %d)\n"), DR_STR(g_tfscenPutDamagedUnitCommand, "PutDamagedUnitAt"), unit->id, unit->type->name, unit->x, unit->y, unit->health*100/unit->type->maxHealth);
            if (unit->order != 18 &&
                (g_teamData[unit->teamIndex].defaultTenacity != unit->tenacity ||
                 g_teamData[unit->teamIndex].defaultAutonomy != unit->autonomy ||
                 g_teamData[unit->teamIndex].defaultSelfPreservation != unit->selfPreservation))
                fprintf(stream, DR_STR(g_tfscenTactAIFormat, "%s(%d %d %d %d)\n"), DR_STR(g_tfscenTactAICommand, "SetTactAI"), unit->id, unit->tenacity, unit->selfPreservation, unit->autonomy);
            if (unit->trail) {
                for (Waypoint *point=unit->trail->head; point; point=point->next)
                    fprintf(stream, DR_STR(g_tfscenWaypointFormat, "%s(%d %s %d %d %d)\n"), DR_STR(g_tfscenWaypointCommand, "AddWaypoint"), unit->id, g_tfscenWaypointKinds[point->kind], point->x, point->y, point->group);
            }
            if (unit->order == 9)
                fprintf(stream, DR_STR(g_tfscenTrailFormat, "%s(%d Local %s %s)\n"), DR_STR(g_tfscenTrailCommand, "SetSOrderTrail"), unit->id, g_tfscenTrailModes[unit->moveRequest], g_tfscenTrailDirections[unit->destinationY]);
            else if (unit->order == 18)
                fprintf(stream, DR_STR(g_tfscenAutoMoveFormat, "%s(%d %d)\n"), DR_STR(g_tfscenAutoMoveCommand, "SetSOrderAutoMove"), unit->id, unit->destinationX);
        }
    }
    return 1;
}
