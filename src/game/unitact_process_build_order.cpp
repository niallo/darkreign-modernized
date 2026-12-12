// LP64 override for src/unitact_process_build_order.cpp (UnitAct_ProcessBuildOrder, RVA 0xa58c0).
// Uses canonical LP64 BuildingType / Building (building_full.h) and SquadMember offsets.

#include "dr_types.h"
#include "building_full.h"
#include "team_data.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct BuildOrderUnit {
    unsigned char raw[408];
};

static inline unsigned char &uTeam(BuildOrderUnit *u) {
    return *(u->raw + 24);
}
static inline int &uRetry(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 128);
}
static inline int &uBtype(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 136);
}
static inline int &uTargetX(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 144);
}
static inline int &uTargetY(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 152);
}
static inline int &uX(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 400);
}
static inline int &uY(BuildOrderUnit *u) {
    return *reinterpret_cast<int *>(u->raw + 404);
}

extern "C" {
extern BuildingType *g_gridBuildingTypes;
extern int g_viewTeam;

int __fastcall Unit_IsStopped(BuildOrderUnit *unit);
void __fastcall Unit_RequestMove(BuildOrderUnit *unit, int x, int y, unsigned req);
void __fastcall Gamemsg_Play(void *effect);
void __fastcall Effect_PlayAt(void *effect, int x, int y);
unsigned int __fastcall PathRequest_NextId();
int __fastcall Unit_HasBuildingPackage(BuildOrderUnit *unit);
void __fastcall Unit_Destroy(BuildOrderUnit *unit);
void __fastcall Unit_RemoveFromTile(BuildOrderUnit *unit);
void __fastcall provisional_sub_7b6d0(int team, int x, int y, int convert, int tx, int ty);
void __fastcall provisional_sub_a0d50(BuildOrderUnit *unit);

extern void *g_msgCantBuildThere;
extern void *g_msgFacBuild;
extern void *g_msgSfxStartBuild;

void __fastcall Ai_MarkUnitBuilding(BuildOrderUnit *unit);
void __fastcall Ai_BuildingCommenced(Building *building, BuildOrderUnit *unit);
void __fastcall Ai_BuildingStalled(BuildOrderUnit *unit);
Building *__fastcall Build_StartConstruction(BuildingType *bt, int team, int x, int y);
int __fastcall Build_CanPlaceBuilding(BuildOrderUnit *unit, BuildingType *bt, int x, int y, void *mask);
int __fastcall Build_DeployPackage(BuildOrderUnit *unit, int x, int y);
int __fastcall Build_IsTileInEffectFootprint(BuildingType *bt, int tx, int ty, int ux, int uy);
int __fastcall Build_FindNearestFootprintTile(BuildingType *bt, int tx, int ty, BuildOrderUnit *unit,
                                              int ux, int uy, int flag, int reserved, int *outX, int *outY);
}

extern "C" int __fastcall UnitAct_ProcessBuildOrder(BuildOrderUnit *unit) {
    Building *building;
    int approachX;
    int approachY;

    if (!Unit_IsStopped(unit)) {
        return 1;
    }

    BuildingType *buildingType = &g_gridBuildingTypes[uBtype(unit)];

    if (Build_IsTileInEffectFootprint(buildingType, uTargetX(unit), uTargetY(unit), uX(unit), uY(unit))) {
        if (Build_CanPlaceBuilding(unit, buildingType, uTargetX(unit), uTargetY(unit), 0)) {
            if (Unit_HasBuildingPackage(unit)) {
                if (Build_DeployPackage(unit, uTargetX(unit), uTargetY(unit))) {
                    if (uTeam(unit) == g_viewTeam) {
                        Effect_PlayAt(g_msgFacBuild, uTargetX(unit), uTargetY(unit));
                        Gamemsg_Play(g_msgSfxStartBuild);
                    }
                }
                Unit_Destroy(unit);
                return 0;
            } else {
                if (g_teamData[uTeam(unit)].funds >= buildingType->cost) {
                    building =
                        Build_StartConstruction(buildingType, uTeam(unit), uTargetX(unit), uTargetY(unit));

                    for (int team = 0; team < 9; ++team) {
                        if (g_teamData[uTeam(unit)].relationships[team] == 1) {
                            provisional_sub_7b6d0(team,
                                                  uTargetX(unit),
                                                  uTargetY(unit),
                                                  1,
                                                  uTargetX(unit),
                                                  uTargetY(unit));
                        }
                    }

                    if (building) {
                        building->pendingCost = buildingType->cost;
                        Ai_BuildingCommenced(building, unit);
                        Ai_MarkUnitBuilding(unit);
                        Unit_RemoveFromTile(unit);
                        provisional_sub_a0d50(unit);
                        building->builderUnit = unit;
                        if (uTeam(unit) == g_viewTeam) {
                            Effect_PlayAt(g_msgFacBuild, building->tileX, building->tileY);
                            Gamemsg_Play(g_msgSfxStartBuild);
                            return 1;
                        }
                    }
                } else {
                    provisional_sub_a0d50(unit);
                    Ai_BuildingStalled(unit);
                    return 1;
                }
            }
        } else {
            provisional_sub_a0d50(unit);
            Ai_BuildingStalled(unit);
            if (uTeam(unit) == g_viewTeam) {
                Effect_PlayAt(g_msgCantBuildThere, uTargetX(unit), uTargetY(unit));
                return 1;
            }
        }
    } else {
        if (uRetry(unit) < 5) {
            uRetry(unit)++;
            if (Build_FindNearestFootprintTile(buildingType,
                                               uTargetX(unit),
                                               uTargetY(unit),
                                               unit,
                                               uX(unit),
                                               uY(unit),
                                               (buildingType->flags & 0x2000u) >> 13,
                                               -1,
                                               &approachX,
                                               &approachY)) {
                Unit_RequestMove(unit, approachX, approachY, PathRequest_NextId());
                return 1;
            } else {
                provisional_sub_a0d50(unit);
                Ai_BuildingStalled(unit);
                return 1;
            }
        } else {
            provisional_sub_a0d50(unit);
            Ai_BuildingStalled(unit);
        }
    }

    return 1;
}
