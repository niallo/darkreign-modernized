#include "dr_types.h"
// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA 0x176b0..0x17977 (712 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Unitproc.c
// Caller at RVA 0x17d8d wraps this call in QueryPerformanceCounter timing labeled "Artillery"
// (RVA 0x1c98a0). Iterates active teams (0..8) and their artillery unit lists (TeamData +0x100),
// finding in-range enemy unit or building targets for idle artillery units, caching up to 20
// verified targets per team per tick.

#include "building_id.h"
#include "part_type.h"
#include "team_data.h"
#include "unit_full.h"
#include "unit_id.h"
#include "unit_part.h"

struct Building;

struct UnitListNode {
    UnitId handle;
    UnitListNode *next;
};

struct TargetRecord {
    int kind;
    union {
        struct { int x, y; } ground;
        UnitId unit;
        struct { BuildId id; int x, y; } building;
    } data;
};

struct MapGridIterator {
    alignas(8) unsigned char opaque[72];
};

DR_I386_SIZE_CHECK(DrTargetRecordSizeCheck, sizeof(TargetRecord) == 0x14);
DR_I386_SIZE_CHECK(DrMapGridIteratorSizeCheck, sizeof(MapGridIterator) == 0x40);

extern "C" {
int __fastcall Team_GetRelationship(int first, int second);
int __fastcall Ai_IsTeamActive(int team);
int __fastcall Unit_CheckShotCandidateDefault(SquadMember *unit, TargetRecord *target);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, TargetRecord *target);
void __fastcall UnitAreaIterator_Start(
    MapGridIterator *iterator, int team, int flag0, int flags,
    int minX, int minY, int maxX, int maxY);
SquadMember *__fastcall UnitAreaIterator_Next(MapGridIterator *iterator);
void __fastcall MapgridBuildingIterator_Init(
    MapGridIterator *iterator, int team, int relationshipMask,
    int minX, int minY, int maxX, int maxY);
Building *__fastcall MapgridBuildingIterator_Next(MapGridIterator *iterator);
int __fastcall Build_FindNearestTargetTile(
    Building *building, SquadMember *unit, int *outX, int *outY);
void __fastcall Target_InitFromEntity(
    TargetRecord *target, int mode, SquadMember *unit, Building *building, int x, int y);
void __fastcall UnitAct_OrderAttack(
    SquadMember *unit, TargetRecord *target, int x, int y, int arg4, int arg5);
}

struct DrArtilleryUnitList {
    unsigned int count;
    UnitListNode *head;
    UnitListNode *tail;
};

extern "C" {
extern DrArtilleryUnitList g_drTeamArtilleryList[9];
}

extern "C" void __fastcall Unitproc_ProcessArtillery(void)
{
    TargetRecord cachedTargets[20];
    MapGridIterator iterator;
    int targetY;
    int targetX;
    TargetRecord candidateTarget;
    int maxY;
    int maxX;
    int minY;
    int minX;
    int team;
    UnitListNode *node;
    TargetRecord *chosenTarget;
    int cachedCount;
    UnitPart *part;

    for (team = 0; team < 9; ++team) {
        if (!Ai_IsTeamActive(team)) {
            continue;
        }
        cachedCount = 0;
        node = g_drTeamArtilleryList[team].head;
        while (node != 0) {
            SquadMember *unit = UnitId_GetUnit(&node->handle);
            if (unit != 0 && unit->order == 0) {
                chosenTarget = 0;
                for (int i = 0; i < cachedCount && !chosenTarget; ++i) {
                    if (!Unit_CheckShotCandidateDefault(unit, &cachedTargets[i]) &&
                        UnitAct_CanEngageTarget(unit, &cachedTargets[i])) {
                        chosenTarget = &cachedTargets[i];
                    }
                }

                if (!chosenTarget) {
                    int maxRange = 0;
                    for (part = unit->parts; part != 0; part = part->next) {
                        for (int w = 0; w < part->type->weaponCount; ++w) {
                            if (*reinterpret_cast<int *>(part->type->weapons[w].weapon->unknown48) > maxRange) {
                                maxRange = *reinterpret_cast<int *>(part->type->weapons[w].weapon->unknown48);
                            }
                        }
                    }

                    minX = unit->x - maxRange;
                    maxX = unit->x + maxRange;
                    minY = unit->y - maxRange;
                    maxY = unit->y + maxRange;

                    UnitAreaIterator_Start(&iterator, unit->teamIndex, 0, 6, minX, minY, maxX, maxY);
                    SquadMember *enemyUnit;
                    while ((enemyUnit = UnitAreaIterator_Next(&iterator)) != 0) {
                        if (Team_GetRelationship(unit->teamIndex,
                                                 enemyUnit->displayTeamForViewer[unit->teamIndex]) == 1) {
                            if (enemyUnit->specialMode != 3 || enemyUnit->order != 0) {
                                Target_InitFromEntity(&candidateTarget, 2, enemyUnit, 0, 0, 0);
                                if (!Unit_CheckShotCandidateDefault(unit, &candidateTarget) &&
                                    UnitAct_CanEngageTarget(unit, &candidateTarget)) {
                                    chosenTarget = &candidateTarget;
                                    if (cachedCount < 20) {
                                        cachedTargets[cachedCount] = candidateTarget;
                                        ++cachedCount;
                                    }
                                    break;
                                }
                            }
                        }
                    }

                    if (!chosenTarget) {
                        MapgridBuildingIterator_Init(&iterator, unit->teamIndex, 1, minX, minY, maxX, maxY);
                        Building *enemyBuilding;
                        while ((enemyBuilding = MapgridBuildingIterator_Next(&iterator)) != 0) {
                            if (Build_FindNearestTargetTile(enemyBuilding, unit, &targetX, &targetY)) {
                                Target_InitFromEntity(&candidateTarget, 3, 0, enemyBuilding, targetX, targetY);
                                if (!Unit_CheckShotCandidateDefault(unit, &candidateTarget) &&
                                    UnitAct_CanEngageTarget(unit, &candidateTarget)) {
                                    chosenTarget = &candidateTarget;
                                    if (cachedCount < 20) {
                                        cachedTargets[cachedCount] = candidateTarget;
                                        ++cachedCount;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }

                if (chosenTarget) {
                    *reinterpret_cast<int *>(unit->unknown70 + (0xc8 - 0x70)) = 0;
                    UnitAct_OrderAttack(unit, chosenTarget, unit->x, unit->y, -1, -1);
                }
            }
            node = node->next;
        }
    }
}
