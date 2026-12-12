// Reconstruction of UnitAct_PickScoutDestination from Unitact.c
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa40f0, 0xa42bf), 463 bytes.
// Provisional symbol provenance: @provisional_sub_a40f0@4.

#include "unit_area_providers.h"
#include "unit_type.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

int __fastcall Fog_IsTileExplored(int x, int y, int team);
int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall Map_IsInteriorTile(int x, int y);
int __fastcall Unit_SharesRegion(Unit *unit, int x, int y);
int __fastcall Random_NextLevelSeeded(int range);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(Unit *unit, int x, int y, unsigned requestId);
}

extern "C" void __fastcall UnitAct_PickScoutDestination(Unit *unit)
{
    ProjectileTarget target;
    int attempt = 0;
    int destX;
    int destY;
    int bestThreats = UnitAct_CountThreatsAndSelectTarget(unit, unit->x, unit->y, &target);

    if (bestThreats == 0) {
        destX = Random_NextLevelSeeded(g_mapWidth - 1) + 1;
        destY = Random_NextLevelSeeded(g_mapHeight - 1) + 1;
        while (Fog_IsTileExplored(destX, destY, unit->teamIndex) && attempt < 3) {
            attempt++;
            destX = Random_NextLevelSeeded(g_mapWidth - 1) + 1;
            destY = Random_NextLevelSeeded(g_mapHeight - 1) + 1;
        }

        attempt = 0;
        while (MapTile_IsVisible(destX, destY, unit->teamIndex) && attempt < 3) {
            attempt++;
            destX = Random_NextLevelSeeded(g_mapWidth - 1) + 1;
            destY = Random_NextLevelSeeded(g_mapHeight - 1) + 1;
        }

        unit->destinationY = 0;
    } else {
        int seeingRange = unit->type->seeingRange;
        destX = unit->x;
        destY = unit->y;

        while (bestThreats && attempt < 3) {
            int candidateX = Random_NextLevelSeeded(seeingRange * 2 + 1) - seeingRange + unit->x;
            int candidateY = Random_NextLevelSeeded(seeingRange * 2 + 1) - seeingRange + unit->y;
            if (Map_IsInteriorTile(candidateX, candidateY) &&
                Unit_SharesRegion(unit, candidateX, candidateY)) {
                int candidateThreats =
                    UnitAct_CountThreatsAndSelectTarget(unit, candidateX, candidateY, &target);
                if (candidateThreats <= bestThreats) {
                    destX = candidateX;
                    destY = candidateY;
                    bestThreats = candidateThreats;
                }
            }
            attempt++;
        }

        unit->destinationY = 1;
    }

    Unit_RequestMove(unit, destX, destY, PathRequest_NextId());
}
